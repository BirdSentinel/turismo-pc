/* Gives each car slot the index of its car's texture page (one per distinct car id) and its
 * own CLUT index; returns 1 or 2 when the ids or the slots exceed the loader's limits. */
typedef struct {
    unsigned short id;
    unsigned char color;
    unsigned char after_color_padding;
    unsigned short clut;
    unsigned short tpage;
    char tail_padding[76 - 8];
} CarAssetSlot;

extern short g_gtmain_car_loader_tex_limit;
extern short g_gtmain_car_loader_pal_limit;

int car_assign_asset_slots(CarAssetSlot *slots, int count, int *ids, int *tags, int *id_count, int *tag_count)
{
    int i, j, id, tag, n_ids = 0, n_tags = 0;
    for (i = 0; i < count; i++) {
        tag = slots[i].color;
        id = slots[i].id;
        for (j = 0; j < n_ids; j++) {
            if (ids[j] == id) break;
        }
        if (j == n_ids) {
            ids[n_ids] = id;
            n_ids++;
        }
        tag = (tag << 16) | id;
        slots[i].tpage = j;
        tags[n_tags] = tag;
        slots[i].clut = n_tags;
        n_tags++;
    }
    *id_count = n_ids;
    *tag_count = n_tags;
    if (n_ids > g_gtmain_car_loader_tex_limit) {
        return 1;
    }
    if (n_tags > g_gtmain_car_loader_pal_limit) {
        return 2;
    }
    return 0;
}
