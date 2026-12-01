/* Sets the two primitive buffers the splash draws into, one per display buffer. */
extern int g_boot_prim_buf_size;
extern int g_boot_prim_buf_base[2];

void prim_buf_init(int buf0, int buf1, int size)
{
    g_boot_prim_buf_base[0] = buf0;
    g_boot_prim_buf_base[1] = buf1;
    g_boot_prim_buf_size = size;
}
