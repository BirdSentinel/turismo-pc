void draw_vertical_gradient(int arg0, int arg1, int arg2, int arg3, int arg4, int arg5, unsigned char arg6, unsigned char arg7, unsigned char arg8, unsigned char arg9, unsigned char arg10, unsigned char arg11);

void draw_backdrop(int ot, int x, int y, int alpha)
{
    draw_vertical_gradient(ot + 0x3e80, x, y, 320, 240, alpha, 0, 32, 64, 32, 16, 16);
}
