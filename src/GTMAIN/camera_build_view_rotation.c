#include <sys/types.h>
#include <libgte.h>
#include "camera_setup.h"

void rotation_from_matrix(SVECTOR *, MATRIX *);
void gtmain_matrix_transpose(short *, short *);
void gtmain_matrix_mul(short *, int *, int *);

void camera_build_view_rotation(void *camera, void *basis)
{
    char *cam = camera;

    rotation_from_matrix((SVECTOR *)(cam + 0x84), (MATRIX *)(cam + 0x8c));
    gtmain_matrix_transpose((short *)(cam + 0xa0), (short *)(cam + 0x8c));
    if (basis != 0) {
        gtmain_matrix_mul((short *)(cam + 0xa0), basis, (int *)(cam + 0xa0));
    }
}
