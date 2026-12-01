extern char g_boot_gtos_state[];
void init_default_records();
#if defined(VERSION_US) || defined(VERSION_EU)
void init_shuffle();

void init_gtos_state_tables(void)
{
    char *s = g_boot_gtos_state + 0x40;

    init_default_records(s + 0x2b54);
    init_shuffle(s + 0x6c80, 10);
    init_shuffle(s + 0x6c90, 10);
}
#else
void init_gtos_state_tables(void)
{
    init_default_records((int)(g_boot_gtos_state + 0x2b94));
}
#endif

/* BOOT common order bucket */
asm(
    "\t.comm\tg_boot_ot_buf, 256\n"
);
