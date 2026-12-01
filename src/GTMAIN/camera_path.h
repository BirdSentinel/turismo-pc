#ifndef GTMAIN_CAMERA_PATH_H
#define GTMAIN_CAMERA_PATH_H

/* Course camera paths with relative weights for the interpolation intervals. */

#include "vector_math.h"

enum CameraPathType {
    CAMERA_PATH_LINEAR,
    CAMERA_PATH_SPLINE
};

typedef struct CameraPath {
    unsigned short type;
    unsigned short count;
} CameraPath;

typedef struct LineSeg {
    int weight;
    Vec3i pos;
} LineSeg;

typedef struct LinePath {
    CameraPath path;
    LineSeg segs[1];
} LinePath;

/* Q24 scale; coefficients are in cubic, quadratic, linear order. */
typedef struct SplineSeg {
    int weight;
    Vec3i pos;
    unsigned int scale;
    int cx[3];
    int cy[3];
    int cz[3];
} SplineSeg;

typedef struct SplinePath {
    CameraPath path;
    SplineSeg segs[1];
} SplinePath;

/* Q12 fraction of the current camera event's course distance interval. */
extern int g_gtmain_camera_event_frac_q12;

void camera_path_linear(LinePath *path, Vec3i *out);
void camera_path_spline(SplinePath *path, Vec3i *out);
void camera_sample_path(Vec3i *out, CameraPath *path);

#endif
