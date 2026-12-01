/* Choice prompt: restart its slide-in, keeping the selection. Nothing calls it. */
#include "choice.h"

static void choice_reopen(Choice *choice)
{
    choice->countdown = 12;
}
