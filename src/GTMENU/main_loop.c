extern volatile int g_gtmenu_exit_flags;
void gtmenu_submit_frame();
int flush_menu_frames();
void menu_frame_step();
void disp_draw_ot();
void disp_swap_buffers();
int disp_set_mask();
int pad_poll_all();
void DrawSync();
int VSync();

int gtmenu_main_loop(void)
{
    int v1;

    menu_frame_step(1);
    disp_draw_ot(1);
    DrawSync(0);
    VSync(0);
    gtmenu_submit_frame();
    disp_draw_ot(1);
    DrawSync(0);
    if (g_gtmenu_exit_flags >= 0) {
        v1 = 0x80000000;
        do {
            pad_poll_all();
            menu_frame_step(0);
            VSync(0);
            disp_swap_buffers(0);
            disp_set_mask(1);
            gtmenu_submit_frame();
            disp_draw_ot(1);
        } while ((g_gtmenu_exit_flags & v1) == 0);
    }
    flush_menu_frames();
    DrawSync(0);
    return 0;
}
