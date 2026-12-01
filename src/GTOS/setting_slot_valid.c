#include "setting.h"

int setting_slot_valid(int item)
{
    return (unsigned char)(item < SETTING_SLOTS);
}
