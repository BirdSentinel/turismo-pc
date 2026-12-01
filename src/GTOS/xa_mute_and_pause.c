void spu_set_cd_volume();
int CdControlF();

void xa_mute_and_pause(void)
{
    spu_set_cd_volume(7);
    CdControlF(9, 0);
}
