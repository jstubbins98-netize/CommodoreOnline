/* commodoreOnline! - native Commodore 64 front end for MacOnline! */
#include <cbm.h>
#include <string.h>
#include <time.h>
#include <conio.h>
#include "term.h"
#include "serial.h"
#include "sound.h"
#include "internet.h"
#include "wifi.h"
#include "display.h"

#define VIDEO ((unsigned char*)0x0400)
#define COLOR ((unsigned char*)0xd800)
#define REG(addr) (*(volatile unsigned char*)(addr))
#define BAR (VIDEO + 960)
static Term term;
static InternetDial dial = {{0},{2,'2','3'},{4,'A','T','D','T'}};
static unsigned char cmd[256], phone[36], setup[66];
static const unsigned char rates[] = {6,8}; /* KERNAL 300/1200 */
static unsigned char rate, echo, ready, testing, in_menu;
static unsigned char audio=1;
static WifiReply reply;
static clock_t started;
static unsigned char *cursor_cell;

static void line(const char *s)
{
    unsigned char *p = BAR;
    memset(p,32,40);
    while (*s && p < BAR+40) *p++ = screen_code(*s++);
}
static void status(void)
{
    if (!ready) line("Port closed - F5 to retry");
    else line(rate ? "1200  F1 Dial F3 AT F5 Settings F7 Help" :
                     "300   F1 Dial F3 AT F5 Settings F7 Help");
}
static void send_text(const char *s)
{
    serial_write((const unsigned char*)s,strlen(s));
}
static void answer(void *ctx, const unsigned char *data, short n)
{
    (void)ctx;
    serial_write(data,(unsigned char)n);
}
static void draw(void)
{
    unsigned char r,c,a,v,end,*p,*ch,*at;
    if (cursor_cell) *cursor_cell ^= 128;
    cursor_cell = 0;
    if (term.scrolled) {
        unsigned n = term.scrolled >= 24 ? 960 : term.scrolled*40;
        memmove(VIDEO,VIDEO+n,960-n);
        term.scrolled=0;
    }
    p=VIDEO;
    for (r=0;r<24;++r,p+=40) {
        if (!term.dirty[r]) continue;
        ch=term.ch[r]; at=term.at[r];
        c=0; end=40;
        if (term.dirty[r]>1) {
            c=term.dirty[r]-2;
            end=c+1;
        }
        for (;c<end;++c) {
            a=at[c]; v=ch[c];
            if (a & ATTR_GFX) v=term_gfx_ascii(v);
            p[c]=screen_code(v) ^ ((a & ATTR_INVERSE) ? 128 : 0);
        }
        term.dirty[r]=0;
    }
    if (term.cursorVisible) {
        cursor_cell=VIDEO+term.row*40+term.col;
        *cursor_cell ^= 128;
    }

}
static void receive(void)
{
    unsigned char c, count=0;
    int result;
    while (count<32 && (c=serial_read())!=0) {
        ++count;
        term_putc(&term,c);
        if (testing && (result=wifi_reply(&reply,c))!=0) {
            testing=0;
            sound_play(result>0 ? DING : ALERT_TONE);
            line(result>0 ? "Modem OK - F7 Help" : "Modem ERROR - check settings");
        }
    }
    if (term.bells) { sound_play(DING); term.bells=0; }
    if (count && !in_menu) draw();
    if (testing && clock()-started >= 3*CLOCKS_PER_SEC) {
        testing=0;
        sound_play(ALERT_TONE);
        line("No OK - check modem and speed");
    }
}
static unsigned char wait_key(void)
{
    unsigned char c;
    do { receive(); c=cbm_k_getin(); } while (!c);
    return c;
}
/* Only the status line is borrowed, so incoming text remains visible. */
static unsigned char edit(const char *label,unsigned char *s,unsigned char max)
{
    unsigned char i,k,n=s[0],w=39-strlen(label);
    static unsigned char buf[128];
    memcpy(buf+1,s+1,n);
    for (;;) {
        line(label);
        for (i=0;i<n && i<w;++i)
            BAR[39-w+i]=screen_code(buf[1+i+(n>w?n-w:0)]);
        BAR[39-w+i]=160;
        k=wait_key();
        if (k==CH_STOP) return 0;
        if (k==CH_ENTER) { buf[0]=n; memcpy(s,buf,n+1); return 1; }
        if (k==CH_DEL && n) --n;
        else if ((k=key_ascii(k))>=32 && k<=126 && n<max) buf[++n]=k;
    }
}
static void internet(void)
{
    const char *err;
    if (!edit("Host: ",dial.host,127) || !edit("Port: ",dial.port,5) ||
        !edit("Dial prefix: ",dial.prefix,31)) return;
    err=internet_command(&dial,cmd);
    if (err) { sound_play(ALERT_TONE); line(err); wait_key(); return; }
    if (ready) sound_play(DIAL_TONE);
    serial_write(cmd+1,cmd[0]);
}
enum { BAUD, ECHO, FEED, AUDIO, WIFI, APPLY, CANCEL, ITEM_COUNT };
static const unsigned char rows[] = {6,8,10,12,14,17,19};
static const char *const labels[] = {
    "Baud rate", "Local echo", "Automatic line feed", "Sound effects",
    "Wi-Fi modem setup...", "Apply changes", "Cancel"
};
static const char *const hints[] = {
    "Match the modem. Hang up first.", "Show your typing on this screen.",
    "Move down after a carriage return.",
    "Play sounds and terminal bells.", "Hang up first. Turn local echo off.",
    "Use these settings for this session.", "Keep the previous settings."
};
static void menu_text(unsigned char row, unsigned char column, const char *s)
{
    unsigned char *p=VIDEO+40*row+column;
    while (*s) *p++=screen_code(*s++);
}
static void menu_item(unsigned char i, const unsigned char *values, unsigned char selected)
{
    unsigned char row=rows[i], *p=VIDEO+40*row+2, j;
    memset(p,32,36);
    menu_text(row,5,labels[i]);
    if (i==BAUD) menu_text(row,29,values[i]?"1200":"300");
    else if (i<WIFI) menu_text(row,29,values[i]?"On":"Off");
    if (selected) {
        p[1]='>';
        for (j=0;j<36;++j) p[j]^=128;
    }
}
static void settings(void)
{
    unsigned char values[WIFI], i, k, old, selected=BAUD;
    values[BAUD]=rate; values[ECHO]=echo; values[FEED]=term.autoLF;
    values[AUDIO]=audio;
    sound_play(TICK);
    in_menu=1;
    cursor_cell=0;
    memset(VIDEO,32,960);
    menu_text(1,3,"commodoreOnline!          SETTINGS");
    memset(VIDEO+82,'-',36);
    menu_text(4,3,"User port                    8-N-1");
    menu_text(21,3,"CRSR up/down: move   left/right: set");
    menu_text(22,3,"RETURN: select     RUN/STOP: cancel");
    for (i=0;i<ITEM_COUNT;++i) menu_item(i,values,i==selected);
    line(hints[selected]);
    for (;;) {
        k=wait_key(); old=selected;
        if (k==CH_STOP) break;
        if (k==CH_CURS_DOWN) selected=(selected+1)%ITEM_COUNT;
        else if (k==CH_CURS_UP) selected=selected?selected-1:CANCEL;
        else if (selected<WIFI && (k==CH_CURS_LEFT || k==CH_CURS_RIGHT || k==CH_ENTER))
            values[selected]^=1;
        else if (k==CH_ENTER) {
            if (selected==CANCEL) break;
            if (selected==WIFI) {
                if (values[ECHO]) { line("Turn local echo off first."); continue; }
                if (values[BAUD]!=rate || values[ECHO]!=echo || values[FEED]!=term.autoLF || values[AUDIO]!=audio || !ready) {
                    line("Apply changes first, then reopen F5."); continue;
                }
                memcpy(setup+1,"AT+CONFIG",9); setup[0]=9;
                if (edit("Setup: ",setup,63)) {
                    if (!wifi_prepare(setup)) { line("Use one AT command. RETURN to retry."); continue; }
                    serial_write(setup+1,setup[0]);
                    break;
                }
            } else if (selected==APPLY) {
                if (!ready || values[BAUD]!=rate) {
                    ready=serial_open(rates[values[BAUD]]);
                    if (!ready) {
                        ready=serial_open(rates[rate]);
                        line("Port error. Retry or cancel."); continue;
                    }
                }
                audio=values[AUDIO]; sound_enable(audio); sound_play(DING);
                rate=values[BAUD]; echo=values[ECHO]; term.autoLF=values[FEED];
                break;
            }
        } else continue;
        if (old!=selected) menu_item(old,values,0);
        menu_item(selected,values,1);
        line(hints[selected]);
    }
    /* The terminal kept receiving while the menu owned screen RAM. */
    in_menu=0;
    term_mark_all_dirty(&term);
    draw();
}
static void pause_link(void)
{
    clock_t t=clock();
    while (clock()-t < CLOCKS_PER_SEC*3/2) receive();
}
static void keyboard(unsigned char k)
{
    unsigned char c;
    static unsigned char arrow[]={27,'[',0};
    if (k==145 || k==17 || k==29 || k==157) {
        arrow[1]=term.appCursorKeys?'O':'[';
        arrow[2]=k==145?'A':k==17?'B':k==29?'C':'D';
        serial_write(arrow,3); return;
    }
    c=key_ascii(k);
    if (!c) return;
    serial_write(&c,1);
    if (echo) { term_putc(&term,c); draw(); }
}
int main(void)
{
    unsigned char k, oldfont=REG(0xd018),lock=REG(0x291);
    unsigned char border=REG(0xd020),bg=REG(0xd021);
    REG(0xd018)=0x17; REG(0x291)=128;
    REG(0xd020)=6; REG(0xd021)=0;
    memset(COLOR,3,960); memset(COLOR+960,7,40);
    term_init(&term,answer,0,0);
    term_puts(&term,"\033[7m commodoreOnline!   /   Commodore 64    \033[0m\r\n\r\n"
        "User port   300 baud   8-N-1\r\n\r\n"
        "F1 Internet BBS     F2 Telephone\r\n"
        "F3 Test modem       F4 Hang up\r\n"
        "F5 Settings         F6 Clear\r\n"
        "F7 Key guide        F8 Quit\r\n\r\n"
        "SHIFT selects even function keys.\r\n"
        "RUN/STOP cancels a prompt.\r\n\r\n");
    ready=serial_open(rates[rate]); draw(); status();
    sound_enable(audio); sound_play(START_CHIME);
    for (;;) {
        k=wait_key();
        if (k<CH_F1 || k>CH_F8) { keyboard(k); continue; }
        testing=0;
        if (k==CH_F1) internet();
        if (k==CH_F2 && edit("Phone: ",phone,34) && phone[0]) {
            if (ready) sound_play(DIAL_TONE);
            send_text("ATDT"); serial_write(phone+1,phone[0]); send_text("\r");
        }
        if (k==CH_F3) {
            reply.n=0; testing=1; started=clock(); send_text("AT\r");
            line("Waiting for modem..."); continue;
        }
        if (k==CH_F4) {
            line("Hanging up..."); pause_link(); send_text("+++"); pause_link(); send_text("ATH0\r");
            if (ready) sound_play(HANG_TONE);
        }
        if (k==CH_F5) settings();
        if (k==CH_F6) { sound_play(TICK); term_reset(&term); draw(); }
        if (k==CH_F7) {
            line("1 BBS 2 Phone 3 Test 4 Hang 5 Settings"); wait_key();
            line("6 Clear 8 Quit  Left arrow ESC  DEL BS"); wait_key();
        }
        if (k==CH_F8) { line("Quit to BASIC? Y/N"); if (key_ascii(wait_key())=='y') break; }
        status();
    }
    sound_enable(0);
    serial_close(); REG(0x291)=lock; REG(0xd018)=oldfont;
    REG(0xd020)=border; REG(0xd021)=bg; clrscr();
    return 0;
}
