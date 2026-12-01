#ifdef VERSION_US
extern char g_gtmenu_us_save_payload[];
void save_unpack_car_ids();
int crt_memcpy();

void apply_loaded_save_us(int save_buf)
{
    int v1;

    v1 = (int)g_gtmenu_us_save_payload;
    crt_memcpy(v1, save_buf, 0x6ba8);
    save_unpack_car_ids(v1);
}
#endif
