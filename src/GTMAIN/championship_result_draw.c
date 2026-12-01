extern short g_gtmain_finish_phase_timer;
#if defined(VERSION_US) || defined(VERSION_EU)
extern char g_gtmain_loc_string_block[];
#else
const unsigned char replay_label[8] = "REPLAY";
const unsigned char next_label[8] = "NEXT";
#endif
void draw_race_standings();
void draw_championship_standings();
#ifdef VERSION_EU
void draw_result_banner_eu();
#else
void draw_result_banner();
#endif
void draw_two_choice_boxes(void *, void *, void *);
void draw_choice_footer_bar();

void championship_result_draw(void *ot, int page, int prompt)
{
    int cnt = g_gtmain_finish_phase_timer >> 3;
    if (page == 0) {
        draw_race_standings(ot, 64, cnt);
    } else {
        draw_championship_standings(ot, 64, cnt, page - 1);
    }
#ifdef VERSION_EU
    draw_result_banner_eu(ot, 15, 112);
#else
    draw_result_banner(ot, 15, 112);
#endif
    if (prompt != 0 && cnt >= 6) {
#if defined(VERSION_US) || defined(VERSION_EU)
        draw_two_choice_boxes(ot, g_gtmain_loc_string_block + 0x16ed, g_gtmain_loc_string_block + 0x1689);
#else
        draw_two_choice_boxes(ot, replay_label, next_label);
#endif
    }
    draw_choice_footer_bar(ot);
}
