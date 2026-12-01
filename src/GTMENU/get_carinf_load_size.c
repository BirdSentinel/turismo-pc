extern char k_gtmenu_carinf_filename[];
int crt_getenv_csv_field();
int crt_atoi();

int get_carinf_load_size(void)
{
    int v1;
    int field_buf[4];

    v1 = crt_getenv_csv_field((int)k_gtmenu_carinf_filename, 1, (int)&field_buf);
    return crt_atoi(v1);
}
