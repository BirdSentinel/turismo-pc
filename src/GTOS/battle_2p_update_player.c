extern signed char g_gtos_menu_cmd_maker_p1[];
extern signed char g_gtos_menu_cmd_model_p1[];
extern signed char g_gtos_menu_cmd_color_p1[];
extern signed char g_gtos_menu_cmd_setting_p1[];
extern signed char g_gtos_menu_cmd_gear_p1[];
extern signed char g_gtos_car_sel_color_idx[];
extern short g_gtos_car_sel_rot_angle[];
extern signed char g_gtos_car_sel_color_count[];
extern signed char g_gtos_car_sel_img_slot[];
extern signed char g_gtos_car_sel_step_p1[];
extern unsigned char k_gtos_arcade_maker_car_counts[];
void carcade_poll_player_load(int);
void carcade_upload_car_step(int, int, int);
int scroll_menu_poll(char *, char *);
void menu_play_sfx(int);
void battle_2p_init_player_cars(int);
int menu_list_update(signed char *, char *);
void carcade_cancel_player_load(int);
void machine_load_image(int, int, int);
void machine_bind_banner_slot(char *, char *, int, int);
void carcade_select_car_slot(int, int);
int arcade_car_color_count(int, int);
int machine_default_color(int, int, int);
void choice_open_first_gtos(char *);
int choice_input_gtos(char *, char *);
void choice_restart_slide(char *);

int battle_2p_update_player(int a0, char *a1, char *a2, signed char *a3, char *a4, char *a5, char *a6, char *a7)
{
    int r = 0;
    int pad_sp[2];

    carcade_poll_player_load(a0);
    carcade_upload_car_step(g_gtos_menu_cmd_maker_p1[a0], a3[1], a0);
    switch (g_gtos_car_sel_step_p1[a0]) {
    case 0:
    {
        int v = scroll_menu_poll(a2, a1);
        if (v == -2) {
            r = -1;
        } else if (v != -1) {
            menu_play_sfx(5);
            g_gtos_menu_cmd_maker_p1[a0] = v;
            __asm__("" : : : "memory");
            a3[0] = k_gtos_arcade_maker_car_counts[v];
            g_gtos_car_sel_step_p1[a0] = 1;
            battle_2p_init_player_cars(a0);
        }
        break;
    }
    case 1:
    {
        int v = menu_list_update(a3, a1);
        switch (v) {
        case -2:
            menu_play_sfx(3);
            g_gtos_car_sel_step_p1[a0] = 0;
            carcade_cancel_player_load(a0);
            break;
        case -1:
        {
            unsigned short btn = *(unsigned short *)(a1 + 4);
            int c = g_gtos_car_sel_color_idx[a0];
            signed char *p_c;
            if (btn & 0x10) {
                c--;
                if (c < 0) {
                    c = g_gtos_car_sel_color_count[a0] - 1;
                }
            }
            if (btn & 0x40) {
                c++;
                if (c >= g_gtos_car_sel_color_count[a0]) {
                    c = 0;
                }
            }
            p_c = &g_gtos_car_sel_color_idx[a0];
            if (c != *p_c) {
                menu_play_sfx(0);
            }
            *p_c = c;
            break;
        }
        case -3:
        {
            signed char *p_tr = &g_gtos_car_sel_img_slot[a0];
            signed char *p_car = &g_gtos_menu_cmd_maker_p1[a0];
            *p_tr ^= 1;
            machine_load_image(*p_car, a3[1], *p_tr);
            machine_bind_banner_slot(a4, a5, a3[1], *p_tr);
            carcade_select_car_slot(a3[1], a0);
            g_gtos_car_sel_color_count[a0] = arcade_car_color_count(*p_car, a3[1]);
            g_gtos_car_sel_color_idx[a0] = machine_default_color(g_gtos_car_sel_color_count[a0], a3[1], a0);
            g_gtos_car_sel_rot_angle[a0] = 3584;
            break;
        }
        default:
            menu_play_sfx(5);
            g_gtos_menu_cmd_model_p1[a0] = v;
            g_gtos_car_sel_step_p1[a0] = 2;
            g_gtos_menu_cmd_color_p1[a0] = g_gtos_car_sel_color_idx[a0];
            choice_open_first_gtos(a6);
            break;
        }
        break;
    }
    case 2:
    {
        int v = choice_input_gtos(a6, a1);
        if (v == -2) {
            menu_play_sfx(3);
            g_gtos_car_sel_step_p1[a0] = 1;
        } else if (v != -1) {
            menu_play_sfx(5);
            g_gtos_menu_cmd_setting_p1[a0] = v;
            g_gtos_car_sel_step_p1[a0] = 24;
            choice_open_first_gtos(a7);
        }
        break;
    }
    case 24:
    {
        int v = choice_input_gtos(a7, a1);
        if (v == -2) {
            menu_play_sfx(3);
            g_gtos_car_sel_step_p1[a0] = 2;
            choice_restart_slide(a6);
        } else if (v != -1) {
            menu_play_sfx(5);
            g_gtos_car_sel_step_p1[a0] = 25;
            g_gtos_menu_cmd_gear_p1[a0] = v;
            r = 1;
        }
        break;
    }
    case 25:
        if (*(unsigned short *)(a1 + 4) & 0x9000) {
            menu_play_sfx(3);
            g_gtos_car_sel_step_p1[a0] = 24;
            choice_restart_slide(a7);
            r = 0;
        } else {
            r = 1;
        }
        break;
    case 4:
        g_gtos_car_sel_step_p1[a0] = 24;
        choice_open_first_gtos(a7);
        break;
    default:
    {
        signed char *p = &g_gtos_car_sel_step_p1[a0];
        (*p)++;
        break;
    }
    }
    return r;
}
