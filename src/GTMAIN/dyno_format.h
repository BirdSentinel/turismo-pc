#ifndef GTMAIN_DYNO_FORMAT_H
#define GTMAIN_DYNO_FORMAT_H

/* Power and torque curve of one engine setup, as the dyno chart draws it. */
struct DynoCurve {
    unsigned short peak_power;
    unsigned short peak_power_rpm;
    unsigned short peak_torque;
    unsigned short peak_torque_rpm;
    unsigned short after_peak_torque_rpm_reserved;
    unsigned short n_points;
    unsigned short rpm[16];
    unsigned short power[16];
    unsigned short torque[16];
};

/* A curve with the chart's axis maxima, which cover every curve compared. */
struct DynoData {
    int max_rpm;
    unsigned short max_power;
    unsigned short max_torque;
    struct DynoCurve curve;
};

extern const char dyno_decimal_format[4];
#endif
