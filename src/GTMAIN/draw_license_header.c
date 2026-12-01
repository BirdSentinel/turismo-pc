struct LicenseHeaderRect {
    short left, top, right, bottom;
} __attribute__((aligned(4)));
static inline struct LicenseHeaderRect make_rect(short left, short top, short right, short bottom)
{
    struct LicenseHeaderRect r;
    r.left = left;
    r.top = top;
    r.right = right;
    r.bottom = bottom;
    return r;
}
extern char g_gtmain_jp_license_exam_label[];
void *draw_rect_poly(unsigned int *, unsigned int *, unsigned int);
int menu_gray_color(int);
void font_set_tint(int);
void font_set_face(int);
void font_set_mode(int);
void font_print_string(void *, int, int, char *);

void draw_license_header(void *a0, int a1, int a2, int a3)
{
    struct LicenseHeaderRect r;
    r = make_rect(a1, a2 + 41, a1 + 319, a2 + 41);
    draw_rect_poly((unsigned int *)a0, (unsigned int *)&r, a3 & 0xff);
    font_set_tint(menu_gray_color(a3 >> 1));
    font_set_face(1);
    font_set_mode(0);
    font_print_string(a0, a1 + 160, a2 + 32, g_gtmain_jp_license_exam_label);
}
