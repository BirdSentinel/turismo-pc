#include "start_kind.h"

extern int next_exe;
#if defined(VERSION_US) || defined(VERSION_EU)
extern char demo_replay;
#endif
extern char g_gtmain_session_settings[];
void init_session_state();
void init_session();
void run_arcade_session();
void run_gt_mode_session();
int run_replay_session();
void load_race_sfx_bank();
void heap_init();

void run_session(void)
{
    int kind;

    heap_init();
    init_session();
    init_session_state();
    load_race_sfx_bank(0);
    kind = *(unsigned char *)&g_gtmain_session_settings;
    next_exe = (int)"gtos.exe";
#if defined(VERSION_US) || defined(VERSION_EU)
    demo_replay = 0;
#endif
    switch (kind) {
    case START_GTOS:
        run_arcade_session();
        break;
    case START_GTMENU:
        next_exe = (int)"gtmenu.exe";
        run_gt_mode_session();
        break;
#if defined(VERSION_US) || defined(VERSION_EU)
    case START_DEMO:
        demo_replay = 1;
#endif
    case START_REPLAY:
        run_replay_session();
        break;
    }
}
