int scroll_list_render_gtmenu();

void list_garage_draw(int ot, int element)
{
    int obj;

    obj = *(int *)(element + 8);
    if (obj != 0 && *(int *)obj == 3) {
        scroll_list_render_gtmenu(ot, obj);
    }
}
