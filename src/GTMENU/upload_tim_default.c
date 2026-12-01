/* Upload a TIM to the given CLUT and pixel positions in VRAM. */
void upload_tim_image(int *tim, int clut_xy, int clut_wh, int pixel_xy, int pixel_wh, int pixels_first);

void upload_tim_default(int clut_xy, int pixel_xy, int *tim)
{
    upload_tim_image(tim, clut_xy, -1, pixel_xy, -1, 1);
}
