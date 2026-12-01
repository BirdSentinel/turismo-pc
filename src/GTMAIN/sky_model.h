#ifndef SKY_MODEL_H
#define SKY_MODEL_H

#include <sys/types.h>
#include <libgte.h>

/* @(#)GT-SKY header. The loader sets the vertex and polygon-list pointers. */
typedef struct {
    char magic[12];
    unsigned int after_magic_gap;
    unsigned int fill_colors[2]; /* Packed GPU RGB and command words. */
    SVECTOR *verts;
    unsigned char *lists[2];
    int num_verts;
    unsigned short num_f3;
    unsigned short num_f4;
    unsigned short num_g3;
    unsigned short num_g4;
    unsigned short num_ft3;
    unsigned short num_ft4;
    unsigned short num_gt3;
    unsigned short num_gt4;
} SkyModel;

extern SkyModel *g_gtmain_active_sky_model;

#endif
