int mc_event_set_flag();
int mc_sw_ioe_cb(void)
{
    return mc_event_set_flag(1);
}
