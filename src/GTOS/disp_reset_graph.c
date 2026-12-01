/* Display: resets the GPU and puts both buffers' environments. */
void disp_apply_envs();
int ResetGraph();

void disp_reset_graph(void)
{
    ResetGraph(1);
    disp_apply_envs();
}
