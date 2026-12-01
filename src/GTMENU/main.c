#include "gtos_state.h"

void garage_unpack_car_ids(void);
void garage_pack_car_ids(void);
int game_day_get(void);
void save_state_reset(void);
void gtmenu_run(void);

#ifdef VERSION_US
int get_player_credits_us(void);
void set_player_credits_us(int);
#else
int credits_get(void);
void credits_set(int);
#endif

void gtmenu_hw_init(void);
#if defined(VERSION_US) || defined(VERSION_EU)
int gtmenu_exit_to_exe_west(void);
#else
extern volatile int g_gtmenu_exit_flags;
void gtmenu_hw_shutdown(void);
int cd_load_file_retry(int, int, int, int);
void gtmenu_spu_state_save(GtosSpuState *);
int exec_overlay_image(int);
void heap_init(void);
#endif


extern char g_gtmenu_gtos_player_state[];
extern unsigned int g_gtmenu_unlock_flags;

int main(void)
{
#if !defined(VERSION_US) && !defined(VERSION_EU)
    char *exe;
    int image;

#endif
    gtmenu_hw_init();
    if (game_day_get() == 0) {
        save_state_reset();
    } else {
        garage_unpack_car_ids();
#ifdef VERSION_US
        if (get_player_credits_us() > 2000000000) {
            set_player_credits_us(2000000000);
        }
#else
        if (credits_get() > 2000000000) {
            credits_set(2000000000);
        }
#endif
    }
    gtmenu_run();
    {
        unsigned int *p = &g_gtmenu_unlock_flags;
        *p |= 0x10c40037;
    }
    garage_pack_car_ids();
#if defined(VERSION_US) || defined(VERSION_EU)
    return gtmenu_exit_to_exe_west();
#else
    if (g_gtmenu_exit_flags & 1) {
        exe = "gtos.exe";
    } else {
        exe = "gtos.exe";
        if (g_gtmenu_exit_flags & 2) {
            exe = "gtmain.exe";
        }
    }
    heap_init();
    image = cd_load_file_retry((int)exe, 0, 0, 0);
    gtmenu_spu_state_save((GtosSpuState *)g_gtmenu_gtos_player_state);
    gtmenu_hw_shutdown();
    return exec_overlay_image(image);
#endif
}

