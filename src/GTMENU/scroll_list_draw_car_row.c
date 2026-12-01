/* A car row of a scroll list: the car's model and suffix names and, when the list shows
   prices, its list price or its trade garage price with its fitted parts. */
#include "car_list.h"

extern char g_gtmenu_scroll_list_price_mode;
int car_fitted_parts_value();
int trade_garage_get_car();
int trade_garage_get_price();
void scroll_list_draw_divider();
void menu_font_select(int);
void menu_font_set_color(int);
void menu_font_draw_text(int ot, int x, int y, char *str_in);
void font_print_amount(void *, int, int, int, long long);
unsigned char *string_table_nth(unsigned char *p, int count);
int crt_strcpy();
int crt_strcat();

void scroll_list_draw_car_row(int ot, int x, int y, int width, struct CarListItem *item)
{
    struct CarDb *db;
    unsigned int model_id;
    unsigned char *model;
    unsigned int suffix_id;
    unsigned char *names;
    unsigned char *model_text;
    unsigned char *suffix_text;
    int mode;
    int height;
    int price;
    int garage_car;
    int parts_value;
    char text[256];
    int text_y;
    int first;
    char show_price;

    db = car_db_get_table(13);
    model_id = item->entry.car->model_name;
    model = string_table_nth(db->names->tab[model_id >> 16], model_id & 0xffff);
    suffix_id = item->entry.car->suffix_name;
    names = db->names->tab[suffix_id >> 16];
    model_text = model + 1;
    suffix_text = string_table_nth(names, suffix_id & 0xffff) + 1;
    mode = g_gtmenu_scroll_list_price_mode;
    height = 30;
    if (mode == 1) {
        if (item->price == 0) {
            price = item->entry.car->price;
        } else {
            price = item->price;
        }
    } else {
        if (mode == 2) {
            garage_car = trade_garage_get_car(item->index);
            parts_value = car_fitted_parts_value(garage_car);
            price = parts_value + trade_garage_get_price(item->index);
        } else {
            price = 0;
        }
    }
    if (x <= 640 && (unsigned int)y <= 480) {
        crt_strcpy((int)text, model_text);
        first = *(char *)suffix_text;
        if (first != '-') {
            crt_strcat((int)text, (int)" ");
            crt_strcat((int)text, suffix_text);
        }
        menu_font_set_color(0x808080);
        menu_font_select(0);
        text_y = y + 6;
        menu_font_draw_text(ot, x + 8, text_y, text);
        show_price = g_gtmenu_scroll_list_price_mode;
        if (show_price != 0) {
            font_print_amount((void *)ot, x + (width << 16 >> 16) - 8, text_y, 1, (long long)price);
        }
        scroll_list_draw_divider(ot, x, y, width << 16 >> 16, height);
    }
}
