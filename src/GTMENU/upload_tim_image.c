/* Uploads a TIM image to VRAM: its pixels alone, or its CLUT and pixels in either order. */
void upload_tim_block();

void upload_tim_image(int *tim, int clut_xy, int clut_wh, int pixel_xy, int pixel_wh, int pixels_first)
{
    register int pixel_pos __asm__("$18") = pixel_xy;

    if (!(tim[1] & 8)) { /* TIM flag bit 3: a CLUT block follows the header */
        upload_tim_block((char *)tim + 8, pixel_pos, -1);
    } else {
        register int clut_len __asm__("$2") = tim[2];
        register char *clut __asm__("$17") = (char *)tim + 8;
        register char *pixels __asm__("$16") = clut + clut_len;
        if (pixels_first == 0) {
            upload_tim_block(clut, clut_xy, clut_wh);
            upload_tim_block(pixels, pixel_pos, pixel_wh);
        } else {
            upload_tim_block(pixels, pixel_pos, pixel_wh);
            upload_tim_block(clut, clut_xy, clut_wh);
        }
    }
}
