int pad_set_actuator();

int stop_all_pad_vibration(void)
{
    pad_set_actuator(0, 0, 0);
    return pad_set_actuator(4, 0, 0);
}
