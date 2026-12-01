#ifndef GTMAIN_VECTOR_MATH_H
#define GTMAIN_VECTOR_MATH_H

#include <sys/types.h>
#include <libgte.h>

typedef struct Vec3i {
    int x, y, z;
} Vec3i;

/* Angles wrap at 4096 units per turn; frac has 12 fractional bits. */
void angles_lerp(SVECTOR *out, const SVECTOR *from, const SVECTOR *to, int frac);
void rotation_from_yxz(short *out, int yaw, int pitch, int roll);
void rotation_from_direction(MATRIX *out, long *dir);
void rotate_vector_long(int *out, const short *rotation, const int *in);
int *vector_subtract(int *out, int *a, int *b);
int vector_scale_to_short(SVECTOR *out, const int *in);
int short_vector_normalize(SVECTOR *out, SVECTOR *in);

#endif
