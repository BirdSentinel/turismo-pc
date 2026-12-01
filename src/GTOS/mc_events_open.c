struct Evt { int a, b, c; };
extern struct Evt k_gtos_mc_event_specs[];
extern int g_gtos_mc_event_handles[];
int bios_open_event(int, int, int, int);

void mc_events_open(void)
{
    int i;
    for (i = 0; i < 8; i++) {
        g_gtos_mc_event_handles[i] = bios_open_event(k_gtos_mc_event_specs[i].a, k_gtos_mc_event_specs[i].b, 4096, k_gtos_mc_event_specs[i].c);
    }
}
