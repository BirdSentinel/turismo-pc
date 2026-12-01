/* Packs the control record's throttle (low nibble) and brake (high nibble)
   into car+0x7ae, each 0..15: an analog value's high byte capped at 15, or 15 when digital. */
void car_set_pedal_levels(int car, int ctrl)
{
    int value;
    int level;

    *(char *)(car + 0x7ae) = 0;
    if ((*(unsigned short *)ctrl & 2) == 0) {
        if (*(short *)(ctrl + 6) != 0) {
            *(char *)(car + 0x7ae) = 0xf;
        }
    } else {
        value = *(unsigned short *)(ctrl + 6) << 0x10;
        level = value >> 0x18;
        if (value != 0) {
            if (level > 0xf) {
                level = 0xf;
            }
            *(char *)(car + 0x7ae) |= level;
        }
    }
    if ((*(unsigned short *)ctrl & 4) == 0) {
        if (*(short *)(ctrl + 4) != 0) {
            *(char *)(car + 0x7ae) |= 0xf0;
        }
    } else {
        value = *(unsigned short *)(ctrl + 4) << 0x10;
        level = value >> 0x18;
        if (value != 0) {
            if (level > 0xf) {
                level = 0xf;
            }
            *(char *)(car + 0x7ae) |= level << 4;
        }
    }
}
