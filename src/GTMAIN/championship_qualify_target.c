struct S24 {
    int *a;
    int pad[5];
};
extern struct S24 g_gtmain_champ_event_times_view[];
extern unsigned char g_gtmain_active_series_or_license_class;
extern unsigned char g_gtmain_active_round_or_license_test;

int championship_qualifying_target(void)
{
    int i = g_gtmain_active_series_or_license_class;
    int j = g_gtmain_active_round_or_license_test;
    return g_gtmain_champ_event_times_view[i].a[j];
}
