/* Starts gtmain.exe on the loaded replay. */
#include "start_kind.h"

extern char g_gtos_exec_launch_kind;
int exec_program(int);

void start_replay(void)
{
    g_gtos_exec_launch_kind = START_REPLAY;
    exec_program(2);
}
