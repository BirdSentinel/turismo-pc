#include "car_db.h"
#include "garage_car.h"

char g_gtmenu_showroom_render_active = 0;
int g_gtmenu_showroom_car_shine = 0;

static void car_preview_set_visible(int visible)
{
    g_gtmenu_showroom_render_active = visible;
}

struct CarPreviewViewportRect {
    unsigned short x, y, w, h;
} __attribute__((aligned(4)));

struct MenuCarRequest {
    char prefix[9];
    char mode;
    unsigned short index;
    char *entry;
};

#if defined(VERSION_US) || defined(VERSION_EU)
#ifdef VERSION_US
int load_car_logo_us(char *name);
#else
int load_car_logo_eu(char *name);
#endif
#else
int car_logo_load(const char *name);
#endif

extern struct MenuCarRequest g_gtmenu_showroom_car_req;
void *garage_get_car(int index);
int garage_get_current_car(void);
void car_preview_set_color_gtmenu(int arg0, int arg1);
void car_preview_open_gtmenu(int arg0, struct CarPreviewViewportRect rect, int option, int arg3);

void car_preview_load_current_car(struct CarPreviewViewportRect *rect)
{
    struct CarDbEntry *entry;
    char *mode;
    GarageCar *car;
    struct MenuCarRequest *request;

    entry = car_db_get_table(13)->entries;
    mode = &g_gtmenu_showroom_car_req.mode;
    *mode = 2;
    if (garage_get_current_car() >= 0) {
        car = garage_get_car(garage_get_current_car());
        entry += car->code & 0xfff;
        request = (struct MenuCarRequest *)(mode - sizeof(request->prefix));
        request->entry = entry->code;
        request->index = car->code & 0xfff;
        car_preview_open_gtmenu((int)request, *rect, car->racing_modification != 0, 0);
        car_preview_set_color_gtmenu(0, car->code >> 12);
        g_gtmenu_showroom_car_shine = car->dirt;
#if defined(VERSION_US)
        load_car_logo_us(entry->code);
#elif defined(VERSION_EU)
        load_car_logo_eu(entry->code);
#else
        car_logo_load(entry->code);
#endif
    }
}

void car_preview_set_dirt(int dirt_level)
{
    g_gtmenu_showroom_car_shine = dirt_level;
}
