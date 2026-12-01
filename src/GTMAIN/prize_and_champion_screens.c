#include "machine_get.h"
#include "race_menu_root.h"
#if defined(VERSION_US) || defined(VERSION_EU)
extern struct GTScreenDescriptor g_gtmain_prize_credit_screen;
#else
extern char g_gtmain_prize_credit_screen[];
#endif
#if defined(VERSION_US) || defined(VERSION_EU)
extern char g_gtmain_loc_string_block[];
#else
extern char k_gtmain_str_bonus_credit[];
extern char g_gtmain_championship_bonus_str[];
#endif
extern char g_gtmain_menu_work_area[];
void format_credit_amount();
int fixed_number_text_width();
void menu_bgm_play();

struct ResultState {
    unsigned char flags;
    char after_flags_padding;
    signed char mode;
    char after_mode_padding;
    int before;
    int after;
    int gain;
    short before_width;
    short width;
    int rate;
    short frames;
    char before_phase_padding[44];
    short phase;
};
#define RESULT (*(struct ResultState *)g_gtmain_menu_work_area)

int prize_result_init(void)
{
    int local[8];
    int sound;
    int w;
    char *menu;
    char *title;

    menu = (char *)&g_gtmain_prize_credit_screen;
    __asm__("" : "=r"(menu) : "0"(menu));

    RESULT.phase = 0;
#if defined(VERSION_US) || defined(VERSION_EU)
    title = g_gtmain_loc_string_block + 0x9e9;
    __asm__("" : "=r"(title) : "0"(title));
    *(char **)(menu + 4) = title;
#else
    *(char **)(menu + 4) = k_gtmain_str_bonus_credit;
#endif
    if (RESULT.mode == 0) {
        sound = 20;
    } else {
        sound = 21;
    }
    if (RESULT.flags & 1) {
#if defined(VERSION_US) || defined(VERSION_EU)
        *(char **)(menu + 4) = title + 80;
#else
        *(char **)(menu + 4) = g_gtmain_championship_bonus_str;
#endif
        sound = 19;
    }
    menu_bgm_play(sound);
    format_credit_amount(RESULT.before, local);
    RESULT.before_width = fixed_number_text_width(3, local);
    format_credit_amount(RESULT.after, local);
    RESULT.width = fixed_number_text_width(3, local);
    RESULT.gain = RESULT.after - RESULT.before;
    format_credit_amount(RESULT.gain, local);
    w = fixed_number_text_width(3, local);
    if (RESULT.width < w) {
        RESULT.width = w;
    }
    RESULT.rate = 1;
    RESULT.frames = 0;
    return 0;
}

extern char g_gtmain_menu_exit_screen_desc[];
extern int g_gtmain_menu_runner_ptr;
int menu_stack_push();
void menu_play_sfx_gtmain();
void menu_bgm_poll();
void spin_object_update();

struct PadInput {
    char valid;
    char pad[3];
    unsigned short held;
    unsigned short pressed;
};

struct RecordState {
    unsigned char flags;
    char after_flags_padding[27];
    char name[12];
    short phase;
    short after_phase_padding;
    char text[24];
    unsigned short tick;
};
#define RECORD (*(struct RecordState *)g_gtmain_menu_work_area)

int series_champion_update(void)
{
    struct PadInput *pad = (struct PadInput *)g_gtmain_menu_runner_ptr;
    struct RecordState *record;
    int result = 0;
    char *text;

    menu_bgm_poll();
    record = &RECORD;
    spin_object_update(record->text, 1);
    if (pad->valid) {
        switch (RECORD.phase) {
        case 90:
            if (pad->pressed & 0xff0f) {
                if (record->flags & 2) {
                    machine_get_setup((MachineGetState *)record->name, 0, (struct GTScreenDescriptor *)g_gtmain_menu_exit_screen_desc, 17, 0);
                    text = (char *)&machine_get_screen;
                } else {
                    text = g_gtmain_menu_exit_screen_desc;
                }
                result = 3;
                menu_stack_push(text);
                menu_play_sfx_gtmain(4);
            }
            break;
        case 30:
        case 42:
            menu_play_sfx_gtmain(1);
        case 60:
        default:
            record->phase++;
            break;
        }
    }
    record->tick = (record->tick + 1) & 3;
    return result;
}

