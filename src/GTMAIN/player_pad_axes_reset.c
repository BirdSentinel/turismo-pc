/* Player pad: clears the analog mask and centres the steering, accelerator and brake axes. */
void reset_player_pad_axes(char *pad)
{
    pad[0x52] = 0;
    pad[0x53] = -128;
    pad[0x54] = 0;
    pad[0x55] = 0;
}
