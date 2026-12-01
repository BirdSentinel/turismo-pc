/* Return through _crt_return with the $sp, $ra and $s0 the player state carries
   in place of those the startup saved. */
extern unsigned int g_boot_saved_sp;
extern unsigned int g_boot_saved_ra;
extern unsigned int g_boot_saved_regs[];
int _crt_return();
int crt_memcpy();

void handoff_state_and_reboot(char *state)
{
    unsigned int sp;
    unsigned int ra;

    sp = *(unsigned int *)(state + 0x14);
    ra = *(unsigned int *)(state + 0x18);
    g_boot_saved_sp = sp;
    g_boot_saved_ra = ra;
    crt_memcpy(g_boot_saved_regs, state + 0x1c, 4);
    _crt_return(0);
}
