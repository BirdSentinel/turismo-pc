int kanji_string_width_gtmain(int str)
{
    int v1;

    v1 = 0;
    if (*(unsigned char *)str != 0) {
        do {
            str += 2;
            v1 += 0xc;
        } while (*(unsigned char *)str != 0);
    }
    return v1;
}
#if !defined(VERSION_US) && !defined(VERSION_EU)
asm("\t.globl\tkanji_string_width\nkanji_string_width = kanji_string_width_gtmain\n");
#endif
