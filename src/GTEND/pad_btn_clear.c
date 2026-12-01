/* Clear a player pad's four button words. */

void pad_btn_clear(unsigned short *btn)
{
    btn[0] = 0;
    btn[1] = 0;
    btn[2] = 0;
    btn[3] = 0;
}
