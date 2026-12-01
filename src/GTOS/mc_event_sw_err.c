int mc_event_set_flag();

int mc_event_sw_err(void)
{
    return mc_event_set_flag(2);
}
