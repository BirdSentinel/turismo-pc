/* Shows a license test's result after the run and returns what the player chose next. */
#include "machine_get.h"
#include "race_menu_root.h"
#include "archive.h"
#include <sys/types.h>
#include <stdio.h>
extern char g_gtmain_license_result_assets_loaded[];
extern char g_gtmain_license_session_screen[];
extern char g_gtmain_menu_root_screen_desc[];
extern char g_gtmain_menu_root_ctx[];
extern int g_gtmain_active_series_or_license_class;
extern int g_gtmain_active_round_or_license_test;
extern char g_gtmain_menu_work_area[];
extern char g_gtmain_license_result_tim_buf[];
/* The license result screens' state, kept in g_gtmain_quick_menu_state while they run. */
struct LicenseResultState {
    char title_slot_padding[4];
    signed char medal;
    signed char slot;
    unsigned char license_class;
    unsigned char test;
    signed char choice;
    char show_image;
    unsigned char flags;
    char next_test;
    char pad0c[36];
    MachineGetState machine_get;
};

extern char g_gtmain_quick_menu_state[];
#define LICENSE_RESULT_STATE ((struct LicenseResultState *)g_gtmain_quick_menu_state)
void race_menu_set_initial_screen();
int race_menu_run_loop();
int archive_read_header();
int archive_load_entry();
void xa_init_stream_sector();
void cd_set_drive_mode();
int xa_stop();
void tim_upload_image();
int crt_getenv();

void cd_set_drive_mode(int);

int license_result_update(void);
int license_result_draw(int, int, int, int, int);
int license_result_init(void);
int menu_screen_noop(void);

#if defined(VERSION_US) || defined(VERSION_EU)
extern char g_gtmain_license_title_buf[];
void xa_init_stream_sector_west();
#else
extern char g_gtmain_jp_license_title_buf[];
#endif
#ifdef VERSION_EU
int race_menu_run_loop_eu();
#endif

struct GTScreenDescriptor g_gtmain_license_result_screen = {
    0,
#if defined(VERSION_US) || defined(VERSION_EU)
    g_gtmain_license_title_buf,
#else
    g_gtmain_jp_license_title_buf,
#endif
    license_result_update,
    license_result_draw,
    license_result_init,
    menu_screen_noop,
    18,
};

int license_result_menu(int medal, int slot, int flags)
{
    char loaded;
    struct LicenseResultState *state;
    int name;
    ArchiveHeader *header;
    unsigned int size;
    int buf;
    int screen;
    int base_sector;
    unsigned char license_class;
    unsigned char test;
    int choice;

    loaded = *(char *)g_gtmain_license_result_assets_loaded;
    state = LICENSE_RESULT_STATE;
    if (loaded == 0) {
        *(char *)g_gtmain_license_result_assets_loaded = 1;
        cd_set_drive_mode(0x80);
        name = (int)"arcade2.file";
        header = (ArchiveHeader *)archive_read_header(crt_getenv(name), (int)&base_sector, (int)(char *)&g_gtmain_menu_work_area, 0x1000);
        size = header->entries[5].size;
        buf = (int)g_gtmain_license_result_tim_buf;
        archive_load_entry(crt_getenv(name), header, base_sector, 5, buf, (size + 3) & -4);
        tim_upload_image(buf, 0x1ff0180, -1, 0x10001c0, -1, 1);
    }
    printf("license result menu\n");
    screen = (int)(char *)&g_gtmain_license_session_screen;
    license_class = *(unsigned char *)&g_gtmain_active_series_or_license_class;
    test = *(unsigned char *)&g_gtmain_active_round_or_license_test;
    LICENSE_RESULT_STATE->medal = medal;
    LICENSE_RESULT_STATE->slot = slot;
    LICENSE_RESULT_STATE->flags = flags;
    LICENSE_RESULT_STATE->license_class = license_class;
    LICENSE_RESULT_STATE->test = test;
    machine_get_setup(&state->machine_get, 1, (struct GTScreenDescriptor *)screen, 0x12, 0);
    LICENSE_RESULT_STATE->next_test = 0;
#if defined(VERSION_US) || defined(VERSION_EU)
    if (medal <= 0)
#else
    if (medal < 0)
#endif
        race_menu_set_initial_screen(screen);
    else
        race_menu_set_initial_screen((int)&g_gtmain_license_result_screen);
    race_menu_set_root(g_gtmain_menu_root_ctx, (struct GTScreenDescriptor *)g_gtmain_menu_root_screen_desc);
#if defined(VERSION_US) || defined(VERSION_EU)
    xa_init_stream_sector_west();
#else
    xa_init_stream_sector();
#endif
    xa_stop(1);
#ifdef VERSION_EU
    race_menu_run_loop_eu();
#else
    race_menu_run_loop();
#endif
    xa_stop(1);
    choice = state->choice;
    return choice;
}
