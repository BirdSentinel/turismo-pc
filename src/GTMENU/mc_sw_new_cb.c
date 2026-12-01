int mc_event_set_flag();

int mc_sw_new_cb(void)
{
    return mc_event_set_flag(8);
}
