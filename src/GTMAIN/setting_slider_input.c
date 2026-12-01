void menu_set_fade_speed();
int menu_step_cursor();

struct MenuSetting {
    int label;
    short min;
    short max;
    short value;
    short reserved[3];
};

struct SettingsMenu {
    char count;
    char selected;
    char reserved[2];
    struct MenuSetting *settings;
    char pad;
    char previous;
};

struct SettingsInput {
    unsigned short unused;
    unsigned short held;
    unsigned short buttons;
    unsigned short unused2;
    unsigned short repeat;
};

int setting_slider_input(struct SettingsMenu *menu, struct SettingsInput *input)
{
    int result = -1;
    int changed = 0;
    struct MenuSetting *setting;
    int step;
    unsigned short buttons;
    int min, max, value;
    unsigned short held;

    value = menu->selected;
    setting = &menu->settings[value];
    menu->previous = value;
    buttons = input->buttons;
    step = 0;
    if (buttons & 0x6000) {
        result = -3;
    } else if (buttons & 0x9000) {
        result = -2;
    } else {
        min = setting->min;
        max = setting->max;
        value = setting->value;
        if (max - min > 0) {
            menu_set_fade_speed(2);
            buttons = input->buttons | input->repeat;
            held = input->held;
            if (held & 0x400) {
                step = 1;
                if (held & 0x80)
                    step = 10;
            } else if (buttons & 0x80) {
                step = 1;
            }
            value -= step;
            if (value < min)
                value = min;
            changed += step;
            step = 0;
            if (held & 0x800) {
                step = 1;
                if (held & 0x20)
                    step = 10;
            } else if (buttons & 0x20) {
                step = 1;
            }
            value += step;
            if (value > max)
                value = max;
            changed += step;
            setting->value = value;
        }
        if (changed == 0) {
            value = menu->selected;
            buttons = input->buttons | input->repeat;
            menu->selected = menu_step_cursor(buttons, value, menu->count, 0x10, 0x40, 0, 0);
        }
    }
    return result;
}
