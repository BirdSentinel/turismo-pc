#include "special_car_link.h"

extern int g_gtmenu_exit_flags;

extern const char k_gtmenu_cmd_course8[];
extern const char k_gtmenu_cmd_coursebr[];
extern const char k_gtmenu_cmd_coursear[];
extern const char k_gtmenu_cmd_course9r[];
extern const char k_gtmenu_cmd_course7r[];
extern const char k_gtmenu_cmd_course6r[];
extern const char k_gtmenu_cmd_course5r[];
extern const char k_gtmenu_cmd_course4r[];
extern const char k_gtmenu_cmd_course3r[];
extern const char k_gtmenu_cmd_course2r[];
extern const char k_gtmenu_cmd_course1r[];
extern const char k_gtmenu_cmd_courseb[];
extern const char k_gtmenu_cmd_coursea[];
extern const char k_gtmenu_cmd_course9[];
extern const char k_gtmenu_cmd_course7[];
extern const char k_gtmenu_cmd_course6[];
extern const char k_gtmenu_cmd_course5[];
extern const char k_gtmenu_cmd_course4[];
extern const char k_gtmenu_cmd_course3[];
extern const char k_gtmenu_cmd_course2[];
extern const char k_gtmenu_cmd_course1[];
static char *g_gtmenu_course_cmd_table[21] = {
    (void *)&k_gtmenu_cmd_course1, (void *)&k_gtmenu_cmd_course2, (void *)&k_gtmenu_cmd_course3, (void *)&k_gtmenu_cmd_course4,
    (void *)&k_gtmenu_cmd_course5, (void *)&k_gtmenu_cmd_course6, (void *)&k_gtmenu_cmd_course7, (void *)&k_gtmenu_cmd_course9,
    (void *)&k_gtmenu_cmd_coursea, (void *)&k_gtmenu_cmd_courseb, (void *)&k_gtmenu_cmd_course1r, (void *)&k_gtmenu_cmd_course2r,
    (void *)&k_gtmenu_cmd_course3r, (void *)&k_gtmenu_cmd_course4r, (void *)&k_gtmenu_cmd_course5r, (void *)&k_gtmenu_cmd_course6r,
    (void *)&k_gtmenu_cmd_course7r, (void *)&k_gtmenu_cmd_course9r, (void *)&k_gtmenu_cmd_coursear, (void *)&k_gtmenu_cmd_coursebr,
    (void *)&k_gtmenu_cmd_course8,
};

extern const char k_gtmenu_cmd_license_b8[];
extern const char k_gtmenu_cmd_license_b7[];
extern const char k_gtmenu_cmd_license_b6[];
extern const char k_gtmenu_cmd_license_b5[];
extern const char k_gtmenu_cmd_license_b4[];
extern const char k_gtmenu_cmd_license_b3[];
extern const char k_gtmenu_cmd_license_b2[];
extern const char k_gtmenu_cmd_license_b1[];
static char *g_gtmenu_license_b_cmd_table[8] = {
    (void *)&k_gtmenu_cmd_license_b1, (void *)&k_gtmenu_cmd_license_b2, (void *)&k_gtmenu_cmd_license_b3, (void *)&k_gtmenu_cmd_license_b4,
    (void *)&k_gtmenu_cmd_license_b5, (void *)&k_gtmenu_cmd_license_b6, (void *)&k_gtmenu_cmd_license_b7, (void *)&k_gtmenu_cmd_license_b8,
};

extern const char k_gtmenu_cmd_license_a8[];
extern const char k_gtmenu_cmd_license_a7[];
extern const char k_gtmenu_cmd_license_a6[];
extern const char k_gtmenu_cmd_license_a5[];
extern const char k_gtmenu_cmd_license_a4[];
extern const char k_gtmenu_cmd_license_a3[];
extern const char k_gtmenu_cmd_license_a2[];
extern const char k_gtmenu_cmd_license_a1[];
static char *g_gtmenu_license_a_cmd_table[8] = {
    (void *)&k_gtmenu_cmd_license_a1, (void *)&k_gtmenu_cmd_license_a2, (void *)&k_gtmenu_cmd_license_a3, (void *)&k_gtmenu_cmd_license_a4,
    (void *)&k_gtmenu_cmd_license_a5, (void *)&k_gtmenu_cmd_license_a6, (void *)&k_gtmenu_cmd_license_a7, (void *)&k_gtmenu_cmd_license_a8,
};

