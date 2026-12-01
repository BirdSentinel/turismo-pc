struct Obj {
    short rx, ry, rz, pad;
    int x, y, z;
};
void render_menu_model(int, int, int, int, int, int, int, int, int, int, int, int, int, int, int, unsigned short, int, unsigned short, int, int, int);

void spin_object_draw(struct Obj *a0, int a1, int a2, int a3, int a4, int a5, int a6, unsigned short a7, int a8, unsigned short a9, int a10, int a11, int a12)
{
    render_menu_model(a1, a2, a3, 0, 0, 0, a0->rx, a0->ry, a0->rz, a0->x, a0->y, a0->z, a4, a5, a6, a7, a8, a9, a10, a11, a12);
}
