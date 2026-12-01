void disp_clear_ot();
void disp_reset_prim_buf();
void disp_begin_frame(int target_buf)
{
    disp_clear_ot(target_buf);
    disp_reset_prim_buf(target_buf);
}
