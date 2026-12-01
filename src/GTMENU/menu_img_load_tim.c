int menu_img_load();
void upload_tim_image();
int heap_free();

void menu_img_load_tim(int name, int clut_xy, int clut_wh, int pixel_xy, int pixel_wh, int pixels_first)
{
    int v1;
    int v2;
    int tim;

    v1 = pixel_wh;
    v2 = pixels_first;
    tim = menu_img_load(name);
    upload_tim_image(tim, clut_xy, clut_wh, pixel_xy, v1, v2);
    heap_free(tim);
}
