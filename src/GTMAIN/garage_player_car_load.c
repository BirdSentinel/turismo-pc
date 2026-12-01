#include "record_store.h"

extern char g_gtmain_player_car_records[];
void *crt_memcpy(void *, const void *, unsigned int);
void resolve_car_model_id(int, int);

void load_garage_player_car(int a0, int a1, int a2)
{
    crt_memcpy(g_gtmain_player_car_records + a0 * 96, g_gtmain_garage_record_store.records + a1 * 96, 96);
    resolve_car_model_id(a0, a2);
}
