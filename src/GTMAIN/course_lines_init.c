#include "gt_phys_math.h"

extern short gt_sin_tbl[];
extern short gt_cos_tbl[];
int update_course_sector(int, int *);
int atan2_long(int, int);

typedef struct {
    int type;
    int x;
    int z;
    int pad0c[3];
    int radius;
    int pad1c[2];
    int angle;
} CourseSeg;

static int course_line_walk_sector(CourseSeg *segs, int idx, int sector)
{
    int pos[3];
    int i, steps, t;
    int prev;

    prev = idx - 1;
    if (segs[prev].type == 0) {
        int x0 = segs[prev].x;
        int z0 = segs[prev].z;
        int x1 = segs[idx].x;
        int z1 = segs[idx].z;
        int dx = x0 - x1;
        int dz = z0 - z1;
        int min_d, dist;

        if (dx < 0) dx = -dx;
        if (dz < 0) dz = -dz;
        min_d = dx;
        if (dz < min_d) min_d = dz;
        dist = dx + dz - (min_d >> 1);
        steps = dist / 0x14000;
        if (steps == 0) steps = 1;
        for (i = 1; i <= steps; i++) {
            int px, pz;
            t = (i << 12) / steps;
            px = x0 + ({ long long _p = (long long)(int)(t) * (int)(x1 - x0); if (_p < 0) _p += 4095; (int)(_p >> 12); });
            pz = z0 + ({ long long _p = (long long)(int)(t) * (int)(z1 - z0); if (_p < 0) _p += 4095; (int)(_p >> 12); });
            pos[0] = px << 4;
            pos[1] = 0;
            pos[2] = pz << 4;
            sector = update_course_sector(sector, pos);
        }
    } else {
        int ang = segs[prev].angle & 0xfff;
        int radius = segs[prev].radius;
        int c = gt_cos_tbl[ang];
        int s = -gt_sin_tbl[ang];
        int x0 = segs[prev].x;
        int z0 = segs[prev].z;
        int x1 = segs[idx].x;
        int z1 = segs[idx].z;
        int cx, cz, a0, a1;

        cx = x0 - ({ long long _p = (long long)(int)(c) * (int)(radius); if (_p < 0) _p += 4095; (int)(_p >> 12); });
        cz = z0 + ({ long long _p = (long long)(int)(s) * (int)(radius); if (_p < 0) _p += 4095; (int)(_p >> 12); });
        a0 = atan2_long(cx - x0, z0 - cz);
        a1 = atan2_long(cx - x1, z1 - cz);
        if (radius > 0) {
            if (a1 < a0) a1 += 4096;
            steps = a1 - a0;
        } else {
            radius = -radius;
            if (a0 < a1) a0 += 4096;
            steps = a0 - a1;
        }
        steps /= 170;
        if (steps == 0) steps = 1;
        for (i = 1; i <= steps; i++) {
            int a, px, pz;
            t = (i << 12) / steps;
            a = ((4096 - t) * a0) / 4096 + (t * a1) / 4096;
            px = cx - FMUL(gt_sin_tbl[a & 0xfff], radius);
            pz = cz + FMUL(gt_cos_tbl[a & 0xfff], radius);
            pos[0] = px << 4;
            pos[1] = 0;
            pos[2] = pz << 4;
            sector = update_course_sector(sector, pos);
        }
    }
    return sector;
}

int probe_course_surface(int, int, int, unsigned int *);

struct SurfaceQuery {
    union {
        unsigned int word;
        unsigned char bytes[4];
    } surface;
    unsigned short sector;
    int pos[3];
    int height;
};

void query_course_surface(struct SurfaceQuery *query);

