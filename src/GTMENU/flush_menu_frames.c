void DrawSync(int);
void gtmenu_submit_frame(void);
void VSync(int);
void disp_draw_ot(int);

void flush_menu_frames(void)
{
    int i;

    for (i = 0; i < 2; i++) {
        DrawSync(0);
        gtmenu_submit_frame();
        VSync(0);
        disp_draw_ot(1);
    }
}
