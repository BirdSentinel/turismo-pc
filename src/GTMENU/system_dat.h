#ifndef GTMENU_SYSTEM_DAT_H
#define GTMENU_SYSTEM_DAT_H

/* Fields of the loaded system.dat image that GTMENU reads. */
#if defined(VERSION_US) || defined(VERSION_EU)
extern char g_system_dat_buf[];
#define carcode_count (*(short *)(g_system_dat_buf + 0xE))
#define carcode_table (*(unsigned char **)(g_system_dat_buf + 0x24))
#define g_gtmenu_sysdat_car_colors_ptr (*(char **)(g_system_dat_buf + 0x28))
#else
extern short carcode_count;
extern unsigned char *carcode_table;
extern char *g_gtmenu_sysdat_car_colors_ptr;
#endif

char *skip_byte_records(char *rec, int count);
char *skip_pair_records(char *rec, int count);

#endif
