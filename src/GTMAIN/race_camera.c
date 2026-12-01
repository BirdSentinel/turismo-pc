/* Race camera: per-frame update. In a replay the d-pad switches between course and car
   cameras; the camera's movement since the last frame gives its speed. */

#include "race_camera.h"
#include "camera_setup.h"
#include "vector_math.h"

extern int replay_mode;
extern char g_gtmain_camera_view_basis[];
void camera_update_course(RaceCamera *cam);
void camera_update_car(char *);

/* RaceCamera.prev_t as one record */
typedef struct CameraTrans {
    int word[5];
} CameraTrans;

#ifdef VERSION_EU
#define CAM_SPEED_LIMIT 13926
#else
#define CAM_SPEED_LIMIT 11605
#endif

void camera_update(RaceCamera *cam)
{
    int shift;
    int len;

    if (replay_mode == 1 && (cam->pad->raw.trig & 0xf000) != 0) {
        switch (cam->mode) {
        case CAMERA_MODE_COURSE:
            if (cam->hide_hud != 0) {
                cam->hide_hud = 0;
            } else {
                cam->mode = CAMERA_MODE_CAR;
            }
            break;
        case CAMERA_MODE_CAR:
            cam->hide_hud = 1;
            cam->mode = CAMERA_MODE_COURSE;
            break;
        }
    }
    cam->prev_pos = cam->pos;
    cam->in_car = 0;
    cam->look_back = 0;
    switch (cam->mode) {
    case CAMERA_MODE_COURSE:
        camera_update_course(cam);
        break;
    case CAMERA_MODE_CAR:
        camera_update_car((char *)cam);
        break;
    case CAMERA_MODE_NONE:
    default:
        break;
    }
    camera_build_view_rotation(cam, g_gtmain_camera_view_basis);
    vector_subtract(&cam->delta_pos.x, &cam->pos.x, &cam->prev_pos.x);
    shift = vector_scale_to_short(&cam->move_dir, &cam->delta_pos.x);
    len = short_vector_normalize(&cam->move_dir, &cam->move_dir);
    if (shift >= 0) {
        len <<= shift;
    } else {
        len >>= shift;
    }
    len >>= 4;
    if (len < CAM_SPEED_LIMIT) {
        cam->speed = len;
    } else {
        cam->speed = 0;
    }
    *(CameraTrans *)cam->prev_t = *(CameraTrans *)cam->mat.t;
}
