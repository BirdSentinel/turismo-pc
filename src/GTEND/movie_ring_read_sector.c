typedef struct {
    int flags;
    short read_index;
    short idx;
    short count;
    short max;
    int *ring;
    int dst;
    unsigned int cur_frame;
    int cur_chunk;
} StrBuf;
typedef struct {
    unsigned short magic0;
    unsigned short magic1;
    unsigned short chunk;
    unsigned short total_chunks;
    unsigned int frame;
    unsigned int after_frame_reserved;
    unsigned int end_frame;
    unsigned int tail_reserved;
} StrHdr;
void CdGetSector(void *, int);

int movie_ring_read_sector(StrBuf *s)
{
    int raw[10];
    register StrHdr *hdr __asm__("$5");
    unsigned int m0, m1;

    CdGetSector(raw, 10);
    m0 = ((unsigned short *)raw)[4];
    m1 = ((unsigned short *)raw)[5];
    hdr = (StrHdr *)&raw[2];
    if (!(m0 == 0x160 && m1 == 0x5349)) {
        return 0;
    }
    {
        int flags;
        int cur_chunk;
        unsigned int cur_frame;
        register int dst __asm__("$4");
        int next_dst;
        short idx;
        short count;
        short max;
        unsigned int end_frame;
        unsigned int frame;
        int chunk;
        int total_chunks;
        end_frame = hdr->end_frame & 0x3fffffff;
        flags = s->flags;
        cur_chunk = s->cur_chunk;
        cur_frame = s->cur_frame;
        dst = s->dst;
        idx = s->idx;
        count = s->count;
        max = s->max;
        frame = hdr->frame;
        chunk = hdr->chunk;
        total_chunks = hdr->total_chunks;
        next_dst = dst;

        if (chunk == 0) {
            flags &= ~2;
            if (count == max) {
                goto drop;
            }
            cur_frame = frame;
            dst = s->ring[idx];
            cur_chunk = 0;
        } else {
            if ((flags & 2) || cur_frame != frame || cur_chunk != chunk) {
            drop:
                flags |= 2;
                if (frame >= end_frame) {
                    flags |= 4;
                }
                goto done;
            }
        }

        cur_chunk++;
        next_dst = dst + 0x7e0;
        if (chunk == total_chunks - 1) {
            idx++;
            count++;
            if (idx == max) {
                idx = 0;
            }
            next_dst = s->ring[idx];
            if (frame >= end_frame) {
                flags |= 4;
            }
        }
        CdGetSector((void *)dst, 504);

    done:
        s->flags = flags;
        s->cur_chunk = cur_chunk;
        s->cur_frame = cur_frame;
        s->dst = next_dst;
        s->idx = idx;
        s->count = count;
        {
            int ret = flags & 4;
            __asm__("" : "=r"(ret) : "0"(ret));
            return ret != 0;
        }
    }
}
