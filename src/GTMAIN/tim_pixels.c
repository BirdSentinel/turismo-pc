int tim_upload_block();

int load_tim_pixels(char *base, int vram_xy)
{
    char *data = base + 8;

    if (*(int *)(base + 4) & 8) {
        data = base + (*(int *)(base + 8) + 8);
    }
    tim_upload_block(data, vram_xy, -1);
    return (int)(data + *(int *)data);
}