extern const char k_gtmenu_cmd_license_ia8[];
extern const char k_gtmenu_cmd_license_ia7[];
extern const char k_gtmenu_cmd_license_ia6[];
extern const char k_gtmenu_cmd_license_ia5[];
extern const char k_gtmenu_cmd_license_ia4[];
extern const char k_gtmenu_cmd_license_ia3[];
extern const char k_gtmenu_cmd_license_ia2[];
extern const char k_gtmenu_cmd_license_ia1[];
static char *g_gtmenu_license_ia_cmd_table[8] = {
    (void *)&k_gtmenu_cmd_license_ia1, (void *)&k_gtmenu_cmd_license_ia2, (void *)&k_gtmenu_cmd_license_ia3, (void *)&k_gtmenu_cmd_license_ia4,
    (void *)&k_gtmenu_cmd_license_ia5, (void *)&k_gtmenu_cmd_license_ia6, (void *)&k_gtmenu_cmd_license_ia7, (void *)&k_gtmenu_cmd_license_ia8,
};

extern const char k_gtmenu_cmd_champ_cw[];
extern const char k_gtmenu_cmd_champ_cg[];
extern const char k_gtmenu_cmd_champ_cc[];
extern const char k_gtmenu_cmd_champ_cs[];
static char *g_gtmenu_us_eu_exit_flags[4] = {
    (void *)&k_gtmenu_cmd_champ_cs, (void *)&k_gtmenu_cmd_champ_cc, (void *)&k_gtmenu_cmd_champ_cg, (void *)&k_gtmenu_cmd_champ_cw,
};
extern const char k_gtmenu_cmd_champ_s4[];
extern const char k_gtmenu_cmd_champ_sfr[];
extern const char k_gtmenu_cmd_champ_sff[];
extern const char k_gtmenu_cmd_champ_sl[];
extern const char k_gtmenu_cmd_champ_st[];
extern const char k_gtmenu_cmd_champ_sn[];
extern const char k_gtmenu_cmd_special_ds[];
extern const char k_gtmenu_cmd_special_hifi[];
extern const char k_gtmenu_cmd_special_112[];
extern const char k_gtmenu_cmd_special_11[];
extern const char k_gtmenu_cmd_special_300k[];
extern const char k_gtmenu_cmd_special_ba[];
extern const char k_gtmenu_cmd_special_jb[];
extern const char k_gtmenu_cmd_special_ja[];
extern const char k_gtmenu_cmd_special_mega[];
extern const char k_gtmenu_cmd_special_max[];
extern const char k_gtmenu_cmd_special_1000[];
extern const char k_gtmenu_cmd_special_400[];
#if defined(VERSION_US) || defined(VERSION_EU)
typedef struct {
    char *name;
    int id;
} EventEntry;
EventEntry g_gtmenu_special_champ_cmd_table[6] = {
    { (char *)k_gtmenu_cmd_champ_sn, 1 },
    { (char *)k_gtmenu_cmd_champ_st, 1 },
    { (char *)k_gtmenu_cmd_champ_sl, 0 },
    { (char *)k_gtmenu_cmd_champ_sff, 0 },
    { (char *)k_gtmenu_cmd_champ_sfr, 0 },
    { (char *)k_gtmenu_cmd_champ_s4, 0 },
};
EventEntry g_gtmenu_special_event_cmd_table[12] = {
    { (char *)k_gtmenu_cmd_special_400, 3 },
    { (char *)k_gtmenu_cmd_special_1000, 3 },
    { (char *)k_gtmenu_cmd_special_max, 3 },
    { (char *)k_gtmenu_cmd_special_mega, 1 },
    { (char *)k_gtmenu_cmd_special_ja, 0 },
    { (char *)k_gtmenu_cmd_special_jb, 0 },
    { (char *)k_gtmenu_cmd_special_ba, 0 },
    { (char *)k_gtmenu_cmd_special_300k, 1 },
    { (char *)k_gtmenu_cmd_special_11, 1 },
    { (char *)k_gtmenu_cmd_special_112, 1 },
    { (char *)k_gtmenu_cmd_special_hifi, 2 },
    { (char *)k_gtmenu_cmd_special_ds, -1 },
};
#else
char *g_gtmenu_special_champ_cmd_table[6] = {
    (void *)&k_gtmenu_cmd_champ_sn, (void *)&k_gtmenu_cmd_champ_st, (void *)&k_gtmenu_cmd_champ_sl, (void *)&k_gtmenu_cmd_champ_sff,
    (void *)&k_gtmenu_cmd_champ_sfr, (void *)&k_gtmenu_cmd_champ_s4,
};

