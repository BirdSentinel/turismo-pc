/* Championship stage caption (Qualify, Final, Test Run) above the start countdown. */
#include "championship_stage.h"
#include "race_font.h"
#include "race_labels.h"

extern struct RaceResultLabel g_gtmain_caption_test_run_entry[];
extern struct RaceResultLabel g_gtmain_caption_qualify_entry[];
extern struct RaceResultLabel g_gtmain_caption_course_name_entry[];
extern short start_countdown_seconds;
void draw_start_countdown();
int font_set_face();
int font_set_tint();
int font_print_string();
void draw_championship_start_caption(int ot, int y, int stage, int second_line)
{
    if (start_countdown_seconds != 0) {
        font_set_face(RACE_FONT_24);
        font_set_tint(0x808080);
        if (stage == CHAMP_STAGE_QUALIFY) {
            font_print_string(ot, g_gtmain_caption_qualify_entry[0].x, y, g_gtmain_caption_qualify_entry[0].text);
            y += 28;
            if (second_line != 0) {
                font_print_string(ot, g_gtmain_caption_qualify_entry[1].x, y, g_gtmain_caption_qualify_entry[1].text);
            }
            y += 28;
        } else if (stage == CHAMP_STAGE_FINAL) {
            font_print_string(ot, g_gtmain_caption_course_name_entry[0].x, y, g_gtmain_caption_course_name_entry[0].text);
            y += 28;
            if (second_line != 0) {
                font_print_string(ot, g_gtmain_caption_course_name_entry[1].x, y, g_gtmain_caption_course_name_entry[1].text);
            }
            y += 28;
        } else {
            font_print_string(ot, g_gtmain_caption_test_run_entry[0].x, y, g_gtmain_caption_test_run_entry[0].text);
            y += 28;
            if (second_line != 0) {
                font_print_string(ot, g_gtmain_caption_test_run_entry[2].x, y, g_gtmain_caption_test_run_entry[2].text);
            }
            y += 28;
        }
        y += 16;
    } else if (stage == CHAMP_STAGE_QUALIFY) {
        y += 28;
    } else {
        y += 56;
    }
    draw_start_countdown(ot, y);
}
