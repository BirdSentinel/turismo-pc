/* Car-info screen: set the box the car model is drawn in. */
struct CarPreviewViewportRect {
    unsigned short x;
    unsigned short y;
    unsigned short w;
    unsigned short h;
} __attribute__((aligned(4)));
extern struct CarPreviewViewportRect g_gtmenu_carinfo_model_rect;

void set_car_model_rect(int *box)
{
    int v1;
    int v2;

    v1 = box[0];
    v2 = box[1];
    *(int *)&g_gtmenu_carinfo_model_rect = v1;
    *((int *)&g_gtmenu_carinfo_model_rect + 1) = v2;
}
