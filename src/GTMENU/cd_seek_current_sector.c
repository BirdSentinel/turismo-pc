extern int g_gtmenu_cd_error_state;
extern int g_gtmenu_cd_active_op;
extern int g_gtmenu_cd_cur_sector_lba;
int CdControlF();
int CdIntToPos();

int cd_seek_current_sector(void)
{
    int v1;
    int v2;
    int cd_loc;

    v1 = g_gtmenu_cd_cur_sector_lba;
    *(char *)&g_gtmenu_cd_error_state = 0;
    v2 = CdIntToPos(v1, (int)&cd_loc);
    CdControlF(2, v2);
    *(char *)&g_gtmenu_cd_active_op = 3;
    return 3;
}
