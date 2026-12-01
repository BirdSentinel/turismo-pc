#include "keyboard_input.h"
#include "machine_get.h"
#include <sys/types.h>
#include <stdio.h>
extern char g_gtmain_license_name_kbd_state[];
extern char g_gtmain_license_session_screen[];
extern int g_gtmain_menu_runner_ptr;
extern char g_gtmain_license_record_names[];
extern char g_gtmain_player_name_entry_buf[];
extern char g_gtmain_quick_menu_state[];
int menu_stack_push();
void menu_play_sfx_gtmain();
void menu_bgm_poll();
int crt_strcpy();


#if defined(VERSION_US) || defined(VERSION_EU)
extern char g_gtmain_str_congratulations[];
#endif

int license_acquired_update(void);
int license_acquired_draw(int, int, int, int, int);
int license_acquired_init(void);
int menu_screen_noop(void);

extern struct GTScreenDescriptor g_gtmain_license_award_screen;
struct LicenseData {
    char pad[5];
    char index;
    char group;
    char event;
    char before_flags_padding[2];
    unsigned char flags;
    char before_name_padding[3];
    char name[14];
};

int license_name_entry_update(void)
{
    char *option = (char *)g_gtmain_menu_runner_ptr;
    int result = 0;
    struct LicenseData *license;
    char *name;
    char *entry;
    char *message;
    unsigned char flags;

    menu_bgm_poll();
    license = (struct LicenseData *)g_gtmain_quick_menu_state;
    if (*option != 0) {
        switch (keyboard_input((KbState *)g_gtmain_license_name_kbd_state, (unsigned short *)(option + 2))) {
        case 0:
            name = license->name;
            crt_strcpy(g_gtmain_player_name_entry_buf, name);
            entry = ((char (*)[8][8][28])g_gtmain_license_record_names)[((struct LicenseData *)g_gtmain_quick_menu_state)->group][((struct LicenseData *)g_gtmain_quick_menu_state)->event][((struct LicenseData *)g_gtmain_quick_menu_state)->index];
            crt_strcpy(entry, name);
            printf("license name %d <%s><%s>
", ((struct LicenseData *)g_gtmain_quick_menu_state)->index, name, entry);
            flags = ((struct LicenseData *)g_gtmain_quick_menu_state)->flags;
            message = g_gtmain_license_session_screen;
            if (flags & 1) {
                /* Keep the low half schedulable across the jump to the common path. */
                __asm__("lui %0, %%hi(g_gtmain_license_award_screen)" : "=r"(message));
                __asm__("addiu %0, %0, %%lo(g_gtmain_license_award_screen)" : "=r"(message) : "0"(message));
            } else if (flags & 4) {
                message = (char *)&machine_get_screen;
                printf("to get!!!
");
            }
            menu_stack_push(message);
            menu_play_sfx_gtmain(4);
            result = 3;
            break;
        case -2:
            menu_play_sfx_gtmain(6);
            break;
        case -1:
            break;
        }
    }
    return result;
}
