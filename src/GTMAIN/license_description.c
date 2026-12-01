/* License test description display and scroll limit. */

#include "license_description.h"
#include "license_test_info.h"

extern signed char g_gtmain_license_desc_scroll_max;
void draw_license_briefing_screen();

#ifdef VERSION_US
extern int g_gtmain_us_ot_cur_prio2_hud;
extern char g_gtmain_us_str_license_at[];
int license_description_scroll_limit_west();
#elif defined(VERSION_EU)
extern int g_gtmain_eu_ot_cur_prio2_hud;
extern char g_gtmain_eu_str_license_at[];
int license_description_scroll_limit_west();
#else
extern const char g_gtmain_transmission_at[4], g_gtmain_transmission_mt[4];
extern int g_gtmain_ot_cur_prio2_hud;
int license_description_scroll_limit();
#endif

void draw_license_test_description(void)
{
    const struct LicenseTestInfo *test;
    int text;

    test = current_license_test();
#if defined(VERSION_US) || defined(VERSION_EU)
    text = test->test_index;
#else
    text = (int)test->description;
#endif
#ifdef VERSION_US
    draw_license_briefing_screen(g_gtmain_us_ot_cur_prio2_hud, (int)g_gtmain_us_str_license_at, (int)(g_gtmain_us_str_license_at + 302), text);
    g_gtmain_license_desc_scroll_max = license_description_scroll_limit_west(text);
#elif defined(VERSION_EU)
    draw_license_briefing_screen(g_gtmain_eu_ot_cur_prio2_hud, (int)g_gtmain_eu_str_license_at, (int)(g_gtmain_eu_str_license_at + 302), text);
    g_gtmain_license_desc_scroll_max = license_description_scroll_limit_west(text);
#else
    draw_license_briefing_screen(g_gtmain_ot_cur_prio2_hud, (int)g_gtmain_transmission_at, (int)g_gtmain_transmission_mt, text);
    g_gtmain_license_desc_scroll_max = license_description_scroll_limit(text);
#endif
}
