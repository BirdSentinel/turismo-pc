extern unsigned char g_gtmain_catchup_boost_cfg[3];
extern unsigned char g_gtmain_boost_and_tire_tune_bytes[];
extern int g_gtmain_catchup_boost_max_q12;
extern int g_gtmain_catchup_boost_start_gap;
extern int g_gtmain_catchup_boost_peak_gap;
extern int g_gtmain_ai_lead_slowdown_max_q12;
extern int g_gtmain_ai_lead_slowdown_start_gap;
extern int g_gtmain_ai_lead_slowdown_peak_gap;
extern int g_gtmain_ai_trail_boost_max_q12;
extern int g_gtmain_ai_trail_boost_start_gap;
extern int g_gtmain_ai_trail_boost_peak_gap;
extern int g_gtmain_ai_base_handicap_q12;
#if defined(VERSION_US) || defined(VERSION_EU)
extern int g_gtmain_ai_handicap_global_scale;
#endif

asm(".extern g_gtmain_ai_base_handicap_q12, 4");

void catchup_params_init(int enable)
{
    if (enable) {
        g_gtmain_catchup_boost_start_gap = g_gtmain_catchup_boost_cfg[1] << 16;
        g_gtmain_catchup_boost_peak_gap = g_gtmain_catchup_boost_cfg[2] << 16;
        g_gtmain_catchup_boost_max_q12 = (g_gtmain_catchup_boost_cfg[0] << 12) / 100;
        g_gtmain_ai_lead_slowdown_start_gap = g_gtmain_boost_and_tire_tune_bytes[4] << 16;
        g_gtmain_ai_lead_slowdown_peak_gap = g_gtmain_boost_and_tire_tune_bytes[5] * 10 << 16;
        g_gtmain_ai_lead_slowdown_max_q12 = (g_gtmain_boost_and_tire_tune_bytes[3] << 12) / 100;
        g_gtmain_ai_trail_boost_start_gap = g_gtmain_boost_and_tire_tune_bytes[7] << 16;
        g_gtmain_ai_trail_boost_peak_gap = g_gtmain_boost_and_tire_tune_bytes[8] * 10 << 16;
        g_gtmain_ai_trail_boost_max_q12 = (g_gtmain_boost_and_tire_tune_bytes[6] << 12) / 100;
#if defined(VERSION_US) || defined(VERSION_EU)
        g_gtmain_ai_base_handicap_q12 = (g_gtmain_boost_and_tire_tune_bytes[0] * g_gtmain_ai_handicap_global_scale) / 100;
#else
        g_gtmain_ai_base_handicap_q12 = (g_gtmain_boost_and_tire_tune_bytes[0] << 12) / 100;
#endif
    } else {
        g_gtmain_catchup_boost_start_gap = 0;
        g_gtmain_catchup_boost_peak_gap = 0;
        g_gtmain_catchup_boost_max_q12 = 0;
        g_gtmain_ai_lead_slowdown_start_gap = 0;
        g_gtmain_ai_lead_slowdown_peak_gap = 0;
        g_gtmain_ai_lead_slowdown_max_q12 = 0;
        g_gtmain_ai_trail_boost_start_gap = 0;
        g_gtmain_ai_trail_boost_peak_gap = 0;
        g_gtmain_ai_trail_boost_max_q12 = 0;
#if defined(VERSION_US) || defined(VERSION_EU)
        g_gtmain_ai_base_handicap_q12 = g_gtmain_ai_handicap_global_scale;
#else
        g_gtmain_ai_base_handicap_q12 = 0x1000;
#endif
    }
}
int g_gtmain_catchup_boost_max_q12 = 819;
int g_gtmain_catchup_boost_start_gap = 0xa0000;
int g_gtmain_catchup_boost_peak_gap = 0x140000;
int g_gtmain_ai_lead_slowdown_max_q12 = 409;
int g_gtmain_ai_lead_slowdown_start_gap = 0xa0000;
int g_gtmain_ai_lead_slowdown_peak_gap = 0x320000;
int g_gtmain_ai_trail_boost_max_q12 = 409;
int g_gtmain_ai_trail_boost_start_gap = 0x320000;
int g_gtmain_ai_trail_boost_peak_gap = 0x640000;
int g_gtmain_ai_base_handicap_q12 = 0x1000;
