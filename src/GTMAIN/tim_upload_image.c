/* Uploads a TIM file's CLUT and pixel blocks to VRAM; -1 positions or sizes
   keep the block's own. */
#include <sys/types.h>
#include <libgte.h>
#include <inline_c.h>

extern int tim_upload_block();
void tim_upload_image(int *tim, int clut_xy, int clut_wh, int pixel_xy, int pixel_wh, int pixels_first)
{
    register int pos __asm__("$18") = pixel_xy;

    if (!(tim[1] & 8)) {
        tim_upload_block((char *)tim + 8, pos, -1);
    } else {
        register int len __asm__("$2") = tim[2];
        register char *clut __asm__("$17") = (char *)tim + 8;
        register char *px __asm__("$16") = clut + len;
        if (pixels_first == 0) {
            tim_upload_block(clut, clut_xy, clut_wh);
            tim_upload_block(px, pos, pixel_wh);
        } else {
            tim_upload_block(px, pos, pixel_wh);
            tim_upload_block(clut, clut_xy, clut_wh);
        }
    }
}
