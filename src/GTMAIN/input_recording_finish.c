/* Closing the input streams of the cars players drive. */
#include "car_physics.h"
#include "input_stream.h"

extern short g_gtmain_active_car_count;
extern char g_gtmain_car_slots[];

void finish_input_recording(void)
{
    int i;
    CarSlot *car;

    for (i = 0; i < g_gtmain_active_car_count; i++) {
        car = &((CarSlot *)g_gtmain_car_slots)[i];
        switch (car->ctrl_type) {
        case CAR_CTRL_PLAYER1:
        case CAR_CTRL_PLAYER2:
            input_stream_finish(car->input);
            break;
        }
    }
}
