/* Zero the instrument bank and the BGM sequence before the sound driver starts. */
extern char bgm_seq[];
extern char inst_bank_buf[];
extern int inst_bank;
int crt_memset();

void gtmenu_sound_clear(void)
{
    inst_bank = 0;
    crt_memset((int)inst_bank_buf, 0, 0x2800);
    crt_memset((int)bgm_seq, 0, 0x2a8);
}
