int mc_event_set_flag();

int mc_event_sw_new(void)
{
    return mc_event_set_flag(8);
}
