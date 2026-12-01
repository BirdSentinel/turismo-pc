extern char g_gtmain_menu_work_area[];
int crt_memset();

static void mc_clear_work_buffer(void)
{
    crt_memset((int)g_gtmain_menu_work_area, 0, 0x1f000);
}
asm("\t.globl\tmc_clear_save_buffer\nmc_clear_save_buffer = mc_clear_work_buffer\n");
