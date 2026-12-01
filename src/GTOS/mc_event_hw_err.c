int mc_event_set_flag();

int mc_event_hw_err(void)
{
    return mc_event_set_flag(0x20);
}
