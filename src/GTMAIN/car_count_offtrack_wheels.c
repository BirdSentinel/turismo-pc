struct Wheel68Real {
    unsigned char before_surface_padding[0x2c];
    unsigned char f2c;
    unsigned char after_surface_padding[68 - 0x2d];
};
struct OfftrackWheelCar {
    unsigned char pad[0x84];
    struct Wheel68Real wheels[4];
};

int car_count_offtrack_wheels(struct OfftrackWheelCar *a0)
{
    int i = 0;
    int cnt = 0;
    for (; i < 4; i++) {
        if (a0->wheels[i].f2c >= 2) {
            cnt++;
        }
    }
    return cnt;
}
