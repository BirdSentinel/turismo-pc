/* Opens car.file: reads its header into buf and records the header and the file's sector. */
#include "car_file_config.h"

extern int g_gtmenu_car_file_arc_hdr;
extern char g_gtmenu_car_file_arc_lba[];
int cd_open_archive_header();

void car_file_open(int buf, int size)
{
    g_gtmenu_car_file_arc_hdr = cd_open_archive_header(g_gtmenu_car_file_path, (int)g_gtmenu_car_file_arc_lba, buf, size);
}
