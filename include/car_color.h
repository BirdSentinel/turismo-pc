#ifndef CAR_COLOR_H
#define CAR_COLOR_H

/* A car's colour table: count, then that many pairs of a colour number and its code character. */
struct CarColor {
    unsigned char color;
    signed char code;
};
struct CarColorTable {
    unsigned char count;
    struct CarColor entries[1];
};

#endif
