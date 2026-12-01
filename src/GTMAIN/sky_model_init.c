extern int tex_slot_clut_ptr(int);
extern int tex_slot_tpage_ptr(int);
extern int tex_slot_u(int);
extern int tex_slot_v(int);

typedef union {
    struct {
        unsigned int coords : 16;
        unsigned int pageBase : 5;
        unsigned int blendMode : 2;
        unsigned int depth : 2;
    } bits;
    struct {
        unsigned char u, v;
        unsigned short tpage;
    } uv;
} TexturePageUV;

typedef struct {
    unsigned int header[5];
    unsigned char u0, v0;
    unsigned short clut;
    unsigned int rgb1;
    unsigned int xy1;
    TexturePageUV uv1;
    unsigned int rgb2;
    unsigned int xy2;
    unsigned char u2, v2;
    unsigned short third_vertex_uv_padding;
    unsigned int rgb3;
    unsigned int xy3;
    unsigned char u3, v3;
    unsigned short fourth_vertex_uv_padding;
} ShadedFace;

static ShadedFace *bind_sky_shaded_textures(int *textures, ShadedFace *face, int count, int sides)
{
    int i;
    for (i = 0; i < count; i++) {
        unsigned int offset = face->clut * sizeof(*textures);
        int *texture = (int *)(offset + (unsigned int)textures);
        unsigned short *clut = (unsigned short *)tex_slot_clut_ptr(*texture);
        unsigned short *page = (unsigned short *)tex_slot_tpage_ptr(*texture);
        int u = tex_slot_u(*texture);
        int v = tex_slot_v(*texture);

        face->clut = *clut;
        face->uv1.bits.pageBase = *page;
        face->uv1.bits.depth = *page >> 7;
        face->u0 += u;
        face->v0 += v;
        face->uv1.uv.u += u;
        face->uv1.uv.v += v;
        face->u2 += u;
        face->v2 += v;
        if (sides == 4) {
            face->u3 += u;
            face->v3 += v;
        }
        if (sides == 3)
            face = (ShadedFace *)((char *)face + 40);
        else
            face = (ShadedFace *)((char *)face + 48);
    }
    return face;
}

#include "sky_model.h"

SkyModel *g_gtmain_active_sky_model = 0;
extern void crt_strlcpy(int, int, int);
extern int tex_table_find(char *);
extern unsigned char *bind_sky_flat_textures(int *, unsigned char *, int, int);

void init_sky_model(SkyModel *data)
{
    int textures[256];
    char name[17];
    unsigned char *base = (unsigned char *)(data + 1);
    unsigned char *face;
    int prefix, size, count, i;

    g_gtmain_active_sky_model = data;
    data->verts = (SVECTOR *)base;
    base = (unsigned char *)(data->verts + data->num_verts);
    data->lists[0] = base;
    {
        int s = 0;
        s += data->num_f3 * 28;
        s += data->num_f4 * 32;
        s += data->num_g3 * 36;
        s += data->num_g4 * 44;
        prefix = s;
        s += data->num_ft3 * 40;
        s += data->num_ft4 * 48;
        s += data->num_gt3 * 48;
        s += data->num_gt4 * 60;
        size = s;
    }
    base += size;
    data->lists[1] = base;
    base += size;
    count = *(int *)base;
    base += 4;
    for (i = 0; i < count; i++) {
        name[16] = '\0';
        crt_strlcpy((int)name, (int)base, 16);
        base += 16;
        textures[i] = tex_table_find(name);
    }
    for (i = 0; i < 2; i++) {
        face = bind_sky_flat_textures(textures, prefix + data->lists[i], data->num_ft3, 3);
        face = bind_sky_flat_textures(textures, face, data->num_ft4, 4);
        face = bind_sky_shaded_textures(textures, face, data->num_gt3, 3);
        bind_sky_shaded_textures(textures, face, data->num_gt4, 4);
    }
}
