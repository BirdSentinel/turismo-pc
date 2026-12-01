/* Digital pad bindings in the options screen. */
#include "pad_digital_binding.h"

void pad_replace_digital_binding(int old_btn, int new_btn, unsigned char *bindings)
{
    if (bindings[3] == old_btn) {
        bindings[3] = new_btn;
    } else if (bindings[4] == old_btn) {
        bindings[4] = new_btn;
    } else if (bindings[5] == old_btn) {
        bindings[5] = new_btn;
    } else if (bindings[8] == old_btn) {
        bindings[8] = new_btn;
    } else if (bindings[6] == old_btn) {
        bindings[6] = new_btn;
    } else if (bindings[7] == old_btn) {
        bindings[7] = new_btn;
    } else if (bindings[0] == old_btn) {
        bindings[0] = new_btn;
    } else if (bindings[1] == old_btn) {
        bindings[1] = new_btn;
    }
}
