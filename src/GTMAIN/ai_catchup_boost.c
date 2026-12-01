/* Sets a computer car's catch-up scale (CarPhys.mass, 1/4096) from its lap
 * and distance differences: 1.0 up to the start gap, rising to 1 plus the
 * maximum boost at the peak gap. */
#include "car_physics.h"

extern int g_gtmain_ai_trail_boost_max_q12;
extern int g_gtmain_ai_trail_boost_start_gap;
extern volatile int g_gtmain_ai_trail_boost_peak_gap;

void ai_catchup_boost(CarPhys *car, int lap_diff, int pos_diff)
{
    int scale;

    if ((car->flags_3a & 0x10) != 0) {
        scale = 0x1000;
    } else if (lap_diff > 0 || pos_diff >= g_gtmain_ai_trail_boost_peak_gap) {
        scale = g_gtmain_ai_trail_boost_max_q12 + 0x1000;
    } else if (pos_diff > g_gtmain_ai_trail_boost_start_gap) {
        int ratio = ((long long)(pos_diff - g_gtmain_ai_trail_boost_start_gap) << 12) / (long long)(g_gtmain_ai_trail_boost_peak_gap - g_gtmain_ai_trail_boost_start_gap);
        scale = (ratio * g_gtmain_ai_trail_boost_max_q12) / 4096 + 0x1000;
    } else {
        scale = 0x1000;
    }
    car->mass = scale;
}
