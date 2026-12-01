void printf(char *, ...);

#if !defined(VERSION_US) && !defined(VERSION_EU)
static const char dump_hex_byte[8] = " %02X";
static const char dump_hex_pad[4] = "   ";
const char dump_char_format[4] = "%c";
#else
#define dump_hex_byte " %02X"
#define dump_hex_pad "   "
#define dump_char_format "%c"
#endif

static void hex_dump_line(unsigned char *buf, int count, int pad)
{
    int i;
    for (i = 0; i < count; i++) {
        printf((char *)dump_hex_byte, buf[i]);
    }
    for (i = 0; i <= pad; i++) {
        printf((char *)dump_hex_pad);
    }
    for (i = 0; i < count; i++) {
        int c = buf[i];
        if ((unsigned int)(c - 32) >= 95) {
            c = '.';
        }
        printf((char *)dump_char_format, c);
    }
}

void hex_dump(unsigned char *buf, unsigned int size)
{
    unsigned int off = 0;
    while (off < size) {
        int n = size - off;
        if (n > 16) {
            n = 16;
        }
        printf("%08X:", off);
        hex_dump_line(buf, n, 16 - n);
        printf((char *)dump_char_format, 10);
        off += 16;
        buf += 16;
    }
}
