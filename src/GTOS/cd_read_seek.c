extern int g_gtos_cd_drive_ready_state;
extern int cd_pending_cmd;
extern int g_gtos_cd_read_cur_lba;
int CdControlF();
int CdIntToPos();

int cd_read_seek_gtos(void)
{
    int v1;
    int v2;
    int cd_loc;

    v1 = g_gtos_cd_read_cur_lba;
    *(char *)&g_gtos_cd_drive_ready_state = 0;
    v2 = CdIntToPos(v1, (int)&cd_loc);
    CdControlF(2, v2);
    *(char *)&cd_pending_cmd = 3;
    return 3;
}
