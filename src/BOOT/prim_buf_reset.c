/* Starts filling primitive buffer idx from its base. */
extern int g_boot_prim_buf_size;
extern int g_boot_prim_buf_cur;
extern int g_boot_prim_buf_end;
extern int g_boot_prim_buf_base[2];
extern int g_boot_prim_buf_idx;

void prim_buf_reset(int idx)
{
    int base;
    int size;

    base = g_boot_prim_buf_base[idx];
    size = g_boot_prim_buf_size;
    g_boot_prim_buf_idx = idx;
    g_boot_prim_buf_cur = base;
    g_boot_prim_buf_end = base + size;
}
