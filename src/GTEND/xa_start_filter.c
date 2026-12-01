extern unsigned char g_gtend_cd_transfer_done;
extern int g_gtend_cd_cmd_state;
extern int g_gtend_xa_filter_file;
extern int g_gtend_xa_filter_channel;
void spu_set_cd_vol_shift();
int CdControlF();

int xa_start_filter(void)
{
    unsigned char v1;
    unsigned char v2;
    char xa_filter[2];

    v1 = *(unsigned char *)&g_gtend_xa_filter_file;
    v2 = *(unsigned char *)&g_gtend_xa_filter_channel;
    xa_filter[0] = v1;
    xa_filter[1] = v2;
    spu_set_cd_vol_shift(0);
    CdControlF(0xd, (int)&xa_filter);
    g_gtend_cd_transfer_done = 0;
    *(char *)&g_gtend_cd_cmd_state = 0xb;
    return 0xb;
}
