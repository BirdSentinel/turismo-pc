/* Clears the 640x480 display to black over four vblanks. */
extern char k_gtend_clear_screen_rect[];
void disp_put_draw_env();
void ClearImage();
int VSync();

void clear_screen(void)
{
    int v1;

    disp_put_draw_env(0);
    v1 = 0;
    do {
        ClearImage((int)k_gtend_clear_screen_rect, 0, 0, 0);
        VSync(0);
        ++v1;
    } while ((unsigned char)(v1 < 4) != 0);
}
