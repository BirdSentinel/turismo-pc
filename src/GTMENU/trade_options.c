extern char g_gtmenu_trade_opt_boxes[];
extern char g_gtmenu_trade_opt_box1[];
int darken_box();

void trade_draw_options(int ot)
{
    darken_box(ot, (int)g_gtmenu_trade_opt_boxes, 0xff);
    darken_box(ot, (int)g_gtmenu_trade_opt_box1, 0xff);
}
