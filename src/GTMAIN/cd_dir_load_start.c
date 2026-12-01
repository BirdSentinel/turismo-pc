/* Starts loading the ISO 9660 directory: reads from the volume descriptor at sector 16 into the
   ISO sector buffer, walking each sector with the directory callback. */
asm("\t.comm\tg_gtmain_cd_sector_dest_ptr, 4\n");
extern unsigned char *g_gtmain_cd_sector_dest_ptr;
extern signed char g_gtmain_iso_walk_state;
extern unsigned char g_gtmain_iso_sector_buf[];
void cd_read_begin_lba(int);
int iso_dir_walk_sector_cb(void);
int cd_set_sector_cb_gtos(int);

void cd_dir_load_start(void)
{
    g_gtmain_iso_walk_state = 1;
    g_gtmain_cd_sector_dest_ptr = g_gtmain_iso_sector_buf;
    cd_set_sector_cb_gtos((int)iso_dir_walk_sector_cb);
    cd_read_begin_lba(0x10);
}
