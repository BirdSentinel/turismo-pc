void disp_put_disp_env();
void disp_put_draw_env();

void disp_apply_envs(void)
{
    disp_put_disp_env(0);
    disp_put_draw_env(1);
}
