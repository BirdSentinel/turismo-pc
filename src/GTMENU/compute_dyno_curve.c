typedef struct {
    short count;
    char before_rpms_padding[10];
    int rpms[32];
    unsigned short max_rpm;
} EngineSpec;

typedef struct {
    short max_ps;
    short max_ps_rpm;
    short max_torque;
    short max_torque_rpm;
    short before_count_padding;
    short count;
    short rpms[16];
    short ps[16];
    short torque[16];
} DynoOut;

int eval_engine_curve();

void compute_dyno_curve(EngineSpec *spec, DynoOut *out)
{
    int max_ps = 0;
    int max_ps_rpm = 0;
    int max_tq = 0;
    int max_tq_rpm = 0;
    int i = 0;
    int rpm;

    {
        int n = spec->count;
        out->count = n;
        for (; i < n; i++) {
            rpm = (spec->rpms[i] * 60) / 4096;
            rpm = ((rpm + 50) / 100) * 100;
            out->rpms[i] = rpm;
        }
    }

    i = 0;
    for (rpm = out->rpms[0]; rpm <= spec->max_rpm; rpm += 100) {
        int tq_raw = eval_engine_curve(spec, (rpm << 12) / 60);
        int tq = (tq_raw * 10) / 39;
        int kgm = (int)(((long long)tq_raw << 12) / 40141);
        long long prod;
        int ps;
#ifdef VERSION_US
        tq = (tq * 72329) / 10000;
#endif
        prod = (long long)kgm * rpm;
        if (prod < 0) {
            prod += 4095;
        }
        ps = (int)(((long long)(int)(prod >> 12) << 12) / 2864);
#ifdef VERSION_US
        ps = (ps * 1000) / 1014;
#elif defined(VERSION_EU)
        {
            int t = ps * 125;
            __asm__("" : "=r"(t) : "0"(t));
            ps = (t << 3) / 1014;
        }
#endif

        if (out->rpms[i] == rpm) {
            out->ps[i] = ps;
            out->torque[i] = tq;
            i++;
        }
        if (max_tq < tq) {
            max_tq = tq;
            max_tq_rpm = rpm;
        }
        if (max_ps < ps) {
            max_ps = ps;
            max_ps_rpm = rpm;
        }
    }

    if (out != 0) {
        out->max_ps = max_ps;
        out->max_ps_rpm = max_ps_rpm;
        out->max_torque = max_tq;
        out->max_torque_rpm = max_tq_rpm;
    }
}
