extern int course_info_by_index(int);
extern char g_gtmain_hud_time_and_fog_buf[];

typedef struct {
    char header[48];
    short samples[4192];
} Ramp;

void build_course_fog_lut(int course_index)
{
    /* kept: the plain form compiles differently; cause not established */
    char unused[8];
    unsigned char *p = (unsigned char *)course_info_by_index(course_index);
    int value = 0, i = 0;
    int a = p[1], b = p[2], c = p[0];
    int start, end, flag, level;

    course_index = a * 131;
    end = b * 131;
    flag = c & 0x80;
    start = course_index >> 7;
    end >>= 7;
    level = p[3];

    if (start > 0) {
        do {
            ((Ramp *)g_gtmain_hud_time_and_fog_buf)->samples[i] = value;
        } while (++i < start);
    }
    for (; i <= end;) {
        Ramp *block;
        int offset;

        if (start != end)
            value = ((i - start) << 12) / (end - start);
        else
            value = 4096;
        value = 4096 - value;
        if (flag)
            value = 4096 - (value * value >> 12);
        else
            value = 0;
        value = level * value >> 12;
        offset = i * sizeof(short);
        ++i;
        block = (Ramp *)(g_gtmain_hud_time_and_fog_buf + offset);
        block->samples[0] = value;
    }
    for (; i < 4192; i++)
        ((Ramp *)g_gtmain_hud_time_and_fog_buf)->samples[i] = value;
}
