#ifndef GTMAIN_CAR_POSE_H
#define GTMAIN_CAR_POSE_H

/* A body's pose as the physics keeps it and as the renderer draws it. */
#include "vector_math.h"

/* Physics coordinates put height in the third component; v holds three 4.12 axes. */
typedef struct {
    Vec3i pos;
    SVECTOR v[3];
} PhysicsPose;

/* Render coordinates: position scaled by 16, height second; m is a 4.12 rotation and rot its angles. */
typedef struct {
    Vec3i pos;
    SVECTOR rot;
    short m[3][3];
} RenderPose;

void physics_to_render_pose(RenderPose *pose, PhysicsPose *phys);
void transform_init(RenderPose *pose);

#endif
