extern int g_gtmain_font_gpu_code;

void font_set_mode(int mode)
{
    *(char *)&g_gtmain_font_gpu_code = (char)(mode | 0x64);
}
asm("\t.globl\tfont_set_code\nfont_set_code = font_set_mode\n");
