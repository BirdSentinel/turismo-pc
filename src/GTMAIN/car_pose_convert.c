/* Converts a physics pose to the renderer's coordinates and rotation matrix. */
#include "car_pose.h"

void physics_to_render_pose(RenderPose *pose, PhysicsPose *phys)
{
    int a, b, c;

    a = phys->pos.x;
    b = phys->pos.z;
    c = phys->pos.y;
    pose->pos.x = a << 4;
    pose->pos.y = b << 4;
    pose->pos.z = c << 4;
    a = phys->v[1].vx;
    b = phys->v[1].vz;
    c = phys->v[1].vy;
    pose->m[0][0] = a;
    pose->m[1][0] = b;
    pose->m[2][0] = c;
    a = phys->v[2].vx;
    b = phys->v[2].vz;
    c = phys->v[2].vy;
    pose->m[0][1] = a;
    pose->m[1][1] = b;
    pose->m[2][1] = c;
    a = phys->v[0].vx;
    b = phys->v[0].vz;
    c = phys->v[0].vy;
    pose->m[0][2] = a;
    pose->m[1][2] = b;
    pose->m[2][2] = c;
}
