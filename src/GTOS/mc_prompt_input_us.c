/* Memory card prompts: a choice's input, -2 (cancel) only where the operation allows it. */
#ifdef VERSION_US
#include "choice.h"

extern char g_gtos_us_mc_op_allow_cancel;
int choice_input_gtos();

int mc_prompt_input_us(unsigned short *pad, Choice *choice)
{
    int result = -1;
    int status = choice_input_gtos(choice, pad);
    if (status == -2) {
        if (g_gtos_us_mc_op_allow_cancel)
            result = -2;
    } else if (status != result) {
        result = status;
    }
    return result;
}
#endif
