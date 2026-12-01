void draw_license_title(int);
void draw_license_examination(int);
int draw_license_header_bars(int);

static void draw_license_banner_jp(int ot)
{
    draw_license_title(ot);
    draw_license_examination(ot);
    draw_license_header_bars(ot);
}
