/* Loads entry index of the configured car archive into dst (allocated when dst is 0). */
extern int g_gtmain_car_loader_entry_id;
extern int g_gtmain_car_loader_file_id;
extern char g_gtmain_car_loader_offset[];
int archive_load_entry();

int car_archive_load_entry(int index, void *dst, unsigned int max_size)
{
    return archive_load_entry(g_gtmain_car_loader_file_id, g_gtmain_car_loader_entry_id, *(int *)&g_gtmain_car_loader_offset, index, dst, max_size);
}
