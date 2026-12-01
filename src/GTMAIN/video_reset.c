/* Frame setup: reset the GPU and load the front display and back drawing environments. */
void video_apply_envs();
int ResetGraph();
void video_reset_alias(void)
{
    ResetGraph(1);
    video_apply_envs();
}
