/* Detach the movie player's CD-ready hook and MDEC output callback. */

int DecDCToutCallback();
int cd_set_ready_hook();

void movie_detach_callbacks(void)
{
    cd_set_ready_hook(0);
    DecDCToutCallback(0);
}
