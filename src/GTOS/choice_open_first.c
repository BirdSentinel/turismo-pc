/* Two-option prompt: opens it with the first option selected. */
#include "choice.h"

void choice_open_first_gtos(Choice *choice)
{
    choice->selected = 0;
    choice->countdown = 12;
}
