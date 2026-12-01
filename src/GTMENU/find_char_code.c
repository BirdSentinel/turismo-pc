/* Lookup of a 16-bit character code in a 0xFFFF-terminated code table. */
int find_char_code(unsigned short *table, unsigned short code)
{
    int res = 0;
    int i = 0;

    do {
        if (table[i] == 0xffff) {
            res = -1;
        } else if (table[i] == code) {
            res = i + 1;
        }
        i++;
    } while (res == 0);
    return res;
}
