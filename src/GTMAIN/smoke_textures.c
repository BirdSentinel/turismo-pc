extern unsigned char k_gtmain_smoke_textures_lz[612];

unsigned char *load_tim_image_skip(unsigned char *tim, int xy);
void clear_smoke_particles();
int tim_upload_block();
int lz_decompress_block();

void load_smoke_textures(void)
{
    unsigned char *tim;
    int buf[2048];

    lz_decompress_block((int)buf, (int)k_gtmain_smoke_textures_lz);
    tim = load_tim_image_skip((unsigned char *)buf, 0x1a0);
    tim = load_tim_image_skip(tim, 0x1a4);
    tim = load_tim_image_skip(tim, 0x1a8);
    load_tim_image_skip(tim, 0x1ac);
    tim_upload_block((int)&buf[2], 0x1ff0000, -1);
    clear_smoke_particles();
}
