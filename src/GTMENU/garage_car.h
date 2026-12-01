#ifndef GTMENU_GARAGE_CAR_H
#define GTMENU_GARAGE_CAR_H

/* One 0x60-byte car of the player's garage. code holds the car database
 * index in its low 12 bits and the colour above them. Each part field holds
 * the installed part's id plus one, or 0 when none of that PartType is fitted. */
typedef struct {
    unsigned short code;
    short chassis;
    unsigned short engine_balance;
    unsigned short brakes;
    unsigned short brake_controller;
    unsigned short clutch;
    unsigned short torque_curve_part;
    unsigned short rom_tuning;
    unsigned short displacement_increase;
    unsigned short flywheel;
    unsigned short transmission;
    unsigned short intercooler;
    unsigned short weight_reduction;
    unsigned short muffler;
    unsigned short na_tuning;
    unsigned short port_polish;
    unsigned short drive_shaft;
    unsigned short racing_modification;
    unsigned short front_stabilizer;
    unsigned short rear_stabilizer;
    unsigned short suspension;
    unsigned short tires;
    unsigned short turbine;
    char pad2e[0x2c];
    unsigned short dirt;
    char pad5c[4];
} GarageCar;

#endif
