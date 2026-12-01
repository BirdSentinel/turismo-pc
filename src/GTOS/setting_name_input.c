extern char setting_name_keyboard[16];
int keyboard_input_update();

int setting_name_input(int input_bits)
{
    int result;
    int status;

    result = -1;
    status = keyboard_input_update(setting_name_keyboard, input_bits);
    switch (status) {
    case -2:
        result = -2;
        break;
    case 0:
        result = 0;
        break;
    }
    return result;
}
