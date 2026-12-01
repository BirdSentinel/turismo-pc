/* Japan's chase views: each one's offset from the car and its pitch, read by camera_update_chase. */
#include "vector_math.h"

Vec3i g_gtmain_chase_view_offsets[2] = { { 0, 0xcccc, 0 }, { 0, 0x1cccc, -0x6cccc } };
unsigned short g_gtmain_chase_view_pitches[2] = { 0, 0 };
