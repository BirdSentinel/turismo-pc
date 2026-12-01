void disp_apply_envs();
int ResetGraph();
void disp_reset_envs(void)
{
    ResetGraph(1);
    disp_apply_envs();
}
