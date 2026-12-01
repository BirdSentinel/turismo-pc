/* Course basenames used by the result panels, in original .rdata order. */
const char result_course_circuit[8] = "circuit";
const char result_course_highway[8] = "highway";
const char result_course_test_in2[12] = "test_in2";
const char result_course_autumn[8] = "autumn";
const char result_course_shortway[12] = "shortway";
const char result_course_short[8] = "short";
const char result_course_mountain[12] = "mountain";
const char result_course_testline[12] = "testline";
const char result_course_hifi_outbahn[16] = "hifi_outbahn";
const char result_course_hifi_highway[16] = "hifi_highway";
const char result_course_hifi_shortway[16] = "hifi_shortway";

int strncmp(char *, char *, int);

char *strip_arcade_course_prefix(char *a0)
{
    if (strncmp(a0, "ARCADE ", 7) == 0) {
        a0 += 7;
    }
    return a0;
}
#if defined(VERSION_US) || defined(VERSION_EU)
asm("\t.globl\tdisp_set_clear_color\ndisp_set_clear_color = strip_arcade_course_prefix\n");
#endif
