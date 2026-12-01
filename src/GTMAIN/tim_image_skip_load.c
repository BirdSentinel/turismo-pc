/* Uploads a TIM's image to VRAM at xy (x in the low half, y in the high) and returns the data after
   it. A TIM is an id word, a flag word whose bit 3 says a CLUT block follows, then its blocks, each
   led by its length in bytes; the CLUT is skipped. */
int tim_upload_block();

unsigned char *load_tim_image_skip(unsigned char *tim, int xy)
{
    unsigned char *block = tim + 8;

    if (*(unsigned int *)(tim + 4) & 8)
        block = tim + (8 + *(unsigned int *)block);
    tim_upload_block(block, xy, -1);
    return block + *(unsigned int *)block;
}
