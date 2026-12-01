struct CarColorKeyEntry {
    unsigned char val;
    signed char key;
};
struct CarColorKeyTable {
    unsigned char count;
    struct CarColorKeyEntry entries[1];
};

int find_car_color_by_key(int key, struct CarColorKeyTable *tab)
{
    int i;

    key |= 0x20;
    for (i = 0; i < tab->count; i++) {
        if (key == tab->entries[i].key) {
            return tab->entries[i].val;
        }
    }
    return -1;
}
