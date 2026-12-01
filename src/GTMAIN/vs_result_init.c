#include "gt_screen_descriptor.h"
#include "result_menu.h"

/* VS results screen setup: titles the screen for the winner or a draw, formats
   the total time, looks up the car and course names and starts the music. */
#if !defined(VERSION_US) && !defined(VERSION_EU)
extern char g_jp_str_800928E8[];
extern char g_jp_str_800928F8[];
extern char g_jp_str_80092908[];
#endif

#if defined(VERSION_US) || defined(VERSION_EU)
extern struct GTScreenDescriptor vs_result_screen;
#else
extern char vs_result_screen[];
#endif
extern unsigned char current_course;
#if defined(VERSION_US) || defined(VERSION_EU)
extern char g_gtmain_loc_string_block[];
#endif
void result_start_music(int);
char *strip_arcade_course_prefix(char *);
int car_name_by_index();
char *format_race_time(char *text, unsigned int value);
int course_name_by_index(int);

int vs_result_init(void)
{
    struct GTScreenDescriptor *screen;
#if defined(VERSION_US) || defined(VERSION_EU)
    char *title;
#endif
    int winner;
    struct ResultMenu *menu = &RESULT_MENU;

    screen = (struct GTScreenDescriptor *)&vs_result_screen;
    __asm__("" : "=r"(screen) : "0"(screen));
#if defined(VERSION_US) || defined(VERSION_EU)
    title = g_gtmain_loc_string_block + 0x76a;
    __asm__("" : "=r"(title) : "0"(title));
    screen->title = title;
    winner = menu->new_record;
    __asm__("" : "=r"(winner) : "0"(winner));
    switch (winner) {
    case 0:
        screen->title = title - 0x30;
        break;
    case 1:
        screen->title = title - 0x18;
        break;
    }
#else
    screen->title = g_jp_str_80092908;
    winner = menu->new_record;
    __asm__("" : "=r"(winner) : "0"(winner));
    switch (winner) {
    case 0:
        screen->title = g_jp_str_800928E8;
        break;
    case 1:
        screen->title = g_jp_str_800928F8;
        break;
    }
#endif
    format_race_time(menu->total_text, menu->total);
    menu->car_name = (char *)car_name_by_index(((unsigned short *)menu->total_records)[4]);
    menu->course_name = strip_arcade_course_prefix((char *)course_name_by_index(current_course));
    result_start_music(2);
    return 0;
}
