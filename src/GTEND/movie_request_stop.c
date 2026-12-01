/* Clears the movie's play flag and asks the MDEC and CD to stop. */
extern signed char g_gtend_movie_play[];
void movie_stop();

void movie_request_stop(int tail_first, int tail_second, int tail_third, int tail_fourth)
{
    g_gtend_movie_play[0] = 0;
    movie_stop(tail_first, tail_second, tail_third, tail_fourth);
}
