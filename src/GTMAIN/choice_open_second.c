/* Choice prompt: open it with the second option selected. */
#include "choice.h"

void choice_open_second(Choice *choice)
{
    choice->selected = 1;
    choice->countdown = 12;
}
