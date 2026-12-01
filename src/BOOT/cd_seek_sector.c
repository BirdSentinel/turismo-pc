extern int g_boot_cd_err_code;
extern int g_boot_cd_io_state;
extern int g_boot_cd_lba;
int CdControlF();
int CdIntToPos();

int cd_seek_sector_boot(void)
{
    int v1;
    int v2;
    int cd_loc;

    v1 = g_boot_cd_lba;
    *(char *)&g_boot_cd_err_code = 0;
    v2 = CdIntToPos(v1, (int)&cd_loc);
    CdControlF(2, v2);
    *(char *)&g_boot_cd_io_state = 3;
    return 3;
}
