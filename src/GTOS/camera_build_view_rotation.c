char identity_matrix[20] __attribute__((aligned(4))) = {
    0x00, 0x10, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x10, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x10, 0x00, 0x00,
};

/* A camera's angles (+0x84) are read back from its rotation (+0x8c); its view matrix (+0xa0)
 * is that rotation transposed, times the basis when one is given. */
void matrix_to_rot(char *, char *);
void matrix_transpose(char *, char *);
void matrix_mul(char *, char *, char *);

void camera_build_view_rotation(char *cam, char *basis)
{
    matrix_to_rot(cam + 132, cam + 140);
    matrix_transpose(cam + 160, cam + 140);
    if (basis != 0) {
        matrix_mul(cam + 160, basis, cam + 160);
    }
}
