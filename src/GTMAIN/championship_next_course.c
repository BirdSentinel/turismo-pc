struct S24 {
    int *a;
    int pad[5];
};
extern struct S24 g_gtmain_champ_event_table[];
extern unsigned char g_gtmain_active_series_or_license_class;
extern unsigned char g_gtmain_active_round_or_license_test;

int championship_has_next_course(void)
{
    int event = g_gtmain_active_series_or_license_class;
    int course = g_gtmain_active_round_or_license_test;
    return g_gtmain_champ_event_table[event].a[course + 1] != 0;
}
