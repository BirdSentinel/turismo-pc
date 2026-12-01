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
    unsigned int xy1;
    TexturePageUV uv1;
    unsigned int xy2;
    unsigned char u2, v2;
    unsigned short third_uv_padding;
    unsigned int xy3;
    unsigned char u3, v3;
    unsigned short fourth_uv_padding;
} TexturedFace;

TexturedFace *bind_sky_flat_textures(int *textures, TexturedFace *face, int count, int sides)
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
            face = (TexturedFace *)((char *)face + 40);
        else
            face++;
    }
    return face;
}
