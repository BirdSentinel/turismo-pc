/* A car's dyno curve and gear chart from its spec; returns its peak power. */
void build_engine_curve(void *, void *, int);
void build_transmission_spec(void *, void *, void *, int);
void compute_dyno_curve();
void build_gear_chart(void *, void *, void *);

unsigned short compute_car_dyno_and_gears(void *spec, void *gear_chart, unsigned short *dyno)
{
    char trans[160];
    char engine[176];

    build_engine_curve(spec, engine, 0);
    build_transmission_spec(spec, trans, engine, 0);
    compute_dyno_curve(engine, dyno);
    build_gear_chart(trans, engine, gear_chart);
    return *dyno;
}
