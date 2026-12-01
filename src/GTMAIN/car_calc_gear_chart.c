/* Builds a car spec's engine and gearbox and its gear chart into chart. */
void engine_build_torque_curve(void *, void *, int);
void car_build_transmission(void *, void *, void *, int);
void build_gear_chart(void *, void *, void *);

void car_calc_gear_chart(void *spec, void *chart)
{
    char trans[160];
    char engine[176];

    engine_build_torque_curve(spec, engine, 0);
    car_build_transmission(spec, trans, engine, 0);
    build_gear_chart(trans, engine, chart);
}
