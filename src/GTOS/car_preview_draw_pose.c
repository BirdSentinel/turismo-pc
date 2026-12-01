struct Obj {
    short rx, ry, rz, pad;
    int x, y, z;
};
void car_preview_draw(int, int, int, int, int, int, int, int, int, int, int, int, int, int, int, unsigned short, int, unsigned short, int, int, int);

static void car_preview_draw_pose(struct Obj *obj, int a1, int a2, int a3, int a4, int a5, int a6, unsigned short a7, int a8, unsigned short a9, int a10, int a11, int a12)
{
    car_preview_draw(a1, a2, a3, 0, 0, 0, obj->rx, obj->ry, obj->rz, obj->x, obj->y, obj->z, a4, a5, a6, a7, a8, a9, a10, a11, a12);
}
