/* Display: starts a frame in the front or back buffer by clearing its
   ordering table. */
void disp_clear_ot();
void disp_select_prim_buf();

void disp_begin_frame(int which)
{
    disp_clear_ot(which);
    disp_select_prim_buf(which);
}
