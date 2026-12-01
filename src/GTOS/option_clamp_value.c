/* Option screen: clamp a setting to lo .. end - 1. */
int option_clamp_value(int value, int lo, int end)
{
    if (value < lo) {
        value = lo;
    }
    if (value >= end) {
        value = end - 1;
    }
    return value;
}
