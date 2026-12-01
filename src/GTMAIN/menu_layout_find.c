typedef struct {
    short scroll_off;
    signed char idx[24];
    unsigned char alpha[24];
    short x[24];
    short y[24];
} MenuLayout;

/* Menu layout lookup: an item's y and alpha in a layout list ended by a
   negative index. */
int menu_layout_find(MenuLayout *layout, int item, int *alpha)
{
    int i = 0;
    while (layout->idx[i] >= 0) {
        if (item == layout->idx[i]) {
            *alpha = layout->alpha[i];
            return layout->y[i];
        }
        i++;
    }
    return -256;
}
