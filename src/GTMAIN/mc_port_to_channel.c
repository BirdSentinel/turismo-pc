int mc_port_to_channel(int port)
{
    return (port & 4) << 2 | port & 3;
}
