static int scale_setting_step(int a0, int a1, int a2, int a3)
{
    a1 -= a0;
    a2 -= a0;
    if (a1 == 0) {
        return 0;
    }
    a2 = (a2 * (a3 - 1)) / a1;
    if (a2 < 0) {
        a2 = 0;
    }
    if (a2 >= a3) {
        a2 = a3 - 1;
    }
    return a2;
}

/* Copies a fitted part's setting values from its table row into a car's settings,
   with the step each value takes between the row's lower and upper bounds. */
static int scale_setting_step();
int crt_memcpy();
void set_part_settings(char *settings, int table, unsigned char *data)
{
    switch (table) {
    case 0x11:
        settings[0x40] = data[0];
        settings[0x4a] = scale_setting_step(data[2], data[3], data[0], data[4]);
        settings[0x4d] = data[1];
        settings[0x57] = scale_setting_step(data[5], data[6], data[1], data[7]);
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
        settings[0x4b] = scale_setting_step(data[2], data[3], data[0], data[1]);
        break;
    case 0x20:
        settings[0x4f] = data[0];
        settings[0x58] = scale_setting_step(data[2], data[3], data[0], data[1]);
        break;
    case 0x21:
        settings[0x44] = data[0xb];
        settings[0x45] = data[0xc];
        settings[0x43] = data[0xa];
        settings[0x46] = data[0xd];
        settings[0x47] = data[0xe];
        settings[0x48] = data[0xf];
        settings[0x49] = data[0x10];
        settings[0x4c] = scale_setting_step(data[0x1e], data[0x1f], data[0xd], data[0x26]);
        settings[0x51] = data[0x12];
        settings[0x52] = data[0x13];
        settings[0x50] = data[0x11];
        settings[0x53] = data[0x14];
        settings[0x54] = data[0x15];
        settings[0x55] = data[0x16];
        settings[0x56] = data[0x17];
        settings[0x59] = scale_setting_step(data[0x2d], data[0x2e], data[0x14], data[0x35]);
        break;
    case 0x23:
        settings[0x3f] = data[0x10];
        break;
    }
}
asm("\t.rdata\n\t.align\t2\n\t.word\t0\n\t.text\n");
