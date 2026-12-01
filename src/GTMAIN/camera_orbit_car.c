#include "vector_math.h"

int camera_set_projection(int, int);

/* Camera mode 2: circles the followed car, turning 16 angle units a frame. */
void camera_orbit_car(char *cam)
{
    char *car;
    unsigned short yaw;
    unsigned short track_pos;
    short *mat;
    int offset[3];

    car = *(char **)(cam + 0xb4);
    yaw = *(unsigned short *)(cam + 0x108);
    track_pos = *(unsigned short *)(car + 0x14);
    *(short *)(cam + 0x108) = yaw + 16;
    *(short *)(cam + 0x10a) = -64;
    *(int *)(cam + 0x10c) = -0x58000;
    *(int *)(cam + 0x110) = 214;
    *(short *)(cam + 0xf4) = track_pos;
    camera_set_projection((int)cam, 214);
    mat = (short *)(cam + 0x8c);
    offset[0] = 0;
    offset[1] = 0x10000;
    offset[2] = *(int *)(cam + 0x10c);
    rotation_from_yxz(mat, *(short *)(cam + 0x108), *(short *)(cam + 0x10a), 0);
    rotate_vector_long(offset, mat, offset);
    *(int *)(cam + 0x78) = *(int *)(car + 0x8b4) + offset[0];
    *(int *)(cam + 0x7c) = *(int *)(car + 0x8b8) + offset[1];
    *(int *)(cam + 0x80) = *(int *)(car + 0x8bc) + offset[2];
}
