#ifndef GTMAIN_RESULT_MENU_H
#define GTMAIN_RESULT_MENU_H

#include "machine_get.h"
#include "scroll_menu.h"

/* The race, speed-test and VS results and name-entry screens' record, laid
   over the work area screens share; arc_result_menu and vs_result_init set it up. */
struct ResultMenu {
    short total_slide;
    short lap_slide;
    short rank_slide;           /* -1, then 6 when the rank slides in at timer 66; nothing reads it */
    short laps_shown;
    short timer;
    short after_timer_padding;               /* nothing reads or writes it */
    short car_yaw;              /* 4096 per turn */
    char color_cycle;           /* 0-3, stepped each frame; picks the rank colour */
    char give_machine;          /* nonzero: name entry continues to the machine-get screen */
    char mode;
    unsigned char new_record;   /* bit 0: lap record, bit 1: total record; VS: the winner */
    short rank;
    char *lap_records;
    char *total_records;
    unsigned int *laps;         /* one time per lap */
    unsigned int total;
    short lap_count;
    char *car_name;
    char *course_name;
    char name[256];
    MachineGetState machine_get;
    char total_text[16];
    char lap_text[100][16];
    char lap_record[100];       /* 1: the lap's time is the new lap record */
    struct ScrollMenuItem items[100];
    struct ScrollMenu scroll;
};

extern char g_gtmain_menu_work_area[];
#define RESULT_MENU (*(struct ResultMenu *)g_gtmain_menu_work_area)

#endif
