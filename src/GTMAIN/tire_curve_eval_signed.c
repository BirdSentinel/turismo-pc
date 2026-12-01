int curve_table_lookup();

struct Curve;

int tire_curve_eval_signed(struct Curve *curve, int value)
{
    if (value > 0) {
        value = (unsigned int)value >> 3;
        if ((unsigned int)value > 32767)
            value = 32767;
        return (short)curve_table_lookup(curve, (short)value);
    }
    if (value < 0) {
        value = -(unsigned int)value;
        value = (unsigned int)value >> 3;
        if ((unsigned int)value > 32767)
            value = 32767;
        return -(short)curve_table_lookup(curve, (short)value);
    }
    return 0;
}
