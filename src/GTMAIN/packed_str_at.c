/* system.dat string table: each string is a length byte and its text; the idx'th string. */
int packed_str_at(int table, int idx)
{
    unsigned char len;
    int step;   /* kept: adding the step in place compiles differently; cause not established */

    if (idx != 0) {
        do {
            len = *(unsigned char *)table;
            idx -= 1;
            step = len + 1;
            table += step;
        } while (idx != 0);
    }
    return table;
}
