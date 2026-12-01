/* Splits the sky backdrop's screen box by a line: which corners lie on its positive side,
   and where the line cuts each edge it crosses. */

/* The box's corners, 0 (x0,y0), 1 (x1,y0), 2 (x0,y1) and 3 (x1,y1), measured for the line test,
   and the screen points draw_sky_backdrop builds its polygons from: the four corners, then
   the cuts on edges 0-2, 0-1, 1-3 and 2-3. */
typedef struct {
    short x0;
    short y0;
    short x1;
    short y1;
    short vert[8][2];
} ClipQuad;

typedef struct {
    short x;
    short y;
    char before_size_padding[14];
    short w;
    short h;
    char before_quad_padding[14];
    ClipQuad quad;
} ClipBox;

/* The line nx * x + ny * y (1.0 = 4096) + d = 0. */
typedef struct {
    short nx;
    short ny;
    short d;
} Plane2D;

/* Returns the corners on the line's positive side, one bit each; a cut point is written for
   each edge whose two corners lie on opposite sides. */
int clip_box_plane_2d(ClipBox *box, Plane2D *pl)
{
    ClipQuad *quad = &box->quad;
    int nx = pl->nx;
    short px0 = (nx * quad->x0) >> 12;
    short px1 = (nx * quad->x1) >> 12;
    int ny = pl->ny;
    short py1 = (ny * quad->y1) >> 12;
    short py0 = (ny * quad->y0) >> 12;
    int mask = 0;
    short d0, d1, d2, d3;
    short d = pl->d;

    d0 = d + (short)(px0 + py0);
    if (d0 >= 0) {
        mask |= 0x01;
        mask ^= 0x30;
    }
    d1 = d + (short)(px1 + py0);
    if (d1 >= 0) {
        mask |= 0x02;
        mask ^= 0x60;
    }
    d2 = d + (short)(px0 + py1);
    if (d2 >= 0) {
        mask |= 0x04;
        mask ^= 0x90;
    }
    d3 = d + (short)(px1 + py1);
    if (d3 >= 0) {
        mask |= 0x08;
        mask ^= 0xc0;
    }
    if (mask & 0x10) {
        quad->vert[4][1] = box->y - (box->h * d0) / (d2 - d0);
    }
    if (mask & 0x20) {
        quad->vert[5][0] = box->x - (box->w * d0) / (d1 - d0);
    }
    if (mask & 0x40) {
        quad->vert[6][1] = box->y - (box->h * d1) / (d3 - d1);
    }
    if (mask & 0x80) {
        quad->vert[7][0] = box->x - (box->w * d2) / (d3 - d2);
    }
    return mask & 0xf;
}
