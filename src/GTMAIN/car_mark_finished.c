int car_set_drive_mode();

typedef struct {
    unsigned char pad_000[0x6a0];
    unsigned char state;
    unsigned char pad_6a1[3];
    short ai_corner_grip_scale;
    unsigned char pad_6a6[0x102];
    unsigned char finished;
} Car;

void car_mark_finished(Car *car)
{
    if (car->finished == 0) {
        unsigned char state = car->state;
        car->finished = 1;
        if (state == 2 || state == 3) {
            return;
        }
        if (car->state == 4) {
            return;
        }
    }
    car_set_drive_mode(car, 1);
    car->ai_corner_grip_scale /= 2;
}
