void disp_apply_envs();
int ResetGraph();
void disp_reset_and_apply(void)
{
    ResetGraph(1);
    disp_apply_envs();
}
