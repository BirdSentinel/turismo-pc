/* Course preview picture: unpacks a TIM from the arcade archive into one of two VRAM slots. */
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

void course_load_preview_tim(int entry)
{
    int tim;
    int arc;
    int slot;

#if defined(VERSION_US)
    tim = (int)g_gtos_us_shared_scratch_buf;
#elif defined(VERSION_EU)
    tim = (int)g_gtos_eu_shared_scratch_buf;
#else
    tim = (int)g_gtos_jp_shared_scratch_buf;
#endif
    arc = g_gtos_arcade_file_archive;
    slot = entry & 1;
    arc_unpack_entry(arc, entry, tim, 0);
    load_tim(tim, slot * 16 + 0x380 | 0x1f70000, -1, (slot * 80 + 0x100) << 16 | 0x280, -1, 1);
}
