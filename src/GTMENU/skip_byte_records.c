/* system.dat tables: step over count records, each a length byte and that many bytes. */
char *skip_byte_records(char *rec, int count)
{
    while (count != 0) {
        count--;
        rec += *(unsigned char *)rec + 1;
    }
    return rec;
}
