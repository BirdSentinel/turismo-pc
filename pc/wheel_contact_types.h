#pragma once
typedef struct NativeWheelContactSample {
    unsigned char surface,detail,flags,padding;
    unsigned short sector,alignment;
    int query_x,query_y,query_z,height;
} NativeWheelContactSample;
