extern int g_gtend_stream_dat_lba;
int cd_file_query_gtend();
int CdPosToInt();

void stream_dat_locate(void)
{
    int cd_file[6];

    do {
    } while (cd_file_query_gtend((int)"stream.dat", (int)&cd_file) != 0);
    g_gtend_stream_dat_lba = CdPosToInt((int)&cd_file);
}
