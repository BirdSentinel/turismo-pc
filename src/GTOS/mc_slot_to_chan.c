int mc_slot_to_chan(int slot)
{
    return (slot & 4) << 2 | slot & 3;
}
