struct TimImg {
    int size;
    unsigned short x, y, w, h;
};
struct TimUploadTpageInfo {
    char pad[0x12];
    unsigned short tx : 4;
    unsigned short ty : 1;
    unsigned short abr : 2;
    unsigned short tp : 2;
    unsigned short tpage_reserved : 7;
    unsigned short u;
    unsigned short v;
};
void LoadImage(unsigned short *, void *);
void DrawSync(int);

char *tim_upload_pixels(struct TimUploadTpageInfo *a0, char *a1, int *a2)
{
    int tp;
    struct TimImg *img = (struct TimImg *)a1;
    unsigned short rect[4];
    switch (a2[1] & 7) {
    case 0: tp = 0; break;
    case 1: tp = 1; break;
    case 2: tp = 2; break;
    default: tp = 0; break;
    }
    rect[0] = img->x;
    rect[1] = img->y;
    rect[2] = img->w;
    rect[3] = img->h;
    LoadImage(rect, a1 + 12);
    DrawSync(0);
    a0->tx = img->x >> 6;
    a0->ty = img->y >> 8;
    a0->tp = tp;
    a0->u = (img->x & 0x3f) << (2 - tp);
    a0->v = img->y;
    return a1 + img->size;
}
