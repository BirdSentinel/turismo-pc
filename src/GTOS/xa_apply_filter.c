extern int g_gtos_cd_read_error_flag;
extern int cd_pending_cmd;
extern int g_gtos_xa_filter_file;
extern int g_gtos_xa_filter_channel;
void spu_set_cd_volume();
int CdControlF();

int xa_apply_filter(void)
{
    unsigned char v1;
    unsigned char v2;
    char filter[2];

    v1 = *(unsigned char *)&g_gtos_xa_filter_file;
    v2 = *(unsigned char *)&g_gtos_xa_filter_channel;
    filter[0] = v1;
    filter[1] = v2;
    spu_set_cd_volume(0);
    CdControlF(0xd, (int)&filter);
    *(char *)&g_gtos_cd_read_error_flag = 0;
    *(char *)&cd_pending_cmd = 0xb;
    return 0xb;
}
