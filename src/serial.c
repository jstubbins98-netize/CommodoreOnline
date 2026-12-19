/* ROM device 2, three-wire full duplex, 8N1. The linker leaves $9e00-$9fff
 * free for the two pages allocated by the KERNAL on OPEN. */
#include <cbm.h>
#include "serial.h"

static unsigned char opened;
unsigned char serial_open(unsigned char speed)
{
    static char control[2];
    serial_close();
    control[0] = speed;
    cbm_k_setnam(control);
    /* SETNAM uses strlen; explicitly include the zero command register. */
    *(volatile unsigned char *)0xb7 = 2;
    cbm_k_setlfs(2, 2, 0);
    /* OPEN signals changed memory top with carry set. Check the channel
       itself rather than mistaking that normal condition for failure. */
    cbm_k_open();
    opened = cbm_k_chkin(2) == 0;
    cbm_k_clrch();
    return opened;
}
void serial_close(void)
{
    cbm_k_clrch();
    if (opened) cbm_k_close(2);
    opened = 0;
}
unsigned char serial_read(void)
{
    unsigned char c = 0;
    if (opened && !cbm_k_chkin(2)) c = cbm_k_getin();
    cbm_k_clrch();
    return c;
}
void serial_write(const unsigned char *data, unsigned char len)
{
    if (opened && !cbm_k_ckout(2)) {
        while (len--) cbm_k_bsout(*data++);
    }
    cbm_k_clrch();
}
