extern int current_course;
void load_sky();
int load_race_car_models();
void build_car_tinted_palettes();
void load_course();
int course_info_by_index();
void cd_set_drive_mode();

void load_race_stage_assets(void)
{
    unsigned char v1;
    int v2;

    v1 = *(unsigned char *)&current_course;
    v2 = *(unsigned char *)course_info_by_index(v1) & 0x7f;
    cd_set_drive_mode(0x80);
    load_sky(v2);
    load_course(v1);
    load_race_car_models();
    build_car_tinted_palettes(v1);
}
