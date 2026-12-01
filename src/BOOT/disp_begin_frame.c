void ot_clear_disp();
void disp_reset_prim_buf();

void disp_begin_frame(int buf_sel)
{
    ot_clear_disp(buf_sel);
    disp_reset_prim_buf(buf_sel);
}
