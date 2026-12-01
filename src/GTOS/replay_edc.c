/* Replay file header check: the EDC over the header, kept in the header. */
#include <sys/types.h>
#include <stdio.h>
#include "replay_file.h"
unsigned int calc_edc();

void replay_header_set_edc(ReplayFileHeader *header)
{
    int edc;

    printf("---- replay file set edc ----\n");
    header->edc = 0;
    edc = calc_edc(header, sizeof(ReplayFileHeader));
    header->edc = edc;
    printf("    header edc<%x>\n", edc);
}

int replay_header_verify_edc(ReplayFileHeader *header)
{
    int edc;
    int result;

    printf("---- replay file all load ----\n");
    edc = header->edc;
    header->edc = 0;
    if (edc == calc_edc(header, sizeof(ReplayFileHeader))) {
        header->edc = edc;
        printf("    header edc<%x>\n", edc);
        result = 0;
    } else {
        printf("    header edc error.\n");
        result = -1;
    }
    return result;
}

#if defined(VERSION_US) || defined(VERSION_EU)
char *k_gtos_course_id_strs_normal[9] = {
    "testline", "mountain", "short", "shortway", "autumn", "test_in2", "highway", "circuit", 0
};
char *k_gtos_course_id_strs_hifi[4] = {
    "hifi_shortway", "hifi_highway", "hifi_outbahn", 0
};
#endif
