#include <sys/types.h>
#include <stdio.h>
int compute_edc_checksum();

static void mc_replay_set_edc(int replay_header)
{
    int v1;

    printf((int)"---- replay file set edc ----\n");
    *(int *)(replay_header + 0x1708) = 0;
    v1 = compute_edc_checksum(replay_header, 0x1780);
    *(int *)(replay_header + 0x1708) = v1;
    printf((int)"    header edc<%x>\n", v1);
}

static int mc_replay_check_edc(int replay_header)
{
    int v1;
    int v2;

    printf((int)"---- replay file all load ----\n");
    v1 = *(int *)(replay_header + 0x1708);
    *(int *)(replay_header + 0x1708) = 0;
    if (v1 == compute_edc_checksum(replay_header, 0x1780)) {
        *(int *)(replay_header + 0x1708) = v1;
        printf((int)"    header edc<%x>\n", v1);
        v2 = 0;
    } else {
        printf((int)"    header edc error.\n");
        v2 = -1;
    }
    return v2;
}
asm("\t.globl\treplay_header_set_edc\nreplay_header_set_edc = mc_replay_set_edc\n");
asm("\t.globl\treplay_header_verify_edc\nreplay_header_verify_edc = mc_replay_check_edc\n");
