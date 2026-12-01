/* Skips a BASEFONT tag: its tag byte and the 16-bit value after it. */
int read_s16_le();

int parse_tag_basefont(char *p)
{
    int value;

    return read_s16_le(p + 1, &value);
}
