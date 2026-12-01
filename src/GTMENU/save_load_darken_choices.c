extern char g_gtmenu_saveload_opt_boxes[];
extern char g_gtmenu_saveload_opt_box1[];
int darken_box();

int save_load_darken_choices(int ot)
{
    int v1;

    v1 = ot;
    darken_box(ot, (int)g_gtmenu_saveload_opt_boxes, 0xff);
    return darken_box(v1, (int)g_gtmenu_saveload_opt_box1, 0xff);
}
