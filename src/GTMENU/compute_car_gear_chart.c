/* A car's gear chart from its spec. */
void build_engine_curve(void *, void *, int);
void build_transmission_spec(void *, void *, void *, int);
void build_gear_chart(void *, void *, void *);

static void compute_car_gear_chart(void *spec, void *gear_chart)
{
    char trans[160];
    char engine[176];

    build_engine_curve(spec, engine, 0);
    build_transmission_spec(spec, trans, engine, 0);
    build_gear_chart(trans, engine, gear_chart);
}
