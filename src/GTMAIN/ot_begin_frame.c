void clear_ots();
void prim_buf_select_video();
void ot_begin_frame(int buf_sel)
{
    clear_ots(buf_sel);
    prim_buf_select_video(buf_sel);
}