char *g_gtmenu_special_event_cmd_table[12] = {
    (void *)&k_gtmenu_cmd_special_400, (void *)&k_gtmenu_cmd_special_1000, (void *)&k_gtmenu_cmd_special_max, (void *)&k_gtmenu_cmd_special_mega,
    (void *)&k_gtmenu_cmd_special_ja, (void *)&k_gtmenu_cmd_special_jb, (void *)&k_gtmenu_cmd_special_ba, (void *)&k_gtmenu_cmd_special_300k,
    (void *)&k_gtmenu_cmd_special_11, (void *)&k_gtmenu_cmd_special_112, (void *)&k_gtmenu_cmd_special_hifi, (void *)&k_gtmenu_cmd_special_ds,
};
#endif

extern const char k_gtmenu_cmd_spot_deep[];
extern const char k_gtmenu_cmd_spot_trial[];
extern const char k_gtmenu_cmd_spot_autum[];
extern const char k_gtmenu_cmd_spot_grand[];
extern const char k_gtmenu_cmd_spot_high[];
static char *g_gtmenu_spot_event_cmd_table[5] = {
    (void *)&k_gtmenu_cmd_spot_high, (void *)&k_gtmenu_cmd_spot_grand, (void *)&k_gtmenu_cmd_spot_autum, (void *)&k_gtmenu_cmd_spot_trial,
    (void *)&k_gtmenu_cmd_spot_deep,
};

extern const char k_gtmenu_cmd_courseh3[];
extern const char k_gtmenu_cmd_courseh2[];
extern const char k_gtmenu_cmd_courseh1[];
static char *g_gtmenu_hifi_course_cmd_table[3] = { (void *)&k_gtmenu_cmd_courseh1, (void *)&k_gtmenu_cmd_courseh2, (void *)&k_gtmenu_cmd_courseh3 };

extern const char g_spec_car_5[];
extern const char g_spec_htm_5[];
extern const char g_spec_car_4[];
extern const char g_spec_htm_4[];
extern const char g_spec_car_3[];
extern const char g_spec_htm_3[];
extern const char g_spec_car_2[];
extern const char g_spec_htm_2[];
extern const char g_spec_car_1[];
extern const char g_spec_htm_1[];
extern const char g_spec_car_0[];
extern const char g_spec_htm_0[];
SpecialCarLink g_gtmenu_special_car_link_table[7] = {
    { (char *)g_spec_htm_0, (char *)g_spec_car_0 },
    { (char *)g_spec_htm_1, (char *)g_spec_car_1 },
    { (char *)g_spec_htm_2, (char *)g_spec_car_2 },
    { (char *)g_spec_htm_3, (char *)g_spec_car_3 },
    { (char *)g_spec_htm_4, (char *)g_spec_car_4 },
    { (char *)g_spec_htm_5, (char *)g_spec_car_5 },
    { 0, 0 },
};
asm("\t.globl\tg_gtmenu_event_badge_blink_timer\ng_gtmenu_event_badge_blink_timer = g_gtmenu_special_car_link_table + 0x30\n"
    "\t.globl\tg_gtmenu_cursor_history_idx\ng_gtmenu_cursor_history_idx = g_gtmenu_special_car_link_table + 0x34\n");

