typedef struct {
    int f00;
    int dt;
    int inv_dt;
    char pad0c[1702 - 12];
    short scale;
} CarTime;
extern int g_gtmain_phys_dt_fixed;
extern int frame_rate;

void car_update_time_step(CarTime *car)
{
    if (car->scale == 4096) {
        car->dt = g_gtmain_phys_dt_fixed;
        car->inv_dt = frame_rate << 12;
    } else {
        car->dt = (car->scale * g_gtmain_phys_dt_fixed) / 4096;
        car->inv_dt = (frame_rate << 24) / car->scale;
    }
}
