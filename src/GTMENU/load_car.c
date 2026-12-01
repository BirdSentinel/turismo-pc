typedef struct {
    short car_index;
    unsigned char color_index;
    unsigned char pad[73];
} CarPreviewSlot;

extern CarPreviewSlot g_gtmenu_car_preview_slots[16];
extern char g_gtmenu_car_model_mem_buf[];
extern short g_gtmenu_showroom_car_yaw;
extern short g_gtmenu_showroom_cam_zoom;
extern int g_gtmenu_car_preview_flags;
int get_car_color_count_gtmenu(void);
void load_car_slots(void *, int, void *, void *);

static void load_car_preview_slots(short a0)
{
    unsigned char buf[0xc000];
    char *ptr;
    int i;
    int v;
    CarPreviewSlot *p;

    for (i = 0; i < 16; i++) {
        g_gtmenu_car_preview_slots[i].color_index = i;
        g_gtmenu_car_preview_slots[i].car_index = a0;
    }
    ptr = g_gtmenu_car_model_mem_buf;
    v = get_car_color_count_gtmenu();
    p = g_gtmenu_car_preview_slots;
    __asm__("" : "=r"(p) : "0"(p));
    load_car_slots(p, v, &ptr, buf);
    g_gtmenu_showroom_cam_zoom = 900;
    g_gtmenu_showroom_car_yaw = -100;
    g_gtmenu_car_preview_flags = 0x10000000;
}

#include <stdio.h>
#include "car_file_config.h"

static const unsigned short k_gtmenu_car_vram_tpages[2] = { 0x001e, 0x0000 };
static const unsigned short k_gtmenu_car_vram_cluts[16] = {
    0x782c, 0x792c, 0x7a2c, 0x7b2c, 0x7c2c, 0x7d2c, 0x7e2c, 0x7f2c,
    0x7830, 0x7930, 0x7a30, 0x7b30, 0x7c30, 0x7d30, 0x7e30, 0x7f30,
};
int loaded_car_index = -1;
extern char g_gtmenu_car_file_io_buf[];
static void load_car_preview_slots();
int find_carcode_index(int);
void car_file_set_base(int);
int car_file_path(void);
void car_file_open(int, int);
int crt_strcpy();

int load_car(int request, int option, int load_flags)
{
    char code[8];
    int ret;
    int idx;

    crt_strcpy(code, *(char **)(request + 0xc));
    if (option != 0) {
        code[4] = 'r';
    }
    printf("CARCODE=%s\n", code);
    idx = find_carcode_index((int)code);
    if (idx != loaded_car_index) {
        loaded_car_index = idx;
        configure_car_file((char *)car_file_path(), k_gtmenu_car_vram_tpages, k_gtmenu_car_vram_cluts, 1, 0x10);
        car_file_open((int)g_gtmenu_car_file_io_buf, 0x4000);
        car_file_set_base(0);
        load_car_preview_slots(loaded_car_index, load_flags);
        ret = 1;
    } else {
        ret = 0;
    }
    return ret;
}
