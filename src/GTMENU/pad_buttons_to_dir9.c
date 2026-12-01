static unsigned char k_gtmenu_dpad_to_dir_table[16] = {
    5, 8, 2, 5, 4, 7, 1, 4, 6, 9, 3, 6, 5, 8, 2, 5
};
static unsigned char k_gtmenu_shoulder_to_dir_table[16] = {
    5, 7, 1, 5, 9, 5, 5, 5, 3, 5, 5, 5, 5, 5, 5, 5
};

int pad_buttons_to_dir9(int buttons)
{
    unsigned short b = buttons;
    int index = 0;

    if (b & 0x10) {
        index |= 1;
    }
    if (b & 0x40) {
        index |= 2;
    }
    if (b & 0x80) {
        index |= 4;
    }
    if (b & 0x20) {
        index |= 8;
    }
    index = k_gtmenu_dpad_to_dir_table[index];
    if (index != 5) {
        return index;
    }

    index = 0;
    if (b & 0x400) {
        index |= 1;
    }
    if (b & 0x100) {
        index |= 2;
    }
    if (b & 0x800) {
        index |= 4;
    }
    if (b & 0x200) {
        index |= 8;
    }
    index = k_gtmenu_shoulder_to_dir_table[index];
    if (index != 5) {
        return index;
    }
    return 5;
}
