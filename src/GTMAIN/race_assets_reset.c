void reset_loaded_sky();
void reset_loaded_cars();
int reset_loaded_course();

static void reset_loaded_race_assets(void)
{
    reset_loaded_sky();
    reset_loaded_course();
    reset_loaded_cars();
}
