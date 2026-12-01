/* How far a car's body reaches ahead of its position. */

/* The car model's dimensions: front scaled by 2^(shift - 12). */
struct CarSize {
    unsigned char lead_padding[0x48];
    short front;
    short pad4a;
    short shift;
    short size;
};

struct CarSlotData {
    unsigned char lead_padding[0x44];
    struct CarSize *size;
};

int car_model_front_overhang(struct CarSlotData *data)
{
    struct CarSize *size = data->size;
    int shift = size->shift - 12;
    int len = size->front;
    if (shift >= 0) {
        len <<= shift;
    } else {
        len >>= -shift;
    }
    return len;
}
