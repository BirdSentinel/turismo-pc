/* Copies a PS-X EXE image to its load address and starts it with BIOS Exec. */
#include <sys/types.h>
#include <kernel.h>

/* Runs from a copy on the stack, as the image overwrites this program. */
int exec_image(u_long *src, u_long stack)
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
    /* BIOS A(0x43) Exec: call 0xA0 with the function number in $t1. */
    bios = (int (*)())0xA0;
    head.exec.s_addr = stack;
    head.exec.s_size = 0;
    __asm__ volatile ("li $9,0x43" : : : "$9");
    return bios(&head.exec, 1, 0);
}
