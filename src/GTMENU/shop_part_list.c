void shop_lists_clear(void);
void part_list_populate(signed char, signed char, int);

static void shop_build_part_list(signed char a0, signed char a1, int a2, int a3)
{
    if (a3 == 0) {
        shop_lists_clear();
    }
    part_list_populate(a0, a1, a2);
}
