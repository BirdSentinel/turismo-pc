/* Tire temperature presets: the tune bytes the tire tables turn into temperature limits. */
typedef struct {
    unsigned char a0;
    unsigned char a1;
    unsigned char a2;
    unsigned char a3;
    unsigned char a4;
    unsigned char a5;
    unsigned char a6;
} TuneBytes;
extern TuneBytes g_gtmain_tire_temp_tune_bytes;

void set_tire_temperature_level(int level)
{
    switch (level) {
    case 1:
        g_gtmain_tire_temp_tune_bytes.a3 = 5;
        g_gtmain_tire_temp_tune_bytes.a5 = 30;
        g_gtmain_tire_temp_tune_bytes.a0 = 35;
        g_gtmain_tire_temp_tune_bytes.a4 = 10;
        g_gtmain_tire_temp_tune_bytes.a2 = 13;
        g_gtmain_tire_temp_tune_bytes.a6 = 15;
        g_gtmain_tire_temp_tune_bytes.a1 = 25;
        break;
    case 2:
        g_gtmain_tire_temp_tune_bytes.a3 = 3;
        g_gtmain_tire_temp_tune_bytes.a5 = 15;
        g_gtmain_tire_temp_tune_bytes.a0 = 18;
        g_gtmain_tire_temp_tune_bytes.a4 = 10;
        g_gtmain_tire_temp_tune_bytes.a2 = 13;
        g_gtmain_tire_temp_tune_bytes.a6 = 15;
        g_gtmain_tire_temp_tune_bytes.a1 = 25;
        break;
    default:
        g_gtmain_tire_temp_tune_bytes.a3 = 0;
        g_gtmain_tire_temp_tune_bytes.a5 = 0;
        g_gtmain_tire_temp_tune_bytes.a0 = 0;
        g_gtmain_tire_temp_tune_bytes.a4 = 0;
        g_gtmain_tire_temp_tune_bytes.a2 = 0;
        g_gtmain_tire_temp_tune_bytes.a6 = 0;
        g_gtmain_tire_temp_tune_bytes.a1 = 0;
        break;
    }
}
