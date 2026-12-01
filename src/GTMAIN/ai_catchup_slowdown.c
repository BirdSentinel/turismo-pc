/* Sets a leading computer car's catch-up scale (CarPhys.mass, 1/4096) from its
 * lap and distance differences: 1.0 up to the start gap, falling to 1 less the
 * maximum slowdown at the peak gap. */
#include "car_physics.h"

extern int g_gtmain_ai_lead_slowdown_peak_gap;
extern int g_gtmain_ai_lead_slowdown_max_q12;
extern int g_gtmain_ai_lead_slowdown_start_gap;

void ai_catchup_slowdown(CarPhys *car, int lap_diff, int pos_diff)
{
    int scale;

    if (lap_diff > 0 || pos_diff >= g_gtmain_ai_lead_slowdown_peak_gap) {
        scale = 4096 - g_gtmain_ai_lead_slowdown_max_q12;
    } else if (pos_diff > g_gtmain_ai_lead_slowdown_start_gap) {
        int ratio = ((long long)(pos_diff - g_gtmain_ai_lead_slowdown_start_gap) << 12) / (long long)(g_gtmain_ai_lead_slowdown_peak_gap - g_gtmain_ai_lead_slowdown_start_gap);
        scale = 4096 - (ratio * g_gtmain_ai_lead_slowdown_max_q12) / 4096;
    } else {
        scale = 4096;
    }
    car->mass = scale;
}
