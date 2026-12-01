#ifndef GTMAIN_ANGLE_DELTA_H
#define GTMAIN_ANGLE_DELTA_H

/* One turn is 4096 units; the signed difference is in [-2048, 2048). */
int angle_delta(int angle, int reference);

#endif
