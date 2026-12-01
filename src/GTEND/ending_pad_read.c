/* Reads pad port 0 into the ending's pad record and returns the record. */
extern char ending_pad[];
unsigned char *pad_get_raw_packet();
void player_pad_decode();

int ending_pad_read(void)
{
    unsigned char *raw;
    int pad;

    raw = pad_get_raw_packet(0);
    pad = (int)ending_pad;
    player_pad_decode(pad, raw);
    return pad;
}
