static void car_preview_pose_init(int obj)
{
    *(short *)obj = 0x4c0;
    *(short *)(obj + 2) = 0x6a0;
    *(int *)(obj + 0xc) = 0x2ee0;
    *(short *)(obj + 4) = 0;
    *(int *)(obj + 8) = 0;
    *(int *)(obj + 0x10) = 0xfff2d100;
    *(short *)(obj + 0x14) = 0x78;
}
