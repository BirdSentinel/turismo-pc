/* Load one entry of the configured car file's archive. */
#include "car_file_config.h"

extern int g_gtmenu_car_file_arc_hdr;
extern char g_gtmenu_car_file_arc_lba[];
void *cd_load_archive_entry();

void *car_file_load_entry(int index, void *dst, int max_size)
{
    return cd_load_archive_entry(g_gtmenu_car_file_path, g_gtmenu_car_file_arc_hdr, *(int *)g_gtmenu_car_file_arc_lba, index, dst, max_size);
}
