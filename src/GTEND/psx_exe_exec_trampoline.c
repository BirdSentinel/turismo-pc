#include <sys/types.h>
#include <kernel.h>

/* Load the text from a PS-X EXE image and start it with BIOS Exec. */
int psx_exe_exec_trampoline(u_long *src, u_long stack)
{
    struct XF_HDR head;
    u_long *p;
    u_long *q;
    int n;
    register int (*bios)() __asm__("$10");

    p = src;
    q = (u_long *)&head;
    for (n = sizeof(head); n > 0; n -= 4) {
        *q++ = *p++;
    }
    q = (u_long *)head.exec.t_addr;
    p = src + 0x800 / sizeof(u_long);
    for (n = head.exec.t_size; n > 0; n -= 4) {
        *q++ = *p++;
    }
    bios = (int (*)())0xA0;
    head.exec.s_addr = stack;
    head.exec.s_size = 0;
    /* The BIOS dispatcher at 0xa0 takes the Exec selector in t1. */
    __asm__ volatile ("li $9,0x43" : : : "$9");
    return bios(&head.exec, 1, 0);
}
