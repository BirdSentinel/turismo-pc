/* Steps every car once per frame: physics, standings, vibration, wheel smoke and the license test result. */
#include "car_physics.h"

extern signed char g_gtmain_pit_menu_stage_flag;
extern int g_gtmain_session_exit_code;
extern short g_gtmain_finish_phase;
extern char g_gtmain_car_slots[];
extern short g_gtmain_active_car_count;
void update_car_vibration();
void sort_race_standings();
void evaluate_license_test_result();
int alloc_smoke_particle();
void init_smoke_particle();
void step_race_physics();

/* A smoke particle; update_smoke_particles raises y and counts life down. */
typedef struct {
    char lead_padding[12];
    Vec3i pos;
    char before_life_padding[6];
    short life;
} SmokeParticle;

void update_race_cars(void)
{
    CarSlot *car;
    int i, j;
    int smoke;
    SmokeParticle *particle;

    step_race_physics();
    if (g_gtmain_finish_phase) {
        sort_race_standings();
    }
    car = (CarSlot *)g_gtmain_car_slots;
    for (i = 0; i < g_gtmain_active_car_count; i++, car++) {
        update_car_vibration(car);
        for (j = 0; j < 4; j++) {
            smoke = car->phys.w[j].smoke;
            if (smoke >= 0x80) {
                particle = (SmokeParticle *)alloc_smoke_particle();
                if (particle) {
                    init_smoke_particle(particle);
                    particle->pos = car->wheel_place[j].pos;
                    particle->life = smoke * 16;
                }
            }
        }
    }
    evaluate_license_test_result();
    if (((CarSlot *)g_gtmain_car_slots)->phys.timer_0c && g_gtmain_pit_menu_stage_flag) {
        *(char *)&g_gtmain_session_exit_code = 5;
    }
}
