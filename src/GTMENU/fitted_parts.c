/* Tuning-part check for race entry. A zero part index means no part is fitted. */
int car_has_fitted_parts(int car)
{
    int fitted = 1;
    const unsigned short *words = (const unsigned short *)car;

    if (words[0x11] == 0 &&
        words[0x02] == 0 &&
        words[0x03] == 0 &&
        words[0x04] == 0 &&
        words[0x05] == 0 &&
        words[0x07] == 0 &&
        words[0x08] == 0 &&
        words[0x09] == 0 &&
        words[0x0a] == 0 &&
        words[0x0b] == 0 &&
        words[0x0c] == 0 &&
        words[0x0d] == 0 &&
        words[0x0e] == 0 &&
        words[0x0f] == 0 &&
        words[0x10] == 0 &&
        words[0x16] == 0 &&
        words[0x12] == 0 &&
        words[0x13] == 0 &&
        words[0x14] == 0) {
        fitted = words[0x15] != 0;
    }
    return fitted;
}
