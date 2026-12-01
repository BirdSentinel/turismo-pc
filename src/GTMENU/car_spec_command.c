/* Car-spec page: its state, the rotary car table and the page's link commands. */
#include "rotary_car.h"

extern const char g_f67c_car_0[];
extern const char g_f67c_car_1[];
extern const char g_f67c_car_2[];
extern const char g_f67c_car_3[];
extern const char g_f67c_car_4[];
extern const char g_f67c_car_5[];
extern const char g_f67c_car_6[];
extern const char g_f67c_car_7[];
extern const char g_f67c_car_8[];
extern const char g_f67c_car_9[];
extern const char g_f67c_car_10[];

short car_spec_return_page = 0;
char car_spec_mode = 0;
char car_spec_page = 0;
int car_spec_car = 0;
int g_gtmenu_car_spec_record = 0;
int car_spec_power = 0;

RotaryCar g_gtmenu_rotary_car_table[12] = {
    { (char *)g_f67c_car_0, 2 },
    { (char *)g_f67c_car_1, 3 },
    { (char *)g_f67c_car_2, 2 },
    { (char *)g_f67c_car_3, 2 },
    { (char *)g_f67c_car_4, 2 },
    { (char *)g_f67c_car_5, 2 },
    { (char *)g_f67c_car_6, 2 },
    { (char *)g_f67c_car_7, 2 },
    { (char *)g_f67c_car_8, 2 },
    { (char *)g_f67c_car_9, 4 },
    { (char *)g_f67c_car_10, 2 },
    { 0, 0 },
};

extern char *g_gtmenu_hovered_link_cmd;

void menu_play_sfx_gtmenu(int);
void load_menu_page(const char *);
void car_spec_close(void);
void car_spec_restore_default_event(void);
int dispatch_menu_command(void);
int strcmp(const char *, const char *);

static const char g_carspec_1[] = "CARSPEC_1";
const char g_car_spec_htm[] = "CAR-SPEC.HTM";

int car_spec_command(void)
{
    int mode = car_spec_mode;
    int handled = 0;
    const char *command = g_gtmenu_hovered_link_cmd;

    if (mode == 2) {
        if (strcmp(command, g_carspec_1) == 0) {
            menu_play_sfx_gtmenu(5);
            handled = 1;
            load_menu_page(g_car_spec_htm);
            car_spec_page = 0;
        } else if (strcmp(command, "CARSPEC_2") == 0) {
            menu_play_sfx_gtmenu(5);
            handled = 1;
            load_menu_page("CAR-SPEC2.HTM");
            car_spec_page = 1;
        }
    }
    if (!handled) {
        if (strcmp(command, "CARSPEC_BACK") == 0) {
            menu_play_sfx_gtmenu(5);
            handled = 1;
            car_spec_close();
        } else if (dispatch_menu_command() != 0) {
            handled = 1;
            car_spec_restore_default_event();
        } else {
            menu_play_sfx_gtmenu(6);
        }
    }
    return handled;
}
