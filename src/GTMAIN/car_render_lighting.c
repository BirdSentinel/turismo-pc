/* Resets the car render output's fixed lighting values before the cars are drawn. */
struct CarRenderOutput {
    char lead_padding[0x38e];
    short f38e;
    char after_light_slot_padding[4];
    int f394;
    short f398;
    short f39a;
};

void reset_car_render_lighting(struct CarRenderOutput *out)
{
    out->f38e = 6;
    out->f394 = 0x267fd3;
    out->f398 = 0x40;
    out->f39a = 0x40;
}
