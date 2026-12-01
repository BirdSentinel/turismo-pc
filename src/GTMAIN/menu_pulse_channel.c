extern char k_gtmain_gray_pulse_rgb[];
extern char pulse_phase[1];

int menu_pulse_channel_gtmain(int channel, int scale)
{
    int idx;

    idx = *pulse_phase;
    switch (channel) {
    case 0:
        return scale * ((unsigned char (*)[3])k_gtmain_gray_pulse_rgb)[idx][0] / 255;
    case 1:
        return scale * ((unsigned char (*)[3])k_gtmain_gray_pulse_rgb)[idx][1] / 255;
    case 2:
    default:
        return scale * ((unsigned char (*)[3])k_gtmain_gray_pulse_rgb)[idx][2] / 255;
    }
}
asm("\t.globl\tmenu_pulse_channel\nmenu_pulse_channel = menu_pulse_channel_gtmain\n");
