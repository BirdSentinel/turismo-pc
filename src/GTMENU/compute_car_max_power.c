/* A car's dyno curve from its spec; returns its peak power. */
void build_engine_curve();
void compute_dyno_curve();

static unsigned short compute_car_max_power(void *spec, unsigned short *dyno)
{
    char engine[176];

    build_engine_curve(spec, engine, 0);
    compute_dyno_curve(engine, dyno);
    return *dyno;
}
