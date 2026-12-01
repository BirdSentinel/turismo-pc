/* Two-option prompt: opens it with the second option selected. */
#include "choice.h"

void choice_open_second_gtos(int arg)
{
    Choice *choice = (Choice *)arg;

    choice->selected = 1;
    choice->countdown = 12;
}
