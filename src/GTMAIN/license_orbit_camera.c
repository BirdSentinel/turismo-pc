extern int replay_mode;
extern char g_gtmain_p1_camera_state[];
extern char g_gtmain_car_slots[];
extern int g_gtmain_active_event_kind;
int camera_set_mode();

void set_license_orbit_camera(void)
{
    if (*(unsigned char *)&g_gtmain_active_event_kind == 4 && replay_mode != 1) {
        camera_set_mode((int)g_gtmain_car_slots, (int)g_gtmain_p1_camera_state, 3);
    }
}
