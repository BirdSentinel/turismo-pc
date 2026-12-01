void render_ctx_set_camera();
void set_camera(int ctx, int cam)
{
    struct CameraMatrixBlock { int word[5]; };
    int x;
    int y;
    int z;

    render_ctx_set_camera(ctx, cam);
    x = *(int *)(cam + 0x78);
    y = *(int *)(cam + 0x7c);
    z = *(int *)(cam + 0x80);
    *(int *)(ctx + 0x2c) = x;
    *(int *)(ctx + 0x30) = y;
    *(int *)(ctx + 0x34) = z;
    *(struct CameraMatrixBlock *)(ctx + 0x40) = *(struct CameraMatrixBlock *)(cam + 0xa0);
}
