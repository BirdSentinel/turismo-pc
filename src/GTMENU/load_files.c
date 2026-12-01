#ifdef VERSION_US
#include <sys/types.h>
#include <libetc.h>
extern int g_gtmenu_lang_unit_mode;
extern int g_gtmenu_us_raw_arc_base;

void sound_vsync_install();
void gtmenu_load_inst_bank();
void car_db_reset_ptrs();
void car_db_load();
void menu_seq_init();
void menu_img_open();
void car_logo_reset();
void init_menu_config();
void load_menu_icons();
void init_menu_resource_archive();
int cd_load_file_retry();
int disp_set_mask();

void gtmenu_load_files(void)
{
    init_menu_config();
    g_gtmenu_us_raw_arc_base = cd_load_file_retry((int)"menu_raw.arc", 0, 0, 0);
    init_menu_resource_archive();
    menu_seq_init();
    menu_img_open(*(unsigned char *)&g_gtmenu_lang_unit_mode);
    gtmenu_load_inst_bank((int)"gt.ins");
    sound_vsync_install();
    car_db_reset_ptrs();
    car_db_load();
    VSync(0);
    disp_set_mask(0);
    load_menu_icons();
    car_logo_reset();
}
#endif
