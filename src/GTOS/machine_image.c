#include "car_spec.h"

extern int g_gtos_arcade_file_archive;
#if defined(VERSION_US)
extern char g_gtos_us_shared_scratch_buf[];
#elif defined(VERSION_EU)
extern char g_gtos_eu_shared_scratch_buf[];
#else
extern char g_gtos_jp_shared_scratch_buf[];
#endif
void arc_unpack_entry();
void load_tim();

void machine_load_image(int car, int selected, int slot)
{
    int buf;
    int archive;
    int image;

#if defined(VERSION_US)
    buf = (int)g_gtos_us_shared_scratch_buf;
#elif defined(VERSION_EU)
    buf = (int)g_gtos_eu_shared_scratch_buf;
#else
    buf = (int)g_gtos_jp_shared_scratch_buf;
#endif
    archive = g_gtos_arcade_file_archive;
    car *= 40;
    selected = selected * 10 + (int)g_gtos_arcade_car_spec_table;
    image = ((CarSpec *)(car + selected))->image;
    arc_unpack_entry(archive, image, buf, 0);
    load_tim(buf, (slot << 4) + 0x380 | 0x1ff0000, -1, ((slot * 48 + 0x100) << 16) | 0x380, -1, 1);
}
