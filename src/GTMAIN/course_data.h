#ifndef GTMAIN_COURSE_DATA_H
#define GTMAIN_COURSE_DATA_H

/* The header of the loaded course.file data; course_set_pointers points its
   section fields at the sections that follow it. */
typedef struct {
    char lead_padding[0x10];
    struct TrackNodes *nodes;
    struct ModelTable *models;
    struct CameraEventList *camera_events;
    int gap_point_count;
    int gap_points[8];      /* lap distances; the lap line is point gap_point_count */
    int grid_origin[3];
    short grid_angle;       /* 4096 to a turn */
    short grid_angle_padding;
    int grid_pos[16][3];    /* one per grid slot */
    void *objects[33];      /* the last is always drawn, the others by mask bit */
} CourseData;

extern CourseData *g_gtmain_course_data_ptr;

#endif