#if !defined(VERSION_US) && !defined(VERSION_EU)
extern char g_jp_str_80092A40[];
#endif
extern char k_gtmain_podium_rank_color_table[][4];
extern char g_gtmain_car_staging_buf_0[];
#if defined(VERSION_US) || defined(VERSION_EU)
#endif
void draw_text_slide_in();
int menu_pulse_color();
void draw_vertical_gradient();
void spin_object_draw();
void font_set_face();
void font_set_mode();
void font_set_tint();
int font_string_width();
int font_print_string();

struct ChampState {
    unsigned char flags;
    char after_flags_padding[39];
    short phase;
    short after_phase_padding;
    char text[24];
    short lang;
};
#define CHAMP (*(struct ChampState *)g_gtmain_menu_work_area)
#if defined(VERSION_US) || defined(VERSION_EU)
#define LINE1 (g_gtmain_loc_string_block + 0x88c)
#define LINE2 (g_gtmain_loc_string_block + 0x89a)
#define PRESS (g_gtmain_loc_string_block + 0x90c)
#else
#define LINE1 line1
#define LINE2 line2
#define PRESS g_jp_str_80092A40
#endif

int series_champion_draw(int ot, int x, int y, int fb_y, int brightness)
{
    struct ChampState *champ = &CHAMP;
    int color;
#if !defined(VERSION_US) && !defined(VERSION_EU)
    char line1[] = "You Are The";
    char line2[] = "Series Champion!";
#endif
    int t;
    int cx;
    int w;

    font_set_face(3);
    font_set_mode(2);
    t = champ->phase - 30;
    color = k_gtmain_podium_rank_color_table[0][champ->lang];
    if (t >= 0) {
        cx = 160;
        w = font_string_width(3, LINE1);
        draw_text_slide_in(ot, x - ((w >> 1) - cx), y + 112, LINE1, color, brightness, t);
    }
    t = champ->phase - 42;
    if (t >= 0) {
        cx = 160;
        w = font_string_width(3, LINE2);
        draw_text_slide_in(ot, x - ((w >> 1) - cx), y + 136, LINE2, color, brightness, t);
    }
    if (champ->phase >= 90) {
        font_set_face(2);
        font_set_tint(menu_pulse_color(brightness >> 1));
        cx = 160;
        w = font_string_width(2, PRESS);
        font_print_string(ot, x - ((w >> 1) - cx), y + 204, PRESS);
    }
    spin_object_draw(champ->text, ot, x + 160, y + 106, 90000, g_gtmain_car_staging_buf_0, 8, 36, 8, 101, 540, 192, 96);
    draw_vertical_gradient(ot + 16000, x, y, 320, 240, brightness, 0, 64, 128, 64, 32, 32);
    return 0;
}

typedef struct {
    short vx;
    short vy;
    short vz;
    short pad;
} SVECTOR;

typedef struct {
    long vx;
    long vy;
    long vz;
    long pad;
} VECTOR;

typedef struct {
    SVECTOR rot;
    VECTOR trans;
    short timer;
    short pad;
} AnimState;

typedef struct {
    char lead_padding[0x28];
    short phase;
    short pad2a;
    AnimState anim;
} ChampionScreenWork;

void pad_info_act_gtos_alias();

int series_champion_init(void)
{
    ChampionScreenWork *w = (ChampionScreenWork *)g_gtmain_menu_work_area;

    w->phase = 0;
    pad_info_act_gtos_alias(&w->anim);
    w->anim.rot.vx += 0;
    w->anim.rot.vz += 0x80;
    return 0;
}

#include <sys/types.h>
#include <stdio.h>
#if defined(VERSION_US) || defined(VERSION_EU)
extern char g_gtmain_str_total_credits[], g_gtmain_str_congratulations[];
int prize_result_update();
int prize_result_draw_west();
int prize_result_init();
int series_champion_update(void);
int series_champion_draw(int, int, int, int, int);
int series_champion_init(void);
int menu_screen_noop(void);

