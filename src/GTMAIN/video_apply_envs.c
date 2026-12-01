void video_apply_disp_env();
void video_apply_draw_env();
void video_apply_envs(void)
{
    video_apply_disp_env(0);
    video_apply_draw_env(1);
}
