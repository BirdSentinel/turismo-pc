/* A camera's angles (+0x84) are read back from its rotation (+0x8c); its view matrix (+0xa0)
 * is that rotation transposed, times the basis when one is given. */
void matrix_to_euler_yxz(char *, char *);
void gtmenu_matrix_transpose(char *, char *);
void gtmenu_matrix_mul(char *, char *, char *);

void camera_build_view_rotation(char *cam, char *basis)
{
    matrix_to_euler_yxz(cam + 132, cam + 140);
    gtmenu_matrix_transpose(cam + 160, cam + 140);
    if (basis != 0) {
        gtmenu_matrix_mul(cam + 160, basis, cam + 160);
    }
}
