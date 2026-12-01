/* Japan's attract demo: plays the next "Demo %d" replay from replay.dat in gtmain.exe. */
#if !defined(VERSION_US) && !defined(VERSION_EU)
#include "start_kind.h"

extern char g_gtos_jp_shared_scratch_buf[];
extern unsigned char g_gtos_demo_replay_idx;
extern char g_gtos_exec_launch_kind;

int cd_load_file_retry(int, int, int, int);
int replay_archive_load_by_name(int, char *, int);
int crt_sprintf_gtos_alias(char *, const char *, ...);
int exec_program(int);

void start_demo(void)
{
    char name[32];
    int replay = cd_load_file_retry((int)"replay.dat", (int)g_gtos_jp_shared_scratch_buf, 0, 0);

    for (;;) {
        crt_sprintf_gtos_alias(name, "Demo %d", ++g_gtos_demo_replay_idx);
        if (replay_archive_load_by_name(replay, name, replay + 0x20000))
            break;
        g_gtos_demo_replay_idx = 0;
    }
    g_gtos_exec_launch_kind = START_REPLAY;
    exec_program(2);
}

#endif
