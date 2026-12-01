asm("\t.comm\tg_gtmain_mc_choice_allow_cancel, 1\n");
extern char g_gtmain_mc_choice_allow_cancel;

static void mc_disable_cancel_gtmain(void)
{
    g_gtmain_mc_choice_allow_cancel = 0;
}

static void mc_enable_cancel_gtmain(void)
{
    g_gtmain_mc_choice_allow_cancel = 1;
}
asm("\t.globl\tmc_disable_cancel\nmc_disable_cancel = mc_disable_cancel_gtmain\n");
asm("\t.globl\tmc_enable_cancel\nmc_enable_cancel = mc_enable_cancel_gtmain\n");
