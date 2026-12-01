#ifndef GTOS_MENU_COMMAND_H
#define GTOS_MENU_COMMAND_H

/* Per-player pairs are indexed by player (0 = 1P, 1 = 2P). */
struct MenuCommand {
    char command;
    char mode;
    char selection;
    signed char maker[2];
    signed char model[2];   /* column of the arcade car-name table row */
    signed char car_color[2];
    signed char setting[2]; /* "Setting type" list: Racing, Drift */
    signed char gear[2];    /* "Gear Type" list: AT, MT */
    signed char course;
};

extern struct MenuCommand g_gtos_menu_cmd;

#endif
