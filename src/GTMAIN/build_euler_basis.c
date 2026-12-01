extern short gt_sin_tbl[];
extern short gt_cos_tbl[];

void build_euler_basis(short *a0, short *a1, short *a2, int a3, int a4, int a5)
{
    int sp = gt_sin_tbl[a3 & 0xfff];
    int cp = gt_cos_tbl[a3 & 0xfff];
    int sr = gt_sin_tbl[a4 & 0xfff];
    int cr = gt_cos_tbl[a4 & 0xfff];
    int sy = gt_sin_tbl[a5 & 0xfff];
    int cy = gt_cos_tbl[a5 & 0xfff];
    int cy_sr = (cy * sr) / 4096;
    int sy_sr = (sy * sr) / 4096;
    a1[0] = (cy * cr) / 4096;
    a1[1] = (sy * cr) / 4096;
    a1[2] = -sr;
    a0[0] = (cy_sr * sp) / 4096 - (sy * cp) / 4096;
    a0[1] = (sy_sr * sp) / 4096 + (cy * cp) / 4096;
    a0[2] = (cr * sp) / 4096;
    a2[0] = (cy_sr * cp) / 4096 + (sy * sp) / 4096;
    a2[1] = (sy_sr * cp) / 4096 - (cy * sp) / 4096;
    a2[2] = (cr * cp) / 4096;
}
