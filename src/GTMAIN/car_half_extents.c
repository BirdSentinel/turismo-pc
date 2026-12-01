/* Scales a car model's bounds by the model's shift into the half extents the
 * race keeps for the car. */
void car_model_half_extents(char *model, char *out)
{
    char *bounds;
    int shift;
    int x;
    int y;
    if (model != 0) {
        bounds = *(char **)(model + 0x44);
        shift = *(short *)(bounds + 0x4c);
        x = *(short *)(bounds + 0x40);
        y = *(short *)(bounds + 0x48);
        shift -= 16;
        if (shift >= 0) {
            x <<= shift;
            y <<= shift;
        } else {
            shift = -shift;
            x >>= shift;
            y >>= shift;
        }
        x = -x;
        x = (unsigned int)(x * 125) >> 9;
        y = (unsigned int)(y * 125) >> 9;
        *(short *)(out + 8) = y;
        *(short *)(out + 10) = x;
    }
}
