/* Resets a movie slice record to idle. */
int crt_memset();

void mdec_slice_init(int slice)
{
    crt_memset(slice, 0, 0x1c);
    *(char *)(slice + 8) = 1;
}
