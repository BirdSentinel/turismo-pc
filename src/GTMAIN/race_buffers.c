extern int current_course;
extern char g_gtmain_race_ot_buf_0[];
extern char g_gtmain_race_ot_buf_1[];
extern char g_gtmain_race_prim_pool_0[];
extern char g_gtmain_race_prim_pool_1[];
void build_course_fog_lut();
void ot_init_buffers();
void prim_buf_init_gtmain();

void init_race_buffers(void)
{
    ot_init_buffers((int)g_gtmain_race_ot_buf_0, (int)g_gtmain_race_ot_buf_1, 0x20c8);
    prim_buf_init_gtmain((int)g_gtmain_race_prim_pool_0, (int)g_gtmain_race_prim_pool_1, 0x20000);
    build_course_fog_lut(*(unsigned char *)&current_course);
}
