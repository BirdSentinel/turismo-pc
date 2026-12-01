#ifdef VERSION_EU
int gtmain_run_main();
void __main();

int gtmain_entry_eu(void)
{
    __main();
    return gtmain_run_main();
}
#ifdef VERSION_EU
asm("\t.globl\tmain\nmain = gtmain_entry_eu\n");
#endif
#endif
