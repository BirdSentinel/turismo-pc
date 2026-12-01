int xa_set_sector_cb();
int DecDCToutCallback();

void movie_stop(void)
{
    xa_set_sector_cb(0);
    DecDCToutCallback(0);
}
