extern char g_gtmenu_tune_spec_before[];
extern char g_gtmenu_tune_stats_before[];
int car_db_get_base(void);
void crt_memcpy(void *, void *, int);
void build_tuned_car_spec();
void compute_car_dyno_and_gears(void *, void *, void *);

void compute_car_spec_summary(void *garage_car)
{
    unsigned short buf[48];
    char out[64];
    int v = car_db_get_base();

    crt_memcpy(buf, garage_car, 96);
    buf[0]++;
    build_tuned_car_spec(g_gtmenu_tune_spec_before, buf, v);
    compute_car_dyno_and_gears(g_gtmenu_tune_spec_before, out, g_gtmenu_tune_stats_before);
}
