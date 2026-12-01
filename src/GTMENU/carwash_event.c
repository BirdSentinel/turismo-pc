#include "page_draw.h"

#include "menu_event.h"

short carwash_spin = 5;
short carwash_frames = 0;
extern short g_gtmenu_carwash_dirt_level;
extern short g_gtmenu_carwash_dirt_step;
int menu_play_sfx_gtmenu();
void car_preview_rotate_yaw();
void car_preview_set_dirt();
void carwash_close(void);
int carwash_command();
void carwash_draw();

void carwash_event(MenuEvent *event)
{
    short frames;
    short dirt;

    switch (event->type) {
    case MENU_EVENT_DRAW:
        car_preview_rotate_yaw(carwash_spin);
        frames = carwash_frames;
        if (frames > 0) {
            if ((short)(frames % 22) == 0) {
                menu_play_sfx_gtmenu(7);
            }
            dirt = g_gtmenu_carwash_dirt_level - g_gtmenu_carwash_dirt_step;
            g_gtmenu_carwash_dirt_level = dirt;
            car_preview_set_dirt(dirt);
            carwash_frames--;
        } else {
            carwash_spin = 5;
        }
        carwash_draw(event->param);
        draw_menu_page(event->param);
        break;
    case MENU_EVENT_PAD_PRESS:
        if ((event->buttons & 0x9000) != 0) {
            menu_play_sfx_gtmenu(3);
            carwash_close();
        } else if ((event->buttons & 0x6000) != 0) {
            carwash_command();
        }
        break;
    }
}
