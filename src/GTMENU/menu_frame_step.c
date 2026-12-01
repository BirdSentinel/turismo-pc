void disp_begin_frame();
void menu_dispatch_frame();
void menu_frame_step(void)
{
    disp_begin_frame();
    menu_dispatch_frame();
}
