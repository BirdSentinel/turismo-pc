/* Display blanking: turns the display off after the next vertical blank. */
void disp_set_mask(int);
int VSync();

void display_mask_off(void)
{
    VSync(0);
    disp_set_mask(0);
}
