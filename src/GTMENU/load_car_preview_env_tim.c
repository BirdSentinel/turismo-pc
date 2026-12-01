void menu_img_load_tim();

static void load_car_preview_env_tim(int tim_name)
{
    menu_img_load_tim(tim_name, 0x1e50280, -1, 0x10003c0, 0x800020, 1);
}
