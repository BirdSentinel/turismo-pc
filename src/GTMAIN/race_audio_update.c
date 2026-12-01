/* Race sound for the frame: pausing stops the XA track and the cars' sounds, resuming restarts
   them; while running, the XA track restarts when xa_poll returns 0 and the cars' audio updates. */
void restart_xa_track(void);
void init_car_engines();
void stop_car_sounds();
void update_all_car_audio();
void xa_stop(int);
int xa_poll();

void update_race_audio(int was_paused, int paused)
{
    if (was_paused != paused) {
        if (was_paused != 0) {
            restart_xa_track();
            init_car_engines();
        } else {
            xa_stop(0);
            stop_car_sounds();
        }
    }
    if (xa_poll() == 0 && paused == 0) {
        restart_xa_track();
    }
    if (paused == 0) {
        update_all_car_audio();
    }
}
