void __main();
void gtmain_run_main();
static void gtmain_entry_jp(void)
{
    __main();
    gtmain_run_main();
}
asm("\t.globl\tmain\nmain = gtmain_entry_jp\n");
