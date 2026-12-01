void mdec_vlc_decode();
int movie_ring_take_frame();
void movie_ring_release_frame();

int movie_vlc_frame(int rec, int x, int y)
{
    int frame;
    unsigned short width;
    int rl;
    unsigned short height;
    int next;

    frame = movie_ring_take_frame(rec);
    *(short *)(rec + 0x44) = x;
    *(short *)(rec + 0x46) = y;
    width = *(unsigned short *)(frame + 4);
    rl = *(int *)(rec + 0x38);
    *(short *)(rec + 0x48) = width;
    height = *(unsigned short *)(frame + 6);
    next = *(int *)(rec + 0x3c);
    *(int *)(rec + 0x3c) = rl;
    *(int *)(rec + 0x40) = rl;
    *(short *)(rec + 0x4a) = height;
    *(int *)(rec + 0x38) = next;
    mdec_vlc_decode(frame, rl);
    movie_ring_release_frame(rec);
    return rl;
}
