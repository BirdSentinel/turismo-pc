/* Memory-card prompt input: the prompt's choice, cancellable only when the
   current card operation allows it. */
extern char g_gtos_mc_op_allow_cancel;
int choice_input_gtos(signed char *, unsigned short *);

int mc_choice_input_gtos(unsigned short *pad, signed char *choice)
{
    int ret = -1;
    int result;

    result = choice_input_gtos(choice, pad);
    if (result == -2) {
        if (g_gtos_mc_op_allow_cancel != 0) {
            ret = -2;
        }
    } else if (result != -1) {
        ret = result;
    }
    return ret;
}
