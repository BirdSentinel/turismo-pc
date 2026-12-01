/* Fitted parts' settings: the values a part row gives a car, with the step each
   takes between the row's bounds. */
static int value_step(int lo, int hi, int value, int steps)
{
    hi -= lo;
    value -= lo;
    if (hi == 0) {
        return 0;
    }
    value = (value * (steps - 1)) / hi;
    if (value < 0) {
        value = 0;
    }
    if (value >= steps) {
        value = steps - 1;
    }
    return value;
}

/* Copies a fitted part's setting values from its table row into a car's settings,
   with the step each value takes between the row's lower and upper bounds. */
int crt_memcpy();
void set_part_settings(char *settings, int table, unsigned char *data)
{
    switch (table) {
    case 0x11:
        settings[0x40] = data[0];
        settings[0x4a] = value_step(data[2], data[3], data[0], data[4]);
        settings[0x4d] = data[1];
        settings[0x57] = value_step(data[5], data[6], data[1], data[7]);
        break;
    case 0x17:
        crt_memcpy(settings + 0x2e, data + 2, 0x10);
        break;
    case 0x1e:
        settings[0x41] = data[8];
        settings[0x4e] = data[9];
        break;
    case 0x1f:
        settings[0x42] = data[0];
        settings[0x4b] = value_step(data[2], data[3], data[0], data[1]);
        break;
    case 0x20:
        settings[0x4f] = data[0];
        settings[0x58] = value_step(data[2], data[3], data[0], data[1]);
        break;
    case 0x21:
        settings[0x44] = data[0xb];
        settings[0x45] = data[0xc];
        settings[0x43] = data[0xa];
        settings[0x46] = data[0xd];
        settings[0x47] = data[0xe];
        settings[0x48] = data[0xf];
        settings[0x49] = data[0x10];
        settings[0x4c] = value_step(data[0x1e], data[0x1f], data[0xd], data[0x26]);
        settings[0x51] = data[0x12];
        settings[0x52] = data[0x13];
        settings[0x50] = data[0x11];
        settings[0x53] = data[0x14];
        settings[0x54] = data[0x15];
        settings[0x55] = data[0x16];
        settings[0x56] = data[0x17];
        settings[0x59] = value_step(data[0x2d], data[0x2e], data[0x14], data[0x35]);
        break;
    case 0x23:
        settings[0x3f] = data[0x10];
        break;
    }
}
