/* system.dat list table: each list is a count byte and that many 16-bit values; the idx'th list. */
int packed_u16_list_at(int table, int idx)
{
    unsigned char count;
    int step;   /* kept: adding the step in place compiles differently; cause not established */

    if (idx != 0) {
        do {
            count = *(unsigned char *)table;
            idx -= 1;
            step = (count << 1) + 1;
            table += step;
        } while (idx != 0);
    }
    return table;
}