struct GTScreenDescriptor g_gtmain_prize_credit_screen = {
    0x200, g_gtmain_str_total_credits - 0x18, prize_result_update, prize_result_draw_west, prize_result_init, menu_screen_noop, 18,
};
struct GTScreenDescriptor g_gtmain_championship_congrats_screen = {
    0x200, g_gtmain_str_congratulations, series_champion_update, series_champion_draw, series_champion_init, menu_screen_noop, 23,
};
#else
char g_gtmain_prize_credit_screen[28] = {
    0x00, 0x02, 0x00, 0x00, 0xec, 0x2a, 0x09, 0x80, 0xe4, 0x3b, 0x03, 0x80, 0x80, 0x3f, 0x03, 0x80,
    0xf0, 0x41, 0x03, 0x80, 0x8c, 0x55, 0x03, 0x80, 0x12, 0x00, 0x00, 0x00,
};
#endif
extern char g_gtmain_menu_root_screen_desc[];
extern char g_gtmain_menu_root_ctx[];
extern int g_gtmain_prize_tim_frame_count;
void race_menu_set_initial_screen();
int race_menu_run_loop();
void relocate_prize_model_set();
int archive_read_header();
int archive_load_entry();
void xa_init_stream_sector();
void cd_set_drive_mode();
int xa_stop();
void car_upload_texture();
void car_upload_clut();
int crt_getenv();

typedef struct {
    unsigned char flags;
    char kind;
    char index;
    int amount;
    int total;
} PrizeResult;

#ifdef VERSION_EU
int race_menu_run_loop_eu();
#else
#endif
#if defined(VERSION_US) || defined(VERSION_EU)
void xa_init_stream_sector_west();
#else
#endif

void prize_result_menu(int prize_kind, int finish_place, int credit_amount, int total_credits, int prize_flags)
{
    PrizeResult *state;
    char *buffer;
    int v3;
    int v4;
    int v5;
    int v6;
    int archive_lba[4];
    int v8;
    int v9;
    int v10;
    int v11;

    printf("prize result menu\n");
    state = (PrizeResult *)g_gtmain_menu_work_area;
    buffer = g_gtmain_menu_work_area + 0x4000;
    if ((prize_kind == 0) & (credit_amount == 0))
        return;
    if ((prize_flags & 1) != 0) {
        cd_set_drive_mode(0x80);
        v3 = (int)"arcade2.file";
        v4 = crt_getenv(v3);
        v5 = archive_read_header(v4, (int)&archive_lba, (int)state, 0x1000);
        v6 = crt_getenv(v3);
        archive_load_entry(v6, v5, archive_lba[0], 6, (int)g_gtmain_car_staging_buf_0, 0);
        v8 = 0;
        v9 = crt_getenv(v3);
        archive_load_entry(v9, v5, archive_lba[0], 7, (int)buffer, 0);
        car_upload_texture(buffer, 8);
        v10 = *(short *)&g_gtmain_prize_tim_frame_count;
        v11 = 0;
        if (v10 > 0) {
            do {
                car_upload_clut(buffer, v8 << 6 | 0x24, v11);
                ++v11;
                v8 += 4;
            } while (v11 < v10);
        }
        relocate_prize_model_set(g_gtmain_car_staging_buf_0, 8);
    }
    state->flags = prize_flags;
    state->kind = prize_kind;
    state->index = finish_place;
    state->amount = credit_amount;
    state->total = total_credits;
    race_menu_set_initial_screen((int)&g_gtmain_prize_credit_screen);
    race_menu_set_root(g_gtmain_menu_root_ctx, (struct GTScreenDescriptor *)g_gtmain_menu_root_screen_desc);
#if defined(VERSION_US) || defined(VERSION_EU)
    xa_init_stream_sector_west();
#else
    xa_init_stream_sector();
#endif
    xa_stop(1);
#ifdef VERSION_EU
    race_menu_run_loop_eu();
#else
    race_menu_run_loop();
#endif
    xa_stop(1);
}

#if !defined(VERSION_US) && !defined(VERSION_EU)
#include "gt_screen_descriptor.h"
extern char k_gtmain_str_congratulation[];
int series_champion_update(void);
int series_champion_draw(int, int, int, int, int);
int series_champion_init(void);
int menu_screen_noop(void);
struct GTScreenDescriptor g_gtmain_championship_congrats_screen = {
    0x200, k_gtmain_str_congratulation, series_champion_update, series_champion_draw, series_champion_init, menu_screen_noop, 23,
};
#endif
