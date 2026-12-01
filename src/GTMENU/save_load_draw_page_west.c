#if defined(VERSION_US) || defined(VERSION_EU)
#include "save_load_state.h"

const char load_notfound_htm[20] = "load-notfound.htm";
const char save_formaterror_htm[24] = "save-formaterror.htm";
const char save_full_htm[16] = "save-full.htm";
const char load_error_htm[16] = "load-error.htm";
const char load_format_htm[16] = "load-format.htm";
const char load_cardbreak_htm[20] = "load-cardbreak.htm";
const char load_nocard_htm[16] = "load-nocard.htm";
const char save_formatting_htm[20] = "save-formatting.htm";
const char save_complete_htm[20] = "save-complete.htm";
const char load_loading_htm[20] = "load-loading.htm";
const char save_overwrite_htm[20] = "save-overwrite.htm";
const char load_confirm_htm[20] = "load-confirm.htm";
const char load_htm[12] = "load.htm";
const char save_error_htm[16] = "save-error.htm";
const char save_format_htm[16] = "save-format.htm";
const char save_cardbreak_htm[20] = "save-cardbreak.htm";
const char save_nocard_htm[16] = "save-nocard.htm";
const char save_saving_htm[16] = "save-saving.htm";
const char save_confirm_htm[20] = "save-confirm.htm";
const char save_htm[12] = "save.htm";

struct PulseState;
extern int g_gtmenu_west_mc_pulse_state;

void menu_font_select(int);
void menu_font_set_color(int);
void pulse_box(int, int, struct PulseState *);
void save_load_draw_choice(int, int);
void save_load_darken_other(int, int, int);
int save_load_hide_other(int, int, int);
#ifdef VERSION_EU
int save_load_draw_checking_eu(int);
#else
int save_load_draw_checking_us(int);
#endif

#ifdef VERSION_EU
int g_mc_rect_0[4] = { 0x00da007d, 0x0152013f, 0x00da0142, 0x01520204 };
int g_mc_rect_1[4] = { 0x014100e5, 0x019a013b, 0x01410142, 0x019a0198 };
int g_mc_rect_2[4] = { 0x011000a1, 0x01710109, 0x01100180, 0x017101e8 };
int g_mc_rect_3[4] = { 0x014100e5, 0x019a013b, 0x01440142, 0x019a0198 };
int confirm_boxes[4] = { 12517438, 20775231, 12517698, 20775491 };
int nocard_boxes[4] = { 14876734, 22020409, 14876985, 22020660 };
int format_boxes[4] = { 12845166, 21233982, 12845375, 21234191 };
int save_format_boxes[4] = { 13434976, 21102910, 13435199, 21103152 };
int loading_box[2] = { 0x01350122, 0x01800167 };
#else
int g_mc_rect_0[4] = { 0x00ca007d, 0x0142013f, 0x00ca0142, 0x01420204 };
int g_mc_rect_1[4] = { 0x013100e5, 0x018a013b, 0x01310142, 0x018a0198 };
int g_mc_rect_2[4] = { 0x010000a1, 0x01610109, 0x01000180, 0x016101e8 };
int g_mc_rect_3[4] = { 0x013100e5, 0x018a013b, 0x01340142, 0x018a0198 };
int confirm_boxes[4] = { 11468862, 19726655, 11469122, 19726915 };
int nocard_boxes[4] = { 13828158, 20971833, 13828409, 20972084 };
int format_boxes[4] = { 11796590, 20185406, 11796799, 20185615 };
int save_format_boxes[4] = { 12386400, 20054334, 12386623, 20054576 };
int loading_box[2] = { 0x01250122, 0x01700167 };
#endif

void save_load_draw_page(int ot)
{
    int boxes;

    menu_font_set_color(0x808080);
    menu_font_select(0);
    switch (g_gtmenu_saveload_state.page) {
    case 0:
        save_load_draw_choice(ot, g_gtmenu_saveload_state.slot);
        break;
    case 1:
        save_load_darken_other(ot, (int)confirm_boxes, g_gtmenu_saveload_state.slot);
        if (g_gtmenu_saveload_state.checking == 0)
            save_load_draw_choice(ot, g_gtmenu_saveload_state.cursor);
        else
#ifdef VERSION_EU
            save_load_draw_checking_eu(ot);
#else
            save_load_draw_checking_us(ot);
#endif
        break;
    case 3:
        pulse_box(ot, (int)loading_box, (struct PulseState *)&g_gtmenu_west_mc_pulse_state);
        break;
    case 6:
        save_load_hide_other(ot, (int)nocard_boxes, g_gtmenu_saveload_state.slot);
        break;
    case 8:
        boxes = (int)save_format_boxes;
        if (g_gtmenu_saveload_state.mode == 0)
            boxes = (int)format_boxes;
        save_load_hide_other(ot, boxes, g_gtmenu_saveload_state.slot);
        /* fall through */
    case 2:
    case 7:
    case 9:
        save_load_draw_choice(ot, g_gtmenu_saveload_state.cursor);
        break;
    }
}
#endif
