/* SID one-shots. Zero sustain lets the hardware finish every note without
   timers or busy waits in the serial loop. Frequencies are for a PAL SID;
   an NTSC machine plays the same intervals a little higher. */
#include "sound.h"
#define SID ((volatile unsigned char *)0xd400)
static unsigned char enabled;

void sound_enable(unsigned char on)
{
    unsigned char i;
    enabled=on;
    SID[24]=0;
    for (i=0;i<24;++i) SID[i]=0;
    if (on) SID[24]=11;
}

static void note(unsigned char offset, unsigned frequency, unsigned char decay)
{
    volatile unsigned char *v=SID+offset;
    v[4]=0x10; /* triangle, gate off */
    v[0]=(unsigned char)frequency;
    v[1]=(unsigned char)(frequency>>8);
    v[5]=decay; /* fastest attack */
    v[6]=0;
    v[4]=0x11;
}

void sound_play(unsigned char cue)
{
    if (!enabled) return;
    switch (cue) {
        case START_CHIME:
            note(0,8909,10); note(7,11225,9); note(14,13349,8); break;
        case DING: /* long fundamental with a brief metallic overtone */
            note(0,17818,10); note(7,47840U,6); break;
        case DIAL_TONE:
            note(0,5960,6); note(7,7492,6); break;
        case HANG_TONE:
            note(0,4455,7); break;
        case ALERT_TONE:
            note(0,3340,7); note(7,3539,7); break;
        case TICK:
            note(14,15000,2); break;
    }
}
