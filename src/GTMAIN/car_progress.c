typedef struct {
    unsigned char lead_padding[0x38];
    short lap;
    unsigned char flags;
    unsigned char before_progress_padding[0x70c - 0x3b];
    int progress;
} CarRaceState;

extern int *g_gtmain_track_nodes_ptr;

void car_progress_diff(CarRaceState *car0, CarRaceState *car1, int *lap_diff, int *progress_diff)
{
    int lap0;
    int lap1;
    int laps;
    int progress;

    lap0 = car0->lap;
    if (car0->flags & 2) {
        lap0--;
    }
    lap1 = car1->lap;
    if (car1->flags & 2) {
        lap1--;
    }
    laps = lap0 - lap1;
    progress = car0->progress - car1->progress;
    if (laps > 0 && progress < 0) {
        laps--;
        progress += *g_gtmain_track_nodes_ptr;
    } else if (laps < 0 && progress > 0) {
        laps++;
        progress -= *g_gtmain_track_nodes_ptr;
    }
    *lap_diff = laps;
    *progress_diff = progress;
}
