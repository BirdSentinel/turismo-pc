/* Choice prompt: open it with the first option selected. */
#include "choice.h"

void choice_open_first(Choice *choice)
{
    choice->selected = 0;
    choice->countdown = 12;
}
