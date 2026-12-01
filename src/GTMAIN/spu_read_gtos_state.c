#include <sys/types.h>
#include <libspu.h>
int compute_edc_checksum();
int spu_set_transfer_addr();
void spu_set_transfer_mode();
int crt_memset();

/* bytes the stored checksum covers; the checksum word follows them */
#if defined(VERSION_US) || defined(VERSION_EU)
#define SUM_SIZE 0xb398
#else
#define SUM_SIZE 0xb394
#endif

void spu_read_gtos_state(int state_buf)
{
    int v1;

    spu_set_transfer_addr(0x2000);
    spu_set_transfer_mode(0);
    SpuRead(state_buf, 0xb3c0);
    SpuIsTransferCompleted(1);
    v1 = compute_edc_checksum(state_buf, SUM_SIZE);
#if defined(VERSION_US) || defined(VERSION_EU)
    if (*(int *)state_buf != 0x47546f73 || *(int *)(state_buf + SUM_SIZE) != v1) {
        crt_memset(state_buf, 0, 0xb3c0);
        *(int *)state_buf = 0x47546f73;
    }
#else
    if (*(int *)state_buf != 0x47544f53 || *(int *)(state_buf + SUM_SIZE) != v1) {
        crt_memset(state_buf, 0, 0xb3c0);
        *(int *)state_buf = 0x47544f53;
    }
#endif
}