/* Sets a spinning model's start pose: its rotation, its position and the
 * halfword after the position. */
typedef struct SpinObject {
    short rot[3];
    short rot_align_padding;
    int pos[3];
    short f14;
} SpinObject;

void pad_info_act_gtos_alias(SpinObject *obj)
{
    obj->rot[0] = 0x4c0;
    obj->rot[1] = 0x6a0;
    obj->pos[1] = 12000;
    obj->rot[2] = 0;
    obj->pos[0] = 0;
    obj->pos[2] = -864000;
    obj->f14 = 120;
}
