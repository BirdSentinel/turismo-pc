int mc_event_set_flag();

int mc_event_hw_timeout(void)
{
    return mc_event_set_flag(0x40);
}
