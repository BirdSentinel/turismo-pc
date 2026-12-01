#include <sys/types.h>
#include <stdio.h>

int setup_value_to_level_checked(int min, int max, int def, int levels)
{
    int value = def - min;
    int range = max - min;
    int intervals;
    int snapped;
    int spacing;

    if (range == 0)
        return 0;
    intervals = levels - 1;
    value *= intervals;
    value /= range;
    snapped = value * range / intervals;
    spacing = range / intervals;
    if (snapped != def - min) {
        printf("==================================================================\n");
        printf("  missing param : default <%d>   level<%d>=<%d>\n", def, value + 1, min + snapped);
        printf("==================================================================\n");
    }
    if (spacing * intervals != range) {
        printf("==================================================================\n");
        printf("  missing level : min<%d> max<%d> levels<%d>\n", min, max, levels);
        printf("==================================================================\n");
    }
    if (value < 0)
        value = 0;
    if (value >= levels)
        value = intervals;
    return value;
}
