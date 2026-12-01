/* Resets a transform to the origin with an identity rotation. */
int crt_memset();

/* A placement: position, 8 bytes nothing here sets, and a 4.12 rotation matrix. */
typedef struct {
    int pos[3];
    short rotation_angles[4];
    short m[3][3];
} Transform;

void transform_init(Transform *xf)
{
    crt_memset(xf, 0, sizeof(Transform));
    xf->m[0][0] = 0x1000;
    xf->m[1][1] = 0x1000;
    xf->m[2][2] = 0x1000;
}
