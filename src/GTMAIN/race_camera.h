/* The race camera record and the course's camera events that place it. */

#ifndef GTMAIN_RACE_CAMERA_H
#define GTMAIN_RACE_CAMERA_H

#include <sys/types.h>
#include <libgte.h>
#include "camera_path.h"
#include "car_physics.h"
#include "player_pad.h"

/* RaceCamera.mode */
enum CameraMode {
    CAMERA_MODE_NONE,
    CAMERA_MODE_COURSE, /* placed by the course's camera events */
    CAMERA_MODE_CAR     /* placed relative to the followed car */
};

/* A race camera: where it looks from and the car it follows. */
typedef struct RaceCamera {
    unsigned char lead_state_padding[0x78];
    Vec3i pos;
    unsigned char after_pos_gap[8];
    MATRIX mat;
    unsigned char padac[8];
    CarSlot *car;
    PlayerPad *pad;
    int prev_t[5]; /* mat.t and the 8 bytes after it, as of the previous update */
    Vec3i prev_pos;
    Vec3i delta_pos;
    SVECTOR move_dir;
    int speed;
    short track_pos;
    short mode;
    short hide_hud;
    unsigned char padfa[3];
    signed char car_mode; /* 1 during the start countdown, 2 orbiting the car */
    char in_car;
    char look_back;
    unsigned char after_look_back_padding[2];
    short chase_view;     /* the chase view the pad selects; 0 is from the car */
    short chase_view_cur; /* the chase view shown, stepping toward chase_view */
    short proj_dist;      /* camera_set_projection's distance */
    unsigned char tail_reserved[0x114 - 0x108];
} RaceCamera;

/* CameraEvent.type: how the course camera is placed while the event is current. */
enum CameraEventType {
    CAMERA_EVENT_PATH,
    CAMERA_EVENT_FIXED,
    CAMERA_EVENT_PRESET,
    CAMERA_EVENT_ZOOM
};

/* A course camera event, current for laps lap_min..lap_max while the car's
   course distance lies in [start, end); the type's parameters follow it. */
typedef struct CameraEvent {
    unsigned short type;
    unsigned short lap_min;
    unsigned short lap_max;
    unsigned short sector;
    int start;
    int end;
} CameraEvent;

extern CameraEvent *camera_event;

RaceCamera *camera_leading_car_preview(void);
void camera_update_start_intro(RaceCamera *cam);
void camera_update_chase(RaceCamera *cam);

#endif
