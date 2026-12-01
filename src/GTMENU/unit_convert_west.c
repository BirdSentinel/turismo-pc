#if defined(VERSION_US) || defined(VERSION_EU)
extern int g_gtmenu_lang_unit_mode;

static __inline__ int use_imperial_units(unsigned int mode)
{
    return mode == 0;
}

int convert_ps_to_hp(int power)
{
    return (power * 1000) / 1014;
}

int convert_torque_units(int torque)
{
    int result = torque;

    if (use_imperial_units(*(unsigned char *)&g_gtmenu_lang_unit_mode)) {
        result = torque * 72329;
        result /= 10000;
    }
    return result;
}

int convert_weight_units(int weight)
{
    int result;

    if (use_imperial_units(*(unsigned char *)&g_gtmenu_lang_unit_mode))
        result = (weight * 22046) / 10000;
    else
        result = weight;
    return result;
}

int convert_length_units(int length)
{
    int result;

    if (use_imperial_units(*(unsigned char *)&g_gtmenu_lang_unit_mode))
        result = (length * 10) / 254;
    else
        result = length;
    return result;
}

int convert_displacement_units(int displacement)
{
    int result = displacement;

    if (use_imperial_units(*(unsigned char *)&g_gtmenu_lang_unit_mode)) {
        result = displacement * 61;
        result /= 1000;
    }
    return result;
}
#endif
