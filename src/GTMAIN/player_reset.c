extern short gt_sin_tbl[];
extern char g_gtmain_player_car_records[];
extern char g_gtmain_car_specs[];
extern unsigned char g_gtmain_p1_entry_grid_slot;
void car_model_half_extents(char *, char *);
void place_car_on_grid();
int grid_course_sector(void);
void car_init();
void init_race_cars(void);
int crt_memset();
extern char g_gtmain_car_slots[];
struct CarPose { int f0; int f4; int f8; short fC; unsigned short yaw; };
extern struct CarPose g_gtmain_car0_pose;
extern char *g_gtmain_car0_model_ptr;
void reset_player_car(void)
{
    unsigned char a, b, c;

    /* kept: g_gtmain_car_specs spelled as g_gtmain_player_car_records + 0xC0; the plain form compiles differently; cause not established */
    car_model_half_extents(g_gtmain_car0_model_ptr, g_gtmain_player_car_records + 0xC0);
    place_car_on_grid(g_gtmain_car_slots, g_gtmain_p1_entry_grid_slot, grid_course_sector());
    a = g_gtmain_player_car_records[0x5C];
    b = g_gtmain_player_car_records[0x5D];
    c = g_gtmain_player_car_records[0x5E];
    crt_memset(g_gtmain_car_slots + 40, 0, 1984);
    car_init(g_gtmain_car_slots + 40, g_gtmain_car_specs, *(int *)(g_gtmain_car_slots + 0x14),
                  g_gtmain_car0_pose.f0 >> 4, g_gtmain_car0_pose.f8 >> 4,
                  gt_sin_tbl[g_gtmain_car0_pose.yaw & 0xfff], gt_sin_tbl[(g_gtmain_car0_pose.yaw & 0xfff) + 0x400],
                  a, b, 0, c);
    init_race_cars();
}
