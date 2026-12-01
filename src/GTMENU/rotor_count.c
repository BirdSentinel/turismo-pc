/* Rotor count of a car from the first four letters of its code; 0 for a piston engine. */
#include "rotary_car.h"

extern RotaryCar g_gtmenu_rotary_car_table[];
void crt_strcpy(char *, char *);
int strcmp(char *, char *);

int rotor_count(char *a0)
{
    char buf[8];
    int ret;
    RotaryCar *e;

    ret = 0;
    e = g_gtmenu_rotary_car_table;
    if (a0 == 0) {
        return 0;
    }
    crt_strcpy(buf, a0);
    buf[4] = 0;
    while (e->code != 0 && ret == 0) {
        if (strcmp(buf, e->code) == 0) {
            ret = e->rotors;
        }
        e++;
    }
    return ret;
}

const char g_f67c_car_10[8] = "a-a7";
const char g_f67c_car_9[8] = "afn7";
const char g_f67c_car_8[8] = "afc7";
const char g_f67c_car_7[8] = "afr7";
const char g_f67c_car_6[8] = "afa7";
const char g_f67c_car_5[8] = "afx7";
const char g_f67c_car_4[8] = "afb7";
const char g_f67c_car_3[8] = "afd7";
const char g_f67c_car_2[8] = "afo7";
const char g_f67c_car_1[8] = "acoe";
const char g_f67c_car_0[8] = "acos";
