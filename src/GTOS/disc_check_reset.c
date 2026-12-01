extern int g_gtos_cd_drive_ready_state;
extern int disc_check_state;
extern int disc_check_result;
extern char cd_mode[];
void iso_dir_reset_gtos();

void disc_check_reset(void)
{
    *(char *)&g_gtos_cd_drive_ready_state = 4;
    *(char *)&cd_mode = 0;
    *(char *)&disc_check_state = 1;
    *(char *)&disc_check_result = 0;
    iso_dir_reset_gtos();
}
