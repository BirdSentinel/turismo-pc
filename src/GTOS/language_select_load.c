/* Loads the language screen's picture and the chosen language's text from
   the arcade archive. */
#if defined(VERSION_US) || defined(VERSION_EU)
#include "carcade.h"

extern char g_gtos_localized_text_buf[];
extern unsigned char g_gtos_eu_selected_language;
extern char g_gtos_eu_shared_scratch_buf[];
extern char g_gtos_eu_mc_save_area[];
void cd_set_mode();
CarcadeIndex *arc_load_index();
int arc_load_entry();
void load_tim();
int crt_getenv();

void language_select_load(void)
{
    char *file;
    int name;
    CarcadeIndex *index;
    int base;
    int path;
    char *tim;
    int size;
    int entry;
    int text_path;
    int align;

    cd_set_mode(0x80);
    file = "arcade2.file";
    name = crt_getenv(file);
    index = arc_load_index(name, &base, g_gtos_eu_mc_save_area, 0x1000);
    size = index->entries[22].f8;
    path = crt_getenv(file);
    tim = g_gtos_eu_shared_scratch_buf;
    align = -4;
    arc_load_entry(path, index, base, 22, tim, size + 3 & align);
    load_tim(tim, 0xff0300, -1, 0x300, -1, 1);
    entry = (g_gtos_eu_selected_language << 1) + 11;
    size = index->entries[entry].f8;
    text_path = crt_getenv(file);
    arc_load_entry(text_path, index, base, entry, g_gtos_localized_text_buf, size + 3 & align);
}
#endif
