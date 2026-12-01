#ifdef VERSION_EU
#include <sys/types.h>
#include <ctype.h>
#include <stdio.h>
typedef struct {
    char *name;
    short value;
    short xOffset;
} LogoEntry;

LogoEntry k_gtmenu_eu_logo_entries[] = {
    { "tm2v", 10, 5 },
    { "tm2s", 10, 5 },
    { "tsoo", 13, -46 },
    { "tsor", 13, -45 },
    { "tson", 13, -45 },
    { "nr02", 7, -33 },
    { "nr32", 9, -33 },
    { "nr33", 13, -43 },
    { "nv33", 13, -33 },
    { "nq14", 13, -44 },
    { "ns14", 13, -44 },
    { "nq23", 9, -23 },
    { "ns23", 9, -23 },
    { "nq13", 6, -23 },
    { "ns13", 6, -23 },
    { "npro", 8, -28 },
    { "npri", 13, -27 },
    { "n180", 12, -28 },
    { "nplo", 9, -28 },
    { "mgoo", 10, 0 },
    { "mgot", 10, 0 },
    { "mgto", 13, 0 },
    { "mgtt", 13, 0 },
    { "mgtm", 13, 0 },
    { "mftr", 12, -3 },
    { "mfto", 12, -18 },
    { "mmgo", 10, -33 },
    { "hnsx", 8, -8 },
    { "hnsr", 10, -49 },
    { "hpre", 9, -12 },
    { "hprv", 9, -40 },
    { "hdel", 10, -25 },
    { "hder", 10, -25 },
    { "hcvo", 11, -21 },
    { "hcfo", 11, -21 },
    { "an16", 7, -49 },
    { "av16", 8, -49 },
    { "as16", 10, -49 },
    { "afo7", 9, -48 },
    { "slgn", 11, 1 },
    { "slgw", 11, 1 },
    { "sipa", 14, -11 },
    { "sipb", 14, 15 },
    { "sipc", 14, 15 },
    { "sipd", 14, 15 },
    { "sipz", 12, 41 },
    { "sips", 13, 23 },
    { "sipw", 12, 41 },
    { "sipt", 13, 23 },
    { "ccrv", 14, -42 },
    { "ccrc", 14, -42 },
    { "cc67", 17, -6 },
    { "c-67", 17, -6 },
    { "arod", 16, -49 },
    { "a-od", 16, -49 },
    { 0, 0, 0 },
};

LogoEntry alternateLogoEntries[] = {
    { "hnsx", 9, -8 },
    { "hnsr", 11, -8 },
    { "hpre", 11, -12 },
    { "hprv", 12, -31 },
    { "hdel", 11, -14 },
    { "hder", 11, -14 },
    { "hcvo", 11, -49 },
    { "hcfo", 11, -49 },
    { "hcrx", 9, -10 },
    { "h-rx", 9, -10 },
    { 0, 0, 0 },
};

int g_gtmenu_eu_logo_idx_us_confirm = -1;
int g_gtmenu_eu_logo_shade_scale = 7;
int g_gtmenu_eu_logo_alt_flag = 0;

extern char loadedLogoName[];
extern int g_gtmenu_lang_unit_mode;
void menu_img_load_tim();
int strcmp();
char *crt_strcpy(char *, const char *);
char *crt_strcat(char *, const char *);

int load_car_logo_eu(char *name)
{
    char logo[64];
    char prefix[8];
    LogoEntry *entry;
    int i;
    int unset;

    if (strcmp(name, loadedLogoName) == 0)
        return 0;

    g_gtmenu_eu_logo_alt_flag = 0;
    if (!*(unsigned char *)&g_gtmenu_lang_unit_mode && (char)tolower(name[0]) == 'h')
        g_gtmenu_eu_logo_alt_flag = 1;

    crt_strcpy(loadedLogoName, name);
    crt_strcpy(logo, name);
    logo[4] = '\0';
    crt_strcpy(prefix, logo);
    if (g_gtmenu_eu_logo_alt_flag) {
        crt_strcat(logo, "a.tim");
        entry = alternateLogoEntries;
    } else {
        crt_strcat(logo, ".tim");
        entry = k_gtmenu_eu_logo_entries;
    }
    printf("load logo=%s\n", logo);
    unset = -1;
    menu_img_load_tim(logo, 0x1e60280, -1, 0x1d003c0, unset, 0);
    g_gtmenu_eu_logo_idx_us_confirm = unset;
    for (i = 0; entry->name; ++entry, ++i) {
        if (g_gtmenu_eu_logo_idx_us_confirm >= 0)
            return 1;
        if (strcmp(prefix, entry->name) == 0)
            g_gtmenu_eu_logo_idx_us_confirm = i;
    }
    return 1;
}
asm("\t.globl\tcar_logo_load\ncar_logo_load = load_car_logo_eu\n"
    "\t.globl\tg_gtmenu_car_logo_active_idx\ng_gtmenu_car_logo_active_idx = g_gtmenu_eu_logo_idx_us_confirm\n"
    "\t.globl\tk_gtmenu_eu_logo_icon_col\nk_gtmenu_eu_logo_icon_col = k_gtmenu_eu_logo_entries + 4\n"
    "\t.globl\tk_gtmenu_eu_logo_xoff_col\nk_gtmenu_eu_logo_xoff_col = k_gtmenu_eu_logo_entries + 6\n"
    "\t.globl\tk_gtmenu_eu_alt_logo_icon_col\nk_gtmenu_eu_alt_logo_icon_col = alternateLogoEntries + 4\n"
    "\t.globl\tk_gtmenu_eu_alt_logo_xoff_col\nk_gtmenu_eu_alt_logo_xoff_col = alternateLogoEntries + 6\n");
#endif
