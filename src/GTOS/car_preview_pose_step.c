struct Obj {
    short rx, ry, rz, pad;
    int x, y, z;
    short cnt;
};

static void car_preview_pose_step(struct Obj *obj, int spin)
{
    if (obj->cnt > 0) {
        obj->rx = (obj->rx + 24) & 0xfff;
        obj->ry = (obj->ry + 20) & 0xfff;
        obj->rz = obj->rz & 0xfff;
        obj->cnt--;
        obj->x = obj->x;
        obj->y -= 100;
        obj->z += 7200;
    } else if (spin != 0) {
        obj->ry = (obj->ry + 12) & 0xfff;
    }
}
