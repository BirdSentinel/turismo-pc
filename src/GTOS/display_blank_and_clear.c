/* Display blanking: turns the display off after the next vertical blank and clears VRAM. */
void vram_clear_screen();
void disp_set_mask(int);
int VSync();

void display_blank_and_clear(void)
{
    VSync(0);
    disp_set_mask(0);
    vram_clear_screen();
}
