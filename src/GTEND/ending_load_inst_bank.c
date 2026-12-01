/* Loads the program's instrument bank to SPU RAM 0x40000, staged through the
   largest free heap block. */
#include "inst_bank_load.h"

extern struct InstBank inst_bank;
unsigned int heap_max_free_block(void);
void *heap_alloc(unsigned int size);
void heap_free(void *ptr);

void ending_load_inst_bank(void)
{
    unsigned int size;
    void *buf;

    size = heap_max_free_block();
    buf = heap_alloc(size);
    gtend_load_inst_bank(&inst_bank, 0x40000, buf, 0x800, 0);
    heap_free(buf);
}
