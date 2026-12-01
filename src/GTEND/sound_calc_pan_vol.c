extern unsigned short k_gtend_spu_pan_table[128];

void sound_calc_pan_vol(short *dst, int vol, int pan)
{
    dst[0] = (k_gtend_spu_pan_table[127 - pan] * vol) >> 14;
    dst[1] = (k_gtend_spu_pan_table[pan] * vol) >> 14;
}
