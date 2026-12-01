extern char k_gtmain_carinf_filename[];
extern char g_gtmain_carinf_filename_buf[];
int crt_getenv_csv_field();

int carinf_filename(void)
{
    return crt_getenv_csv_field((int)k_gtmain_carinf_filename, 0, (int)g_gtmain_carinf_filename_buf);
}

int crt_atoi();
int carinf_size(void)
{
    int v1;
    int size_buf[4];

    v1 = crt_getenv_csv_field((int)k_gtmain_carinf_filename, 1, (int)&size_buf);
    return crt_atoi(v1);
}
