#if defined(VERSION_US) || defined(VERSION_EU)
#ifdef VERSION_US
const char k_gtos_lang_screen_empty_title_us[8] = "";
#else
const char k_gtos_lang_screen_empty_title_eu[8] = "";
#endif
extern unsigned short g_gtos_mc_async_status_west;
extern int g_gtos_us_mc_op_state;
int mc_io_poll(void);

void auto_load_poll_card(void)
{
    int status;
    char *state = (char *)&g_gtos_us_mc_op_state;

    mc_io_poll();
    status = g_gtos_mc_async_status_west;
    switch (status) {
    case 0: break;
    case 1: state[1191] = status; break;
    case 2: state[1191] = status; break;
    case 3: state[1191] = status; break;
    case 4: state[1191] = status; break;
    case 5: state[1191] = status; break;
    }
}
#endif

#if defined(VERSION_US) || defined(VERSION_EU)
#include <stdio.h>
#include <string.h>

struct McEntry {
    char name[24];
    int size;
    char pad[12];
};

struct McWork {
    char *buffer;
    int blocks;
    char before_serial_padding[4];
    const char *serial;
    char before_entries_padding[88];
    struct McEntry entries[15];
    short count;
    char before_slot_padding[484];
    signed char slot;
    signed char status;
};

#ifdef VERSION_US
extern int g_gtos_autoload_timer_us, g_gtos_autoload_step_us;
extern unsigned char g_gtos_autoload_result_us;
#define AL_TIMER (*(unsigned char *)&g_gtos_autoload_timer_us)
#define AL_RESULT g_gtos_autoload_result_us
#define AL_STEP (*(unsigned char *)&g_gtos_autoload_step_us)
#else
extern int g_gtos_autoload_timer_eu, g_gtos_autoload_step_eu;
extern unsigned char g_gtos_autoload_result_eu;
#define AL_TIMER (*(unsigned char *)&g_gtos_autoload_timer_eu)
#define AL_RESULT g_gtos_autoload_result_eu
#define AL_STEP (*(unsigned char *)&g_gtos_autoload_step_eu)
#endif

extern char g_gtos_mc_op_ctx[0x4b0] __attribute__((aligned(4)));
asm("\t.extern\tg_gtos_mc_op_ctx, 1200\n");
#define MC (*(struct McWork *)g_gtos_mc_op_ctx)

void auto_load_poll_card(void);
void mc_select_slot(int);
int mc_list_files(char *);
void mc_clear_save_buffer(void);
int mc_read_blocks(int, int, int, int);
int game_data_unpack(int);
void apply_volume(void);

int auto_load_step(void)
{
    int ret = 1;
    struct McWork *mc = &MC;
    const char *error;
    int i;

    if (AL_TIMER) {
        AL_TIMER--;
        return AL_RESULT;
    }

    switch (AL_STEP) {
    case 0:
        MC.slot = 0;
        mc_select_slot(0);
        mc_io_poll();
        AL_STEP = 1;
        MC.status = 0;
        printf("AUTO LOAD : set slot 1\n");
        break;
    case 1:
        auto_load_poll_card();
        switch (MC.status) {
        case 2:
        case 3:
        case 5:
            printf("AUTO LOAD : not OK slot 1(check).\n");
            error = "AUTO LOAD : not OK slot 1.\n";
            ret = 1;
            AL_STEP = 3;
            AL_RESULT = ret;
            AL_TIMER = 60;
            break;
        case 1:
            MC.count = mc_list_files((char *)mc->entries);
            for (i = 0; i < mc->count; i++) {
                printf("     %d : %-21.21s <%d>\n", i, mc->entries[i].name, mc->entries[i].size);
                if (strcmp(mc->serial, mc->entries[i].name) == 0) {
                    printf("  file found.\n");
                    mc->blocks = (mc->entries[i].size + 8191) / 8192;
                    AL_STEP = 2;
                    AL_RESULT = 2;
                    AL_TIMER = 2;
                    ret = 2;
                    goto done;
                }
            }
            printf("AUTO LOAD : file not found.\n");
            return 4;
        default:
            return ret;
        }
        break;
    case 2:
        auto_load_poll_card();
        if (MC.status != 1) {
            error = "AUTO LOAD : not OK slot 1(after ok).\n";
        } else {
            mc_clear_save_buffer();
            printf("AUTO LOAD : loading game.\n");
            if (mc_read_blocks(MC.slot, (int)MC.serial, (int)mc->buffer, MC.blocks) == 0) {
                error = "AUTO LOAD : game load error.\n";
            } else {
                printf("AUTO LOAD : checking data.\n");
                if (game_data_unpack((int)(mc->buffer + 512)) == 0) {
                    error = "AUTO LOAD : game data error.\n";
                } else {
                    printf("AUTO LOAD : ok.\n");
                    ret = 3;
                    apply_volume();
                    AL_STEP = 3;
                    AL_RESULT = 3;
                    AL_TIMER = 60;
                    break;
                }
            }
        }
        printf(error);
        ret = 5;
    AL_STEP = 3;
        AL_RESULT = ret;
        AL_TIMER = 60;
        break;
    default:
        ret = 4;
        break;
    }
done:
    return ret;
}
#endif
