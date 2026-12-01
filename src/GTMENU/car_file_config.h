#ifndef CAR_FILE_CONFIG_H
#define CAR_FILE_CONFIG_H

extern const unsigned short *g_gtmenu_car_file_tpages;
extern char *g_gtmenu_car_file_path;
extern const unsigned short *g_gtmenu_car_file_cluts;

void configure_car_file(char *path, const unsigned short *tpages,
                        const unsigned short *cluts, int tpage_limit,
                        unsigned short clut_limit);

#endif
