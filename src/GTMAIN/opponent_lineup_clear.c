extern char g_gtmain_ai_car_packed_ids[];
int crt_memset();

void clear_opponent_lineup(void)
{
    crt_memset((int)g_gtmain_ai_car_packed_ids, 0, 0xc);
}
