int crt_memset();
int DrawSync();
int LoadImage();

void vram_clear_screen(void)
{
    short local_b58[4];
    int v1;
    int v2;
    int v3;
    int v4;
    int local_b50[720];

    crt_memset((int)&local_b50, 0, 0xb40);
    DrawSync(0);
    v1 = 0;
    v2 = 0x3c0;
    v3 = 1;
    v4 = (int)&local_b58;
    do {
        local_b58[0] = 0;
        local_b58[1] = v1;
        local_b58[2] = v2;
        local_b58[3] = v3;
        LoadImage(v4, (int)&local_b50);
        DrawSync(0);
        ++v1;
        v4 = (int)&local_b58;
    } while ((unsigned char)(v1 < 0x1e0) != 0);
}
