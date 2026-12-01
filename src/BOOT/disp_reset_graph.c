void disp_apply_envs();
int ResetGraph();

void disp_reset_graph(void)
{
    ResetGraph(1);
    disp_apply_envs();
}
