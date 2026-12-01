struct Obj {
    short rx, ry, rz, pad;
    int x, y, z;
    short cnt;
};

void spin_object_update(struct Obj *a0, int a1)
{
    if (a0->cnt > 0) {
        a0->rx = (a0->rx + 24) & 0xfff;
        a0->ry = (a0->ry + 20) & 0xfff;
        a0->rz = a0->rz & 0xfff;
        a0->cnt--;
        a0->x = a0->x;
        a0->y -= 100;
        a0->z += 7200;
    } else if (a1 != 0) {
        a0->ry = (a0->ry + 12) & 0xfff;
    }
}
