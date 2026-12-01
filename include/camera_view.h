#ifndef CAMERA_VIEW_H
#define CAMERA_VIEW_H

/* A camera: its screen window and view volume (scale is dist / (w / 2), 4.12 fixed point),
 * the slopes of its window edges and its light matrices, packed as the GTE loads them. */
typedef struct {
    short x0;
    short y0;
    short x1;
    short y1;
    short cx;
    short cy;
    short dist;
    short margin_x;
    short margin_y;
    short w;
    short h;
    short after_height_padding;
    int scale;
    int scale_sq;
    int scale_log2;
    short edge_left;
    short edge_top;
    short edge_right;
    short edge_bottom;
    short corners[8];
    short clip_left;
    short after_clip_left_gap[2];
    short clip_top;
    short clip_right;
    short after_clip_right_gap[2];
    short clip_bottom;
    int light_mat[5];
    int color_mat[5];
    short near_z;
    short far_z;
} CameraView;

/* The head of a render context: the camera it was set from, that camera's window centre
 * (16.16), position and matrices, and the model matrix of the object being drawn. */
typedef struct {
    CameraView *camera;
    short w;
    short h;
    short near_z;
    short far_z;
    unsigned char before_center_padding[12];
    int cx;
    int cy;
    short dist;
    unsigned char after_dist_padding[10];
    int cam_pos[3];
    unsigned char after_cam_pos_padding[8];
    int cam_mat[5];
    unsigned char after_cam_mat_padding[12];
    int mv_mat[5];
    int light_mat[5];
    int color_mat[5];
} RenderCtx;

#endif
