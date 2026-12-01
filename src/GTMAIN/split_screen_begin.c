extern char g_gtmain_split_screen_flag;
int ot_clear_pool();
int prim_buf_select();

void begin_split_screen_frame(void)
{
    int v1;

    v1 = g_gtmain_split_screen_flag;
    if (v1 != 0) {
        ot_clear_pool(0);
        prim_buf_select(0);
    }
}
