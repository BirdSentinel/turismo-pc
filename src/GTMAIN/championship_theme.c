extern int g_gtmain_active_series_or_license_class;

int championship_result_theme(void)
{
    unsigned char v1;
    int v2;

    v1 = *(unsigned char *)&g_gtmain_active_series_or_license_class;
    switch (v1) {
    case 0:
        v2 = 9;
        break;
    case 1:
        v2 = 0xa;
        break;
    case 2:
        v2 = 0xb;
        break;
    case 4: case 6:
        v2 = 6;
        break;
    case 7: case 8: case 9:
        v2 = 4;
        break;
    case 0xf:
        v2 = 8;
        break;
    case 0x10: case 0x11: case 0x12:
        v2 = 5;
        break;
    case 3: case 0x13: case 0x14:
        v2 = 0xc;
        break;
    case 5: case 0x15:
        v2 = 7;
        break;
    default:
        v2 = 3;
        break;
    }
    return v2;
}
