extern char g_gtmenu_gtos_player_state[];
extern short g_gtmenu_garage_car_count;
int car_db_get_table();
int car_db_get_base();
void parts_mark_car_owned();
int lookup_car_db_entry();
int crt_memset();
int crt_memcpy();

int garage_add_car(int entry, int flags)
{
    int index;
    char *base;
    int model;
    int objectSlot;
    int info;
    int data;
    int block;
    int table;
    int templates;
    unsigned short dataIndex;
    int templateIndex;
    int object;
    unsigned short count;

    index = g_gtmenu_garage_car_count;
    base = g_gtmenu_gtos_player_state;
    model = (int)(base + (index * 96 + 492));
    objectSlot = (int)(base + (index * 4 + 92));
    info = car_db_get_base();
    data = car_db_get_table(13);
    block = car_db_get_table(0);
    table = data + 24;
    templates = block + 24;
    if (index >= 100) {
        return -1;
    }
    crt_memset(model, 0, 96);
    dataIndex = *(unsigned short *)(entry + 10);
#if defined(VERSION_US) || defined(VERSION_EU)
    templateIndex = lookup_car_db_entry(table + dataIndex * 424, info, 0);
#else
    templateIndex = lookup_car_db_entry(table + dataIndex * 448, info, 0);
#endif
    crt_memcpy(model, templates + templateIndex * 108, 108);
    *(short *)model = (*(unsigned short *)model - 1 & 0xfff) | (signed char)flags << 12;
    parts_mark_car_owned(model);
    object = *(int *)(entry + 16);
    if (object == 0) {
        *(int *)objectSlot = *(int *)(*(int *)(entry + 12) + 388);
    } else {
        *(int *)objectSlot = object;
    }
    count = *(unsigned short *)(base + 90);
    *(short *)(base + 90) = count + 1;
    return 0;
}
