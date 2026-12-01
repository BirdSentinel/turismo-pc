#ifndef GTMAIN_TUNE_PART_LIST_H
#define GTMAIN_TUNE_PART_LIST_H

#include "dyno_format.h"

/* The part list screen's use of the shared screen work area: the dyno chart
 * of the car as it is and of the car with each listed part fitted. */
struct TunePartList {
    short pending;              /* next part to measure; -1 when all are */
    short count;
    char measured[8];           /* part gets its own curve */
    struct DynoData dyno;
    char after_dyno_gap[60];
    struct DynoCurve part_curve[8];
    char part_engine[8][60];
    struct DynoCurve base_curve;
    char base_engine[60];
};

#endif
