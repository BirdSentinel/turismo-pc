/* Archive: unpacks one entry of an archive held in memory. */
#include "carcade.h"

void *lz77_decompress();

void arc_unpack_entry(int arc, int index, int dst, int unpack_flags)
{
    CarcadeIndex *hdr = (CarcadeIndex *)arc;

    lz77_decompress(dst, arc + hdr->entries[index].offset, hdr->entries[index].f8, unpack_flags);
}
