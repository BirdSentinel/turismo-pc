extern int g_gtos_stream_dat_base_lba;
int cd_find_file();
int CdPosToInt();

void stream_file_locate(void)
{
    int cd_file[6];

    do {
    } while (cd_find_file((int)"stream.dat", (int)&cd_file) != 0);
    g_gtos_stream_dat_base_lba = CdPosToInt((int)&cd_file);
}
