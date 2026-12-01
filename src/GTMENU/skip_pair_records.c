/* system.dat tables: step over count records, each a length byte and that many byte pairs. */
char *skip_pair_records(char *rec, int count)
{
    while (count != 0) {
        count--;
        rec += (*(unsigned char *)rec << 1) + 1;
    }
    return rec;
}
