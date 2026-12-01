extern int g_gtmenu_mc_bios_events[];
void EnterCriticalSection(void);
void CloseEvent(int);
void ExitCriticalSection(void);

void mc_events_close(void)
{
    int i;
    EnterCriticalSection();
    for (i = 0; i < 8; i++) {
        CloseEvent(g_gtmenu_mc_bios_events[i]);
    }
    ExitCriticalSection();
}
