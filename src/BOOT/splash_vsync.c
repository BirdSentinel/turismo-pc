/* The splash's vsync hook: waits for the next vertical blank. */
int VSync();

int splash_vsync(void)
{
    return VSync(0);
}

/* BOOT common order bucket */
asm(
    "\t.comm\tg_boot_cd_lba, 4\n"
);
