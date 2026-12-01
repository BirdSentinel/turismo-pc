/* LIBGPU KTRANS: Shift-JIS kanji and half-width ASCII to PS1 BIOS font ROM offset translation. */

extern int Krom2RawAdd(unsigned short sjis);
extern void bcopy(const void *src, void *dst, int len);
extern int printf(const char *fmt, ...);

int kanjitrans(unsigned short sjis);

typedef struct {
    unsigned short code;
    unsigned short offset;
} KanjiRange;

static KanjiRange ktable1[19] = {
    { 0x8140, 0x0000 }, { 0x8180, 0x003f }, { 0x81b8, 0x006c }, { 0x81c8, 0x0074 },
    { 0x81da, 0x007b }, { 0x81f0, 0x008a }, { 0x81fc, 0x0092 }, { 0x824f, 0x0093 },
    { 0x8260, 0x009d }, { 0x8281, 0x00b7 }, { 0x829f, 0x00d1 }, { 0x8340, 0x0124 },
    { 0x8380, 0x0163 }, { 0x839f, 0x017a }, { 0x83bf, 0x0192 }, { 0x8440, 0x01aa },
    { 0x8470, 0x01cb }, { 0x8480, 0x01da }, { 0x849f, 0x01ec },
};

static KanjiRange ktable2[32] = {
    { 0x889f, 0x0000 }, { 0x8940, 0x005e }, { 0x899f, 0x00bc }, { 0x8a40, 0x011a },
    { 0x8a9f, 0x0178 }, { 0x8b40, 0x01d6 }, { 0x8b9f, 0x0234 }, { 0x8c40, 0x0292 },
    { 0x8c9f, 0x02f0 }, { 0x8d40, 0x034e }, { 0x8d9f, 0x03ac }, { 0x8e40, 0x040a },
    { 0x8e9f, 0x0468 }, { 0x8f40, 0x04c6 }, { 0x8f9f, 0x0524 }, { 0x9040, 0x0582 },
    { 0x909f, 0x05e0 }, { 0x9140, 0x063e }, { 0x919f, 0x069c }, { 0x9240, 0x06fa },
    { 0x929f, 0x0758 }, { 0x9340, 0x07b6 }, { 0x939f, 0x0814 }, { 0x9440, 0x0872 },
    { 0x949f, 0x08d0 }, { 0x9540, 0x092e }, { 0x959f, 0x098c }, { 0x9640, 0x09ea },
    { 0x969f, 0x0a48 }, { 0x9740, 0x0aa6 }, { 0x979f, 0x0b04 }, { 0x9840, 0x0b62 },
};

static KanjiRange ktable3[19] = {
    { 0x8540, 0x0000 }, { 0x8546, 0x0005 }, { 0x8548, 0x0006 }, { 0x854b, 0x0008 },
    { 0x8550, 0x0009 }, { 0x85a0, 0x0015 }, { 0x85b0, 0x0022 }, { 0x8640, 0x002f },
    { 0x8643, 0x0031 }, { 0x8645, 0x0032 }, { 0x8647, 0x0033 }, { 0x864a, 0x0035 },
    { 0x864e, 0x0038 }, { 0x8660, 0x003a }, { 0x869f, 0x004a }, { 0x86b8, 0x0062 },
    { 0x8740, 0x00a0 }, { 0x875c, 0x00bb }, { 0x8764, 0x00c2 },
};

static KanjiRange htable1[3] = {
    { 0x824f, 0x0030 }, { 0x8260, 0x0041 }, { 0x8281, 0x0061 },
};

static unsigned short htable2[33] = {
    0x8140, 0x8149, 0x8168, 0x8194, 0x8190, 0x8193, 0x8195, 0x8166,
    0x8169, 0x816a, 0x8196, 0x817b, 0x8143, 0x817c, 0x8144, 0x815e,
    0x8146, 0x8147, 0x8171, 0x8181, 0x8172, 0x8148, 0x8197, 0x816d,
    0x818f, 0x816e, 0x814f, 0x8151, 0x8165, 0x816f, 0x8162, 0x8170,
    0x8150,
};

int Krom2RawAdd2(unsigned short sjis)
{
    int base;
    int idx;

    if (sjis >= 0x8140 && sjis <= 0x84be) {
        base = Krom2RawAdd(0x8140);
    } else if (sjis >= 0x8540 && sjis <= 0x8796) {
        base = Krom2RawAdd(0x8140) - 8192;
    } else if (sjis >= 0x889f && sjis <= 0x9872) {
        base = Krom2RawAdd(0x889f);
    } else {
        return Krom2RawAdd(0x8140);
    }
    idx = kanjitrans(sjis);
    if (idx < 0)
        return Krom2RawAdd(0x8140);
    return base + idx * 30;
}

