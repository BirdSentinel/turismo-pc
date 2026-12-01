int mc_event_set_flag();

int mc_sw_timeout_cb(void)
{
    return mc_event_set_flag(4);
}
