#ifdef VERSION_US
extern char setting_name_keyboard[16];
int keyboard_input_update();
int setting_name_input(int input_buttons)
{
    int status = -1;

    switch (keyboard_input_update(setting_name_keyboard, input_buttons)) {
    case -2:
        status = -2;
        break;
    case 0:
        status = 0;
        break;
    }
    return status;
}
#endif
