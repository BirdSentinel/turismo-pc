/* Memory card request initialization. */
#include "mc_request.h"

void crt_memset(void *, int, int);

void mc_request_init(void *req)
{
    crt_memset(req, 0, sizeof(MemoryCardRequest));
}
