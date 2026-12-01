int mc_event_set_flag();

int mc_event_sw_timeout(void)
{
    return mc_event_set_flag(4);
}
