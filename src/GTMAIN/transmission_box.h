#ifndef GTMAIN_TRANSMISSION_BOX_H
#define GTMAIN_TRANSMISSION_BOX_H

/* Box coordinates are x0, y0, x1, y1. */
void draw_transmission_box(unsigned int *ot, unsigned int color, const char *label,
                           const short box[4], int x);

#endif
