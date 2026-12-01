/* Loads a TIM's image and CLUT into VRAM; -1 keeps the position or size the TIM gives. */
int load_tim_block();

void load_tim(int *tim, int clut_xy, int clut_wh, int image_xy, int image_wh, int image_first)
{
    register int xy __asm__("$18") = image_xy;

    if (!(tim[1] & 8)) {
        load_tim_block((char *)tim + 8, xy, -1);
    } else {
        register int len __asm__("$2") = tim[2];
        register char *clut __asm__("$17") = (char *)tim + 8;
        register char *image __asm__("$16") = clut + len;
        if (image_first == 0) {
            load_tim_block(clut, clut_xy, clut_wh);
            load_tim_block(image, xy, image_wh);
        } else {
            load_tim_block(image, xy, image_wh);
            load_tim_block(clut, clut_xy, clut_wh);
        }
    }
}
