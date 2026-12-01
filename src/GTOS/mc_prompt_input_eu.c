#ifdef VERSION_EU
extern char g_gtos_eu_mc_op_allow_cancel;
int choice_input_gtos(void *, void *);

int mc_prompt_input_eu(void *pad, void *dialog)
{
    int ret = -1;
    int result = choice_input_gtos(dialog, pad);

    if (result == -2) {
        if (g_gtos_eu_mc_op_allow_cancel != 0) {
            ret = -2;
        }
    } else if (result != -1) {
        ret = result;
    }
    return ret;
}
#endif
