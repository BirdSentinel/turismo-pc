extern char k_gtmenu_carinf_filename[];
extern char g_gtmenu_carinf_file_path_buf[];
int crt_getenv_csv_field();

int get_carinf_filename(void)
{
    return crt_getenv_csv_field((int)k_gtmenu_carinf_filename, 0, (int)g_gtmenu_carinf_file_path_buf);
}