int garage_get_current_car(void);
void menu_play_sfx_gtmenu(int);
int license_all_tests_passed(int);
int license_has_tier(int);
void gtmenu_set_return_mode(int);
void confirm_open(int, int, short, char);
int check_league_entry(int);
int check_special_event_entry(int);
void open_machine_test_notice(void);
int check_nationality_event_entry(int);
int get_pad_state(int);
void set_game_mode(int, int, const void *, const void *, int);
int strcmp(char *, char *);
int gtmenu_strcasecmp(char *, char *);

int dispatch_race_command(char *cmd)
{
    int i;
    int res;
    int car_ok;
    int force;

    get_pad_state(0);
    force = 0;
    car_ok = garage_get_current_car();
    res = 0;

    for (i = 0; res == 0 && i < 8; i++) {
        if (strcmp(cmd, g_gtmenu_license_b_cmd_table[i]) == 0) {
            int err = 0;
            if (i == 7) {
                err = license_all_tests_passed(1) == 0;
            }
            if (err == 0 || force != 0) {
                menu_play_sfx_gtmenu(5);
                set_game_mode(4, 0, 0, 0, i);
                gtmenu_set_return_mode(8);
                g_gtmenu_exit_flags |= 0x80000000;
                g_gtmenu_exit_flags |= 2;
                res = 1;
            } else {
                menu_play_sfx_gtmenu(6);
                confirm_open(8, 0, 9, 2);
                res = -1;
            }
        }
    }

    for (i = 0; res == 0 && i < 8; i++) {
        if (strcmp(cmd, g_gtmenu_license_a_cmd_table[i]) == 0) {
            int err;
            if (i == 7) {
                err = (license_all_tests_passed(2) == 0) ? 2 : 0;
            } else {
                err = (license_has_tier(2) == 0) ? 1 : 0;
            }
            if (err == 0 || force != 0) {
                menu_play_sfx_gtmenu(5);
                set_game_mode(4, 1, 0, 0, i);
                gtmenu_set_return_mode(9);
                g_gtmenu_exit_flags |= 0x80000000;
                g_gtmenu_exit_flags |= 2;
                res = 1;
            } else {
                menu_play_sfx_gtmenu(6);
                {
                    int c = 5;
                    if (err == 2) {
                        c = 8;
                    }
                    confirm_open(c, 0, 10, 2);
                }
                res = -1;
            }
        }
    }

    for (i = 0; res == 0 && i < 8; i++) {
        if (strcmp(cmd, g_gtmenu_license_ia_cmd_table[i]) == 0) {
            int err;
            if (i == 7) {
                err = (license_all_tests_passed(3) == 0) ? 2 : 0;
            } else {
                err = (license_has_tier(3) == 0) ? 1 : 0;
            }
            if (err == 0 || force != 0) {
                menu_play_sfx_gtmenu(5);
                set_game_mode(4, 2, 0, 0, i);
                gtmenu_set_return_mode(10);
                g_gtmenu_exit_flags |= 0x80000000;
                g_gtmenu_exit_flags |= 2;
                res = 1;
            } else {
                menu_play_sfx_gtmenu(6);
                {
                    int c = 6;
                    if (err == 2) {
                        c = 8;
                    }
                    confirm_open(c, 0, 11, 2);
                }
                res = -1;
            }
        }
    }

    for (i = 0; res == 0 && i < 4; i++) {
        if (strcmp(cmd, g_gtmenu_us_eu_exit_flags[i]) == 0) {
            if (car_ok >= 0) {
                if (check_league_entry(i) != 0 || force != 0) {
                    menu_play_sfx_gtmenu(5);
                    set_game_mode(3, i, 0, 0, i);
                    gtmenu_set_return_mode(7);
                    g_gtmenu_exit_flags |= 0x80000000;
                    g_gtmenu_exit_flags |= 2;
                    res = 1;
                } else {
                    res = -1;
                }
            } else {
                open_machine_test_notice();
                res = -1;
            }
        }
    }

    for (i = 0; res == 0 && i < 6; i++) {
#if defined(VERSION_US) || defined(VERSION_EU)
        if (strcmp(cmd, g_gtmenu_special_champ_cmd_table[i].name) == 0)
#else
        if (strcmp(cmd, g_gtmenu_special_champ_cmd_table[i]) == 0)
#endif
        {
            if (car_ok >= 0) {
                if (check_special_event_entry(i) != 0 || force != 0) {
                    menu_play_sfx_gtmenu(5);
                    set_game_mode(3, i + 4, 0, 0, i);
                    gtmenu_set_return_mode(13);
                    g_gtmenu_exit_flags |= 0x80000000;
                    g_gtmenu_exit_flags |= 2;
                    res = 1;
                } else {
                    res = -1;
                }
            } else {
                open_machine_test_notice();
                res = -1;
            }
        }
    }

    for (i = 0; res == 0 && i < 12; i++) {
#if defined(VERSION_US) || defined(VERSION_EU)
        if (strcmp(cmd, g_gtmenu_special_event_cmd_table[i].name) == 0) {
            if (car_ok >= 0) {
                if (check_nationality_event_entry(i) != 0 || force != 0) {
                    menu_play_sfx_gtmenu(5);
                    set_game_mode(5, 0, 0, 0, i);
                    switch (g_gtmenu_special_event_cmd_table[i].id) {
                    case 3:
                        gtmenu_set_return_mode(16);
                        break;
                    case 1:
                        gtmenu_set_return_mode(17);
                        break;
                    case 2:
                        gtmenu_set_return_mode(18);
                        break;
                    default:
                        gtmenu_set_return_mode(13);
                        break;
                    }
                    g_gtmenu_exit_flags |= 0x80000000;
                    g_gtmenu_exit_flags |= 2;
                    res = 1;
                } else {
                    res = -1;
                }
            } else {
                open_machine_test_notice();
                res = -1;
            }
        }
#else
        if (strcmp(cmd, g_gtmenu_special_event_cmd_table[i]) == 0) {
            if (car_ok >= 0) {
                if (check_nationality_event_entry(i) != 0 || force != 0) {
                    menu_play_sfx_gtmenu(5);
                    set_game_mode(5, 0, 0, 0, i);
                    gtmenu_set_return_mode((i < 3) ? 16 : 13);
                    g_gtmenu_exit_flags |= 0x80000000;
                    g_gtmenu_exit_flags |= 2;
                    res = 1;
                } else {
                    res = -1;
                }
            } else {
                open_machine_test_notice();
                res = -1;
            }
        }
#endif
    }

    for (i = 0; res == 0 && i < 21; i++) {
        if (strcmp(cmd, g_gtmenu_course_cmd_table[i]) == 0) {
            if (car_ok >= 0) {
                menu_play_sfx_gtmenu(5);
                set_game_mode(1, 0, 0, 0, i);
                gtmenu_set_return_mode(12);
                g_gtmenu_exit_flags |= 0x80000000;
                g_gtmenu_exit_flags |= 2;
                res = 1;
            } else {
                open_machine_test_notice();
                res = -1;
            }
        }
    }

    for (i = 0; res == 0 && i < 5; i++) {
        if (strcmp(cmd, g_gtmenu_spot_event_cmd_table[i]) == 0) {
            if (car_ok >= 0) {
                menu_play_sfx_gtmenu(5);
                set_game_mode(3, i + 10, 0, 0, 0);
                gtmenu_set_return_mode(14);
                g_gtmenu_exit_flags |= 0x80000000;
                g_gtmenu_exit_flags |= 2;
                res = 1;
            } else {
                open_machine_test_notice();
                res = -1;
            }
        }
    }

    for (i = 0; res == 0 && i < 3; i++) {
        if (gtmenu_strcasecmp(cmd, g_gtmenu_hifi_course_cmd_table[i]) == 0) {
            if (car_ok >= 0) {
                menu_play_sfx_gtmenu(5);
                set_game_mode(6, 0, 0, 0, i);
                gtmenu_set_return_mode(13);
                g_gtmenu_exit_flags |= 0x80000000;
                g_gtmenu_exit_flags |= 2;
                res = 1;
            } else {
                open_machine_test_notice();
                res = -1;
            }
        }
    }

    return res;
}
