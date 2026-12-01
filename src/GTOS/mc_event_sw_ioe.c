int mc_event_set_flag();

int mc_event_sw_ioe(void)
{
    return mc_event_set_flag(1);
}
