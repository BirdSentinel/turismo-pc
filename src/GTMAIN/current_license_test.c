#include "license_test_info.h"

extern struct LicenseTestInfo *k_gtmain_license_test_tables[3];

extern unsigned char g_gtmain_active_series_or_license_class;
extern unsigned char g_gtmain_active_round_or_license_test;

struct LicenseTestInfo *current_license_test(void)
{
    int test = g_gtmain_active_round_or_license_test;

    /* kept: the plain form compiles differently; cause not established */
    return (struct LicenseTestInfo *)(test * 24 + (int)k_gtmain_license_test_tables[g_gtmain_active_series_or_license_class]);
}
