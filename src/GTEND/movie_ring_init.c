int crt_memset();

void movie_ring_init(int ring)
{
    crt_memset(ring, 0, 0x1c);
}
