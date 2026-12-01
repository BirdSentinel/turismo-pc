#ifdef VERSION_EU
extern int g_gtmain_xa_track_start_lba_eu;
int xa_resume();
int xa_resume_if_active_eu(void)
{
    int v1;

    v1 = g_gtmain_xa_track_start_lba_eu;
    if (v1 != 0) {
        v1 = xa_resume();
    }
    return v1;
}
#endif
