char *skip_len8_u16_records(char *p, int count)
{
    if (count != 0) {
        do {
            unsigned char len = *p;
            count--;
            p += (len << 1) + 1;
        } while (count != 0);
    }
    return p;
}
