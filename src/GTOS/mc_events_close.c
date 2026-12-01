extern int g_gtos_mc_event_handles[];
void EnterCriticalSection();
long CloseEvent();
void ExitCriticalSection();

void mc_events_close(void)
{
    int i;
    EnterCriticalSection();
    for (i = 0; i < 8; i++) {
        CloseEvent(g_gtos_mc_event_handles[i]);
    }
    ExitCriticalSection();
}
