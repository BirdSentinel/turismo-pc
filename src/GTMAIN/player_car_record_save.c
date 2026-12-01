#include "record_store.h"

extern char g_gtmain_session_settings[];
extern char g_gtmain_player_car_records[];
void *crt_memcpy(void *, const void *, unsigned int);

void save_player_car_record(void)
{
    unsigned char mode = g_gtmain_garage_record_store.mode;
    if (mode == 2) {
        unsigned char other = g_gtmain_session_settings[1];
        if (other != mode && other != 4) {
            crt_memcpy(g_gtmain_garage_record_store.records + g_gtmain_garage_record_store.current * 96, g_gtmain_player_car_records, 96);
        }
    }
}
