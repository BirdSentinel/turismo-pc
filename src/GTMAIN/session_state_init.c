/* Sets the race session's globals to their starting values. */
extern char k_gtmain_view_identity_matrix[];
extern signed char g_gtmain_pit_menu_stage_flag;
extern int frame_rate_mode;
extern int g_gtmain_default_grid_size;
extern char g_gtmain_race_bgm_track_id;
extern char g_gtmain_camera_view_basis[];
extern int g_gtmain_session_camera_setting;

void init_session_state(void)
{
    struct ViewBasis { int word[5]; };
    int setting;

    setting = *(short *)&g_gtmain_session_camera_setting;
    *(struct ViewBasis *)g_gtmain_camera_view_basis = *(struct ViewBasis *)k_gtmain_view_identity_matrix;
    if (setting == 0) {
        *(short *)&g_gtmain_session_camera_setting = 0xd6;
    }
    frame_rate_mode = 2;
    g_gtmain_pit_menu_stage_flag = 0;
    *(char *)&g_gtmain_race_bgm_track_id = 0;
    *(char *)&g_gtmain_default_grid_size = 6;
}
