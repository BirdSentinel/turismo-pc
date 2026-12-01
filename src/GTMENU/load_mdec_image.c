typedef struct {
    short x;
    short y;
    short w;
    short h;
} MdecVramRect;

void *menu_img_load(void *);
void mdec_in_done_cb(void);
void mdec_vlc_decode(void *, void *);
void heap_free(void *);
void *heap_alloc(int);
void DecDCTReset(int);
int DecDCTBufSize(void *);
void DecDCTin(void *, int);
void DecDCTout(void *, int);
void DecDCToutSync(int);
void DecDCTinCallback(void (*)(void));
void DrawSync(int);
void LoadImage(MdecVramRect *, void *);

int load_mdec_image(void *a0, MdecVramRect *a1)
{
    MdecVramRect r1;
    MdecVramRect r2;
    void *file_buf;
    void *vlc_buf;
    unsigned char *img_buf;
    int img_words;
    int end_x;
    unsigned char *p;

    r2.x = a1->x;
    r2.y = a1->y;
    r2.w = 16;
    r2.h = a1->h;
    r1 = r2;
    if (a1->w < 16) {
        a1->w = 16;
        r1.w = 16;
    }
    if (a1->h < 256) {
        a1->h = 256;
        r1.h = 256;
    }
    file_buf = menu_img_load(a0);
    if (file_buf == 0) {
        return 1;
    }
    vlc_buf = heap_alloc(DecDCTBufSize(file_buf) * 4 + 256);
    if (vlc_buf == 0) {
        heap_free(file_buf);
        return 2;
    }
    img_words = (a1->w * a1->h) / 2;
    img_buf = (unsigned char *)heap_alloc(img_words * 4);
    if (img_buf == 0) {
        heap_free(vlc_buf);
        heap_free(file_buf);
        return 3;
    }
    __asm__ volatile (
        ".set noreorder\n\t"
        "lui $4, %%hi(mdec_in_done_cb)\n\t"
        "jal DecDCTinCallback\n\t"
        "addiu $4, $4, %%lo(mdec_in_done_cb)\n\t"
        ".set reorder"
        : : : "$2", "$3", "$4", "$5", "$6", "$7", "$8", "$9", "$10", "$11", "$12", "$13", "$14", "$15", "$24", "$25", "$31", "memory"
    );
    mdec_vlc_decode(file_buf, vlc_buf);
    DecDCTReset(1);
    DecDCTin(vlc_buf, 0);
    heap_free(file_buf);
    DecDCTout(img_buf, img_words);
    DecDCToutSync(0);
    end_x = a1->x + a1->w;
    p = img_buf;
    while (r1.x < end_x) {
        LoadImage(&r1, p);
        r1.x += 16;
        p += a1->h * 32;
    }
    DrawSync(0);
    heap_free(img_buf);
    heap_free(vlc_buf);
    return 0;
}
