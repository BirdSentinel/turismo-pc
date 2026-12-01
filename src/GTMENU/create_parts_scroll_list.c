int item_list_primary(void);
void *scroll_list_create_gtmenu(void *, int, int);
void scroll_list_set_slot_gtmenu(void *, int);

void **create_parts_scroll_list(void **out, void *bounds)
{
    int pad[2];
    void *p;

    pad[1] = 0;
    pad[0] = 0;
    p = scroll_list_create_gtmenu(bounds, item_list_primary(), 1);
    if (p == 0) {
        *out = 0;
    } else {
        scroll_list_set_slot_gtmenu(p, 0);
        *out = p;
    }
    return out;
}