static int course_line_probe_surface(int *out_y, int *out_rx, int *out_rz, int *out_flag, int x, int z, int angle, unsigned int sector)
{
    struct SurfaceQuery query;
    unsigned int hint;
    int s, c, y, flag;
    int h0, h1, h2, h3;

    s = FMUL32(gt_sin_tbl[angle & 0xfff], 2048);
    c = FMUL32(gt_cos_tbl[angle & 0xfff], 2048);
    query.pos[0] = x << 4;
    query.pos[1] = 0x640000;
    query.pos[2] = z << 4;
    hint = sector;
    query.sector = hint;
    query_course_surface(&query);
    if (query.height != 0x7fffffff) {
        y = query.height >> 4;
        flag = query.surface.bytes[2] & 2;
    } else {
        y = 0x7fffffff;
        flag = 0;
    }
    *out_flag = flag;
    h0 = probe_course_surface(x - s, z + c, 0x64000, &hint);
    h1 = probe_course_surface(x + s, z - c, 0x64000, &hint);
    h2 = probe_course_surface(x - c, z - s, 0x64000, &hint);
    h3 = probe_course_surface(x + c, z + s, 0x64000, &hint);
    if (y == 0x7fffffff) {
        return 1;
    }
    if (h0 == 0x7fffffff && h1 == h0) {
        return 1;
    }
    if (h2 == 0x7fffffff && h3 == h2) {
        return 1;
    }
    *out_y = y;
    if (h0 == 0x7fffffff) {
        *out_rx = atan2_long(y - h1, 2048);
    } else if (h1 == 0x7fffffff) {
        *out_rx = atan2_long(h0 - y, 2048);
    } else {
        *out_rx = atan2_long(h0 - h1, 4096);
    }
    if (h2 == 0x7fffffff) {
        *out_rz = atan2_long(y - h3, 2048);
    } else if (h3 == 0x7fffffff) {
        *out_rz = atan2_long(h2 - y, 2048);
    } else {
        *out_rz = atan2_long(h2 - h3, 4096);
    }
    return 0;
}

typedef struct {
    int f00;
    int x;
    int z;
    int y;
    int f10;
    int dist;
    int f18;
    int rx;
    int rz;
    int angle;
} CourseLineSegment;

typedef struct {
    int count;
    CourseLineSegment segs[1];
} CourseLineHeader;

typedef struct {
    int flag;
    int pad;
    CourseLineHeader *lines[8];
} CourseLineTbl;

extern int *g_gtmain_track_nodes_ptr;
extern CourseLineTbl *g_gtmain_course_line_tbl_ptr;

int grid_course_sector(void);
int course_distance(int, int *);
static int course_line_probe_surface(int *, int *, int *, int *, int, int, int, unsigned int);

void course_lines_init(CourseLineTbl *tbl)
{
    int track_len = *g_gtmain_track_nodes_ptr;
    int half_len;
    int i, j;

    g_gtmain_course_line_tbl_ptr = tbl;
    half_len = track_len / 2;

    for (i = 0; i < 7; i++) {
        CourseLineHeader *line;
        CourseLineSegment *segs;
        int count;
        int sector;

        j = (int)g_gtmain_course_line_tbl_ptr->lines[i];
        if (j == 0) {
            continue;
        }
        if (g_gtmain_course_line_tbl_ptr->flag > 0) {
            g_gtmain_course_line_tbl_ptr->lines[i] = (CourseLineHeader *)(j + (int)g_gtmain_course_line_tbl_ptr);
        }
        line = g_gtmain_course_line_tbl_ptr->lines[i];
        count = line->count;
        segs = line->segs;
        sector = grid_course_sector();
        for (j = 0; j < count; j++) {
            int pos[4];
            int y, rx, rz, flag;

            pos[0] = segs[j].x << 4;
            pos[1] = 0;
            pos[2] = segs[j].z << 4;
            if (j == 0) {
                sector = update_course_sector(sector, pos);
            } else {
                sector = course_line_walk_sector(segs, j, sector);
            }
            segs[j].dist = course_distance(sector, pos);
            if (course_line_probe_surface(&y, &rx, &rz, &flag, segs[j].x, segs[j].z, segs[j].angle, sector) != 0) {
                segs[j].y = 0;
                segs[j].rx = 0;
                segs[j].rz = 0;
            } else {
                segs[j].y = y;
                segs[j].rx = rx;
                segs[j].rz = rz;
            }
            if (i == 4 && segs[j].dist < half_len) {
                segs[j].dist += track_len;
            }
        }
    }

    if (g_gtmain_course_line_tbl_ptr->flag > 0) {
        g_gtmain_course_line_tbl_ptr->flag = -g_gtmain_course_line_tbl_ptr->flag;
    }
}
