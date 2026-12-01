extern int g_gtmain_prim_buf_size;
extern int g_gtmain_prim_alloc_ptr;
extern int g_gtmain_prim_buf_end;
extern int g_gtmain_prim_buf_bases;
extern int g_gtmain_prim_buf_idx;

int prim_buf_select(int buf_idx)
{
    int v1;
    int v2;
    int v3;

    v1 = ((int *)&g_gtmain_prim_buf_bases)[buf_idx];
    v2 = g_gtmain_prim_buf_size;
    g_gtmain_prim_buf_idx = buf_idx;
    g_gtmain_prim_alloc_ptr = v1;
    v3 = v1 + v2;
    g_gtmain_prim_buf_end = v3;
    return v3;
}
