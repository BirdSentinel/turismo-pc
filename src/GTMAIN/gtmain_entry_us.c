#ifdef VERSION_US
void __main();
void gtmain_run_main();
void gtmain_entry_us(void)
{
    __main();
    gtmain_run_main();
}
#ifdef VERSION_US
asm("\t.globl\tmain\nmain = gtmain_entry_us\n");
#endif
#endif
