int car_set_drive_mode();

typedef struct {
    unsigned char pad_000[0x6a0];
    unsigned char state;
} Car;

static void car_toggle_finish_mode(Car *car)
{
    if (car->state != 1) {
        car_set_drive_mode(car, 1);
    } else {
        car_set_drive_mode(car, 0);
    }
}
