/* Memory-card prompt input: the prompt's choice, cancellable only when the
   current card operation allows it. */
#include "choice.h"

extern char g_gtmain_mc_choice_allow_cancel;

int mc_choice_input_gtmain(unsigned short *pad, Choice *choice)
{
    int ret = -1;
    int res = choice_input(choice, pad);

    if (res == -2) {
        if (g_gtmain_mc_choice_allow_cancel != 0) {
            ret = -2;
        }
    } else if (res != -1) {
        ret = res;
    }
    return ret;
}
#ifdef VERSION_EU
asm("\t.globl\tmc_prompt_input_eu\nmc_prompt_input_eu = mc_choice_input_gtmain\n");
#endif
#ifdef VERSION_US
asm("\t.globl\tmc_prompt_input_us\nmc_prompt_input_us = mc_choice_input_gtmain\n");
#endif
#if !defined(VERSION_US) && !defined(VERSION_EU)
asm("\t.globl\tmc_choice_input_gtos\nmc_choice_input_gtos = mc_choice_input_gtmain\n");
#endif
