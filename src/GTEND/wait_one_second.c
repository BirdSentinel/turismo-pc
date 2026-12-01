/* Waits one second: 60 vblanks, 50 in Europe. */
int VSync();

void vsync_wait_50_frames_eu(void)
{
    int v1;

    v1 = 0;
    do {
        VSync(0);
        ++v1;
#if defined(VERSION_EU)
    } while ((unsigned char)(v1 < 0x32) != 0);
#else
    } while ((unsigned char)(v1 < 0x3c) != 0);
#endif
}
