/* Points the textured primitives of a model (groups 4-7) at one CLUT. */
#include "model.h"

extern unsigned short k_gtos_model_poly_group_strides[];

void model_set_clut(struct Model *model, unsigned int clut)
{
    int i;
    for (i = 0; i < 8; i++) {
        if ((i & 4) != 0) {
            /* kept: the plain form compiles differently; cause not established */
            char *prim = *(char **)((int)model + (i << 2) + 8);
            int count = model->prim_count[i];
            int stride = k_gtos_model_poly_group_strides[i];
            int j;
            for (j = 0; j < count; j++) {
                ((struct TexturedPrim *)prim)->clut = clut;
                prim += stride;
            }
        }
    }
}
