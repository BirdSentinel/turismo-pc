int mc_read_raw_sector();
void *crt_memcpy();

int mc_read_dir_frames(char *a0)
{
    char buf[128];
    int i;
    for (i = 0; i < 15; i++) {
        if (mc_read_raw_sector(i + 1, buf) == 0) {
            return 0;
        }
        crt_memcpy(a0 + i * 32, buf, 32);
    }
    return 1;
}
