extern char g_gtmain_menu_xa_bgm_active[];
void xa_start_track(void);
int xa_poll();

#ifdef VERSION_US
extern int g_gtmain_us_xa_poll_state;
int xa_resume_if_active_us();

void menu_bgm_poll(void)
{
    int v1;

    v1 = *(char *)&g_gtmain_us_xa_poll_state;
    if (v1 == 1) {
        if (xa_poll() == 0) {
            xa_resume_if_active_us();
        }
    }
}
#endif
#ifdef VERSION_EU
extern int g_gtmain_eu_xa_poll_state;
int xa_resume_if_active_eu();

void menu_bgm_poll(void)
{
    int v1;

    v1 = *(char *)&g_gtmain_eu_xa_poll_state;
    if (v1 == 1) {
        if (xa_poll() == 0) {
            xa_resume_if_active_eu();
        }
    }
}
#endif
#if !defined(VERSION_US) && !defined(VERSION_EU)
void menu_bgm_poll(void)
{
    int v1;

    v1 = *(char *)&g_gtmain_menu_xa_bgm_active;
    if (v1 == 1) {
        if (xa_poll() == 0) {
            xa_start_track();
        }
    }
}
#endif
