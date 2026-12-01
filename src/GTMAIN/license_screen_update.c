extern int g_gtmain_session_exit_code;
extern short g_gtmain_finish_phase;
extern int g_gtmain_pause_active;
extern char g_gtmain_p1_camera_state[];
extern int g_gtmain_p1_pad_pressed;
void camera_update();
int license_screen_input();
void license_screen_confirm();
void license_screen_exit(void);

void update_license_screen(void)
{
    int v1;
    int v2;

    *(char *)&g_gtmain_pause_active = 1;
    camera_update((int)g_gtmain_p1_camera_state);
    v1 = *(short *)&g_gtmain_finish_phase;
    if (v1 == 4) {
        if ((*(unsigned short *)&g_gtmain_p1_pad_pressed & 0xff0f) != 0) {
            *(char *)&g_gtmain_session_exit_code = 3;
        }
    } else {
        v2 = license_screen_input();
        switch (v2) {
        case 1:
            license_screen_confirm();
            break;
        case 2:
            license_screen_exit();
            break;
        }
    }
}
