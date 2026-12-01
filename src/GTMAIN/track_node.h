#ifndef GTMAIN_TRACK_NODE_H
#define GTMAIN_TRACK_NODE_H

/* The course's track nodes (its sectors), each linked to its previous and next node. */
struct TrackNode {
    unsigned short prev_index, next_index;
    struct TrackNode *prev, *next;
    int flags;
    int distance;                   /* along the lap, wrapping at TrackNodes.length */
    short scale_next, scale_here;   /* 1/4096 */
    int origin[3];
    short normal[3];
    short after_normal_gap[3];
    int center[3];
};

struct TrackNodes {
    int length;
    unsigned short count;
    unsigned short tex_entry_count;
    int tex_table;
    struct TrackNode *nodes[1];
};

int update_course_sector(int sector, int *pos);

#endif
