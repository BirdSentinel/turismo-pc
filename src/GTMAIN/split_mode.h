#ifndef SPLIT_MODE_H
#define SPLIT_MODE_H

/* Split mode: how a race shows the players' cameras. */
#define SPLIT_NONE   0 /* one camera view */
#define SPLIT_HALVES 1 /* two half-height views */
#define SPLIT_SHARED 2 /* one full-height view for both players */

void update_split_mode(void);

#endif
