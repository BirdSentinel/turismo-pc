/* Detaches the movie's CD and MDEC callbacks and waits for the CD to go idle. */
void movie_detach_callbacks();
int xa_poll_state();

void movie_close(void)
{
    movie_detach_callbacks();
    do {
    } while (xa_poll_state(0) != 0);
}
