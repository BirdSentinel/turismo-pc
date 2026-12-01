extern signed char g_gtmain_license_desc_scroll_row;
#if defined(VERSION_US) || defined(VERSION_EU)
signed char license_scroll_max = 0;
asm("\t.globl g_gtmain_license_desc_scroll_max\ng_gtmain_license_desc_scroll_max = license_scroll_max\n");
#endif
#if defined(VERSION_US) || defined(VERSION_EU)
signed char g_gtmain_license_desc_scroll_subpx = 0;
signed char g_gtmain_license_desc_scroll_vel = 0;
#else
extern signed char g_gtmain_license_desc_scroll_subpx;
extern signed char g_gtmain_license_desc_scroll_vel;
#endif
#if defined(VERSION_US) || defined(VERSION_EU)
signed char license_result = 0;
int license_result_medal = 0;
asm("\t.globl g_gtmain_license_test_outcome\ng_gtmain_license_test_outcome = license_result\n"
    "\t.globl g_gtmain_license_test_trophy\ng_gtmain_license_test_trophy = license_result_medal\n");
#endif

void reset_license_scroll(void)
{
    g_gtmain_license_desc_scroll_row = 0;
    g_gtmain_license_desc_scroll_subpx = 0;
#if defined(VERSION_US) || defined(VERSION_EU)
    g_gtmain_license_desc_scroll_vel = 0;
#else
    /* This byte is linked with the other state; retain the store in the return slot. */
    __asm__ volatile("lui $1, %%hi(g_gtmain_license_desc_scroll_vel)
	"
                     "sb $zero, %%lo(g_gtmain_license_desc_scroll_vel)($1)"
            : "=m"(g_gtmain_license_desc_scroll_vel));
#endif
}
