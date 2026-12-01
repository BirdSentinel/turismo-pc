/* Reads the header of the car archive into buf, keeping the header pointer for
   car_archive_load_entry. */
extern int g_gtmain_car_loader_entry_id;
extern int g_gtmain_car_loader_file_id;
extern char g_gtmain_car_loader_offset[];
int archive_read_header();

void load_car_archive_header(int buf, int size)
{
    g_gtmain_car_loader_entry_id = archive_read_header(g_gtmain_car_loader_file_id, (int)g_gtmain_car_loader_offset, buf, size);
}
