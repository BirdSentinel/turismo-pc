#ifndef RACE_LABELS_H
#define RACE_LABELS_H

/* One entry of the race label tables: screen x, text width, text. */
struct RaceResultLabel {
    short x, width;
    const char *text;
};

#endif
