#ifndef VERSION_US
#include <sys/types.h>
#include <libetc.h>

#ifdef VERSION_EU
extern int g_gtmenu_lang_unit_mode;
extern int g_gtmenu_eu_raw_arc_base;
void sound_vsync_install();
void gtmenu_load_inst_bank();
void menu_img_open();
void init_menu_config();
void load_menu_icons();
#else
extern int g_gtmenu_raw_arc_base;
#endif

void car_db_reset_ptrs();
void car_db_load();
void menu_seq_init();
void car_logo_reset();
void init_menu_resource_archive();
int cd_load_file_retry();
int disp_set_mask();

void gtmenu_load_resources(void)
{
#ifdef VERSION_EU
    init_menu_config();
    g_gtmenu_eu_raw_arc_base = cd_load_file_retry((int)"menu_raw.arc", 0, 0, 0);
#else
    init_menu_config();
    g_gtmenu_raw_arc_base = cd_load_file_retry((int)"menu_raw.arc", 0, 0, 0);
#endif
    init_menu_resource_archive();
    menu_seq_init();
#ifdef VERSION_EU
    menu_img_open(*(unsigned char *)&g_gtmenu_lang_unit_mode);
    gtmenu_load_inst_bank((int)"gt.ins");
    sound_vsync_install();
#else
    menu_img_open();
    gtmenu_load_inst_bank((int)"gt.ins");
    sound_vsync_install();
#endif
    car_db_reset_ptrs();
    car_db_load();
#ifdef VERSION_EU
    VSync(0);
#else
    VSync(0);
#endif
    disp_set_mask(0);
#ifdef VERSION_EU
    load_menu_icons();
#else
    load_menu_icons();
#endif
    car_logo_reset();
}
#endif
