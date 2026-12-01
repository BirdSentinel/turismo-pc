/* Draws every car in the race: sorts each by distance from the camera,
   sets its camera visibility and draws its model unless it carries the camera. */
#include "car_physics.h"

/* The scratchpad draw context the car models are drawn into. */
struct CarRenderOutput {
    char lead_padding[0x38c];
    short image;
    short pad38e;
    int count;
    char before_base_padding[0xc];
    int base;
};

extern int g_gtmain_car_render_sort_head;
extern short g_gtmain_race_display_frame;
struct IntBox {
    int val;
};

extern int g_gtmain_ot_cur_prio5_world;
extern char g_gtmain_car_slots[];
extern short g_gtmain_active_car_count;
#if defined(VERSION_US)
extern short g_gtmain_us_countdown_secs;
extern unsigned char g_gtmain_ghost_visibility_flag;
#elif defined(VERSION_EU)
extern int g_gtmain_eu_countdown_secs;
extern unsigned char g_gtmain_ghost_visibility_flag;
#endif

int car_camera_visibility();
int car_is_bumper_camera();
int camera_follows_car();
void sort_car_by_camera_distance();
void reset_car_render_lighting();
int draw_car_model();

void draw_race_cars(struct CarRenderOutput *dest)
{
    CarSlot *car;
    int i;
    int ot;
    struct CarRenderOutput *out;

    car = (CarSlot *)g_gtmain_car_slots;
    /* kept: the plain forms of this copy and the ot read compile differently; cause not established */
    out = dest;
    g_gtmain_car_render_sort_head = 0;
    reset_car_render_lighting(out);
    ot = ((struct IntBox *)&g_gtmain_ot_cur_prio5_world)->val;
    out->image = 0;
    out->count = 0x10000000;
    out->base = ot;
    for (i = 0; i < g_gtmain_active_car_count; i++, car++) {
        if (car->flags & 1) {
            if (car->driver == 3) {
#if defined(VERSION_US)
                if (g_gtmain_us_countdown_secs != 0) {
                    continue;
                }
#elif defined(VERSION_EU)
                if (*(short *)&g_gtmain_eu_countdown_secs != 0) {
                    continue;
                }
#endif
                {
                    /* kept: the plain form compiles differently; cause not established */
                    register unsigned int frame __asm__("$3") = (unsigned short)g_gtmain_race_display_frame;
                    register int next __asm__("$2") = frame + 1;
                    frame &= 1;
                    __asm__ volatile("lui $1, %%hi(g_gtmain_race_display_frame)
	"
                                     "sh %1, %%lo(g_gtmain_race_display_frame)($1)"
                                     : "=m"(g_gtmain_race_display_frame) : "r"(next), "r"(frame));
                    if (!frame) {
                        continue;
                    }
                }
#if defined(VERSION_US) || defined(VERSION_EU)
                if (g_gtmain_ghost_visibility_flag != 0) {
                    continue;
                }
#endif
            }
            sort_car_by_camera_distance(car);
            car->camera_visibility = car_camera_visibility(car);
            if (!car_is_bumper_camera(car)) {
                draw_car_model(out, car, camera_follows_car(car) != 0);
            }
        }
    }
}
