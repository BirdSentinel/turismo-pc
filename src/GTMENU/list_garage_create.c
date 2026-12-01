extern unsigned short g_gtmenu_prev_page_id;
int garage_get_current_car(void);
int item_list_primary(void);
int scroll_list_create_gtmenu(int, int, int);
void scroll_list_set_slot_gtmenu(int, int);
void scroll_list_activate_gtmenu(int);
void scroll_list_restore_selected(void);
void scroll_list_set_selected(int, int);

int *list_garage_create(int *res, int element)
{
    struct { int a, b; } zeroed;
    int s2;
    int list;
    int obj;

    s2 = garage_get_current_car();
    zeroed.b = 0;
    zeroed.a = 0;
    list = item_list_primary();
    obj = scroll_list_create_gtmenu(element, list, 0);
    if (obj == 0) {
        *res = 0;
    } else {
        scroll_list_set_slot_gtmenu(obj, 0);
        if (**(int **)(obj + 16) != 0) {
            scroll_list_activate_gtmenu(2);
            if (g_gtmenu_prev_page_id == 661) {
                scroll_list_restore_selected();
                *res = obj;
                return res;
            }
            if (s2 >= 0) {
                scroll_list_set_selected(0, s2);
            }
        }
        *res = obj;
    }
    return res;
}
