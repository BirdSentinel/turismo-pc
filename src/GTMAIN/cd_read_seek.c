extern int g_gtmain_cd_status_code;
extern int g_gtmain_cd_active_cmd_state;
extern int g_gtmain_cd_read_lba;
int CdControlF();
int CdIntToPos();

int cd_read_seek_gtmain(void)
{
    int v1;
    int v2;
    int cd_loc;

    v1 = g_gtmain_cd_read_lba;
    *(char *)&g_gtmain_cd_status_code = 0;
    v2 = CdIntToPos(v1, (int)&cd_loc);
    CdControlF(2, v2);
    *(char *)&g_gtmain_cd_active_cmd_state = 3;
    return 3;
}
