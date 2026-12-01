int mc_event_set_flag();

int mc_hw_ioe_cb(void)
{
    return mc_event_set_flag(0x10);
}
