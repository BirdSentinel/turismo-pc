/* Returns the port the active pad was last found on, or -1. */
extern int g_boot_active_pad_port;

static int active_pad_id(void)
{
    return g_boot_active_pad_port;
}

/* BOOT common order bucket */
asm(
    "\t.comm\t_boot_comm_pad_80076294, 4\n"
    "\t.comm\tg_boot_cd_param, 4\n"
);
