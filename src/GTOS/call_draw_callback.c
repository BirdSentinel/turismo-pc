/* Calls a menu header entry's draw routine with its ordering table and position. */
void call_draw_callback(int draw, int ot, int x, int y, int fb_y, int t)
{
    ((int (*)())draw)(ot, x, y, fb_y, t);
}
