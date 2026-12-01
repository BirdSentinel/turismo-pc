/* Battle races: sets one car's catch-up scale (CarPhys.mass, 1/4096) from how far
 * the other car leads it, as ai_catchup_boost does for computer cars. */
#include "car_physics.h"

extern int g_gtmain_catchup_boost_max_q12;
extern int g_gtmain_catchup_boost_start_gap;
extern volatile int g_gtmain_catchup_boost_peak_gap;
#if defined(VERSION_US) || defined(VERSION_EU)
extern int g_gtmain_ai_handicap_global_scale;
#endif

void battle_apply_catchup(CarPhys *other, CarPhys *car, int lap_diff, int pos_diff)
{
    int scale;

    if ((car->flags_3a & 0x10) != 0 || lap_diff < 0) {
        scale = 0x1000;
    } else if (lap_diff > 0 || pos_diff >= g_gtmain_catchup_boost_peak_gap) {
        scale = g_gtmain_catchup_boost_max_q12 + 0x1000;
    } else if (pos_diff > g_gtmain_catchup_boost_start_gap) {
        int ratio = ((long long)(pos_diff - g_gtmain_catchup_boost_start_gap) << 12) / (long long)(g_gtmain_catchup_boost_peak_gap - g_gtmain_catchup_boost_start_gap);
        scale = (ratio * g_gtmain_catchup_boost_max_q12) / 4096 + 0x1000;
    } else {
        scale = 0x1000;
    }
#if defined(VERSION_US) || defined(VERSION_EU)
    car->mass = (scale * g_gtmain_ai_handicap_global_scale) / 4096;
#else
    car->mass = scale;
#endif
}
