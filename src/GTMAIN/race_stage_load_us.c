#ifdef VERSION_US
extern int g_gtmain_us_current_course;
void load_sky_us();
int load_race_car_models();
void build_car_tinted_palettes();
void load_course();
int course_info_by_index();
void cd_set_drive_mode();

void load_race_stage_assets_us(void)
{
    unsigned char v1;
    int v2;

    v1 = *(unsigned char *)&g_gtmain_us_current_course;
    v2 = *(unsigned char *)course_info_by_index(v1) & 0x7f;
    cd_set_drive_mode(0x80);
    load_sky_us(v2);
    load_course(v1);
    load_race_car_models();
    build_car_tinted_palettes(v1);
}
#endif
