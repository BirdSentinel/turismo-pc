typedef struct {
    int type;
    int reserved_after_type;
    int before_btn_padding;
    unsigned int btn;
} VsPlayerInputEvent;

typedef struct {
    unsigned char before_count_padding[10];
    short count;
    unsigned char padC[11068];
} VsPlayerGarageSlot;

typedef struct {
    short header_padding;
    short confirm_choice[2];
    short scroll[2];
    short before_option_choice_padding;
    short option_choice[2];
    short sel[2];
    unsigned char before_state_padding[8];
    short state[2];
    unsigned char before_slots_padding[8];
    VsPlayerGarageSlot slots[2];
} VsPlayerSelectMenu;

void menu_play_sfx_gtmenu(int);
void vs_course_open(void);

void vs_player_input(VsPlayerSelectMenu *m, VsPlayerInputEvent *evt, int player)
{
    int type = evt->type;
    int cur = m->confirm_choice[player];
    int dir;

    switch (m->state[player]) {
    case 0: {
        dir = 0;
        cur = m->sel[player];
        if (evt->btn & 0x0010) {
            dir = -1;
        } else if (evt->btn & 0x0040) {
            dir = 1;
        }
        if (dir != 0) {
            int max = m->slots[player].count;
            int sc = m->scroll[player];
            cur += dir;
            if (cur < 0 || cur >= max) {
                menu_play_sfx_gtmenu(6);
            } else {
                menu_play_sfx_gtmenu(0);
                m->sel[player] = cur;
                if (cur < sc) {
                    sc = cur;
                } else if (cur >= sc + 8) {
                    sc = cur - 8;
                }
                m->scroll[player] = sc;
            }
        } else {
            unsigned int btn = evt->btn;
            if (btn & 0x9000) {
                goto cancel;
            } else if (btn & 0x6000) {
                menu_play_sfx_gtmenu(5);
                m->state[player] = 2;
            }
        }
        break;
    }
    case 1: {
        dir = 0;
        if (evt->btn & 0x0080) {
            dir = -1;
        }
        if (evt->btn & 0x0020) {
            dir = 1;
        }
        if (dir != 0) {
            cur += dir;
            if (cur >= 0 && cur < 2) {
                menu_play_sfx_gtmenu(0);
                m->confirm_choice[player] = cur;
            } else {
                menu_play_sfx_gtmenu(6);
            }
        } else if (type == 24) {
            if (evt->btn & 0x9000) {
            cancel:
                menu_play_sfx_gtmenu(3);
                m->state[player] = 4;
            } else if (evt->btn & 0x6000) {
                menu_play_sfx_gtmenu(5);
                m->state[player] = (cur == 0) ? 6 : 4;
            }
        }
        break;
    }
    case 2: {
        dir = 0;
        cur = m->option_choice[player];
        if (evt->btn & 0x0080) {
            dir = -1;
        }
        if (evt->btn & 0x0020) {
            dir = 1;
        }
        if (dir != 0) {
            cur += dir;
            if (cur >= 0 && cur < 2) {
                menu_play_sfx_gtmenu(0);
                m->option_choice[player] = cur;
            } else {
                menu_play_sfx_gtmenu(6);
            }
        } else if (type == 24) {
            if (evt->btn & 0x9000) {
                m->state[player] = 0;
            } else if (evt->btn & 0x6000) {
                menu_play_sfx_gtmenu(5);
                m->state[player] = 3;
                m->confirm_choice[player] = 0;
            }
        }
        break;
    }
    case 3:
    case 4:
        break;
    case 5: {
        dir = 0;
        if (player != 0) {
            break;
        }
        if (evt->btn & 0x0080) {
            dir = -1;
        }
        if (evt->btn & 0x0020) {
            dir = 1;
        }
        if (dir != 0) {
            cur += dir;
            if (cur < 0 || cur >= 2) {
                menu_play_sfx_gtmenu(6);
            } else {
                menu_play_sfx_gtmenu(0);
                m->confirm_choice[player] = cur;
            }
        } else if (type == 24) {
            unsigned int btn = evt->btn;
            if (btn & 0x9000) {
                goto cancel;
            } else if (btn & 0x6000) {
                menu_play_sfx_gtmenu(5);
                if (m->confirm_choice[player] != 0) {
                    goto cancel;
                }
                vs_course_open();
            }
        }
        break;
    }
    }
}
