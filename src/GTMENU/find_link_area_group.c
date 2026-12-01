extern int g_gtmenu_link_group_list;
int strcmp();

int find_link_area_group(int group_name)
{
    int v1;
    int v2;

    v1 = g_gtmenu_link_group_list;
    if (v1 != 0) {
        v2 = v1 + 8;
        for (;;) {
            if (strcmp(v2, group_name) != 0) {
                v1 = *(int *)v1;
                v2 = v1 + 8;
                if (v1 != 0) {
                    continue;
                }
            }
            break;
        }
    }
    return v1;
}