int kanjitrans(unsigned short sjis)
{
    unsigned char buf[2];
    unsigned char idx;
    int ret;

    bcopy(&sjis, buf, 2);
    switch (buf[1]) {
    case 0x81:
        if (buf[0] >= 0x40 && buf[0] <= 0x7e)
            idx = 0;
        else if (buf[0] >= 0x80 && buf[0] <= 0xac)
            idx = 1;
        else if (buf[0] >= 0xb8 && buf[0] <= 0xbf)
            idx = 2;
        else if (buf[0] >= 0xc8 && buf[0] <= 0xce)
            idx = 3;
        else if (buf[0] >= 0xda && buf[0] <= 0xe8)
            idx = 4;
        else if (buf[0] >= 0xf0 && buf[0] <= 0xf7)
            idx = 5;
        else if (buf[0] == 0xfc)
            idx = 6;
        else
            return -1;
        ret = sjis - ktable1[idx].code + ktable1[idx].offset;
        break;

    case 0x82:
        if (buf[0] >= 0x4f && buf[0] <= 0x58)
            idx = 7;
        else if (buf[0] >= 0x60 && buf[0] <= 0x79)
            idx = 8;
        else if (buf[0] >= 0x81 && buf[0] <= 0x9a)
            idx = 9;
        else if (buf[0] >= 0x9f && buf[0] <= 0xf1)
            idx = 10;
        else
            return -1;
        ret = sjis - ktable1[idx].code + ktable1[idx].offset;
        break;

    case 0x83:
        if (buf[0] >= 0x40 && buf[0] <= 0x7e)
            idx = 11;
        else if (buf[0] >= 0x80 && buf[0] <= 0x96)
            idx = 12;
        else if (buf[0] >= 0x9f && buf[0] <= 0xb6)
            idx = 13;
        else if (buf[0] >= 0xbf && buf[0] <= 0xd6)
            idx = 14;
        else
            return -1;
        ret = sjis - ktable1[idx].code + ktable1[idx].offset;
        break;

    case 0x84:
        if (buf[0] >= 0x40 && buf[0] <= 0x60)
            idx = 15;
        else if (buf[0] >= 0x70 && buf[0] <= 0x7e)
            idx = 16;
        else if (buf[0] >= 0x80 && buf[0] <= 0x91)
            idx = 17;
        else if (buf[0] >= 0x9f && buf[0] <= 0xbe)
            idx = 18;
        else
            return -1;
        ret = sjis - ktable1[idx].code + ktable1[idx].offset;
        break;

    case 0x85:
        if (buf[0] >= 0x40 && buf[0] <= 0x44)
            idx = 0;
        else if (buf[0] == 0x46)
            idx = 1;
        else if (buf[0] >= 0x48 && buf[0] <= 0x49)
            idx = 2;
        else if (buf[0] == 0x4b)
            idx = 3;
        else if (buf[0] >= 0x50 && buf[0] <= 0x5b)
            idx = 4;
        else if (buf[0] >= 0xa0 && buf[0] <= 0xac)
            idx = 5;
        else if (buf[0] >= 0xb0 && buf[0] <= 0xbc)
            idx = 6;
        else
            return -1;
        ret = sjis - ktable3[idx].code + ktable3[idx].offset;
        break;

    case 0x86:
        if (buf[0] >= 0x40 && buf[0] <= 0x41)
            idx = 7;
        else if (buf[0] == 0x43)
            idx = 8;
        else if (buf[0] == 0x45)
            idx = 9;
        else if (buf[0] >= 0x47 && buf[0] <= 0x48)
            idx = 10;
        else if (buf[0] >= 0x4a && buf[0] <= 0x4c)
            idx = 11;
        else if (buf[0] >= 0x4e && buf[0] <= 0x4f)
            idx = 12;
        else if (buf[0] >= 0x60 && buf[0] <= 0x6f)
            idx = 13;
        else if (buf[0] >= 0x9f && buf[0] <= 0xb6)
            idx = 14;
        else if (buf[0] >= 0xb8 && buf[0] <= 0xf5)
            idx = 15;
        else
            return -1;
        ret = sjis - ktable3[idx].code + ktable3[idx].offset;
        break;

    case 0x87:
        if (buf[0] >= 0x40 && buf[0] <= 0x5a)
            idx = 16;
        else if (buf[0] >= 0x5c && buf[0] <= 0x62)
            idx = 17;
        else if (buf[0] >= 0x64 && buf[0] <= 0x96)
            idx = 18;
        else
            return -1;
        ret = sjis - ktable3[idx].code + ktable3[idx].offset;
        break;

    default:
        if (buf[1] > 0x98 || (buf[1] == 0x98 && buf[0] > 0x72) ||
            buf[1] < 0x88 || (buf[1] == 0x88 && buf[0] < 0x9f) ||
            buf[0] > 0xfc || buf[0] < 0x40 || buf[0] == 0x7f)
            return -1;
        idx = (buf[1] - 0x88) * 2 - (buf[0] < 0x7f);
        ret = sjis - ktable2[idx].code + ktable2[idx].offset;
        break;
    }
    return ret;
}

int hankanjitrans(unsigned char c)
{
    unsigned char idx;
    unsigned char base;
    int ret;

    base = 0;
    if (c >= 0x20 && c <= 0x2f) {
        base = 1;
    } else if (c >= 0x30 && c <= 0x39) {
        idx = 0;
    } else if (c >= 0x3a && c <= 0x40) {
        base = 11;
    } else if (c >= 0x41 && c <= 0x5a) {
        idx = 1;
    } else if (c >= 0x5b && c <= 0x60) {
        base = 37;
    } else if (c >= 0x61 && c <= 0x7a) {
        idx = 2;
    } else if (c >= 0x7b && c <= 0x7e) {
        base = 63;
    } else {
        printf("bad hankaku code 0x%x\n", c);
        return 0;
    }

    if (base != 0) {
        int k = c;
        int b = base + 31;
        ret = htable2[k - b];
    } else {
        ret = htable1[idx].code + c - htable1[idx].offset;
    }
    return ret;
}
