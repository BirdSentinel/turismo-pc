extern int g_gtmenu_scroll_list_price_mode;
int part_format_name();
int part_get_price();
int scroll_list_draw_divider();
void menu_font_select();
void menu_font_set_color();
int menu_font_draw_text();
void font_print_amount(void *, int, int, int, long long);

void scroll_list_draw_part_row(void *ctx, int x, int y, short width, void *item)
{
    int height = 30;

    if (x <= 640 && y >= 0 && y <= 480) {
        menu_font_set_color(0x808080);
        menu_font_select(0);
        menu_font_draw_text(ctx, x + 8, y + 6, part_format_name(item, 0));
        if (*(char *)&g_gtmenu_scroll_list_price_mode != 0) {
            font_print_amount(ctx, x + width - 8, y + 6, 1, (unsigned int)part_get_price(item));
        }
        scroll_list_draw_divider(ctx, x, y, width, height);
    }
}
