void spu_set_cd_vol_shift();
int CdControlF();

void xa_mute_and_pause(void)
{
    spu_set_cd_vol_shift(7);
    CdControlF(9, 0);
}
