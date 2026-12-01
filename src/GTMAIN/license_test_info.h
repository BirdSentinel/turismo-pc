#ifndef GTMAIN_LICENSE_TEST_INFO_H
#define GTMAIN_LICENSE_TEST_INFO_H

struct LicenseTestInfo {
    int mode;
    int time_limit;
    const char *car;
    const char *course;
#if defined(VERSION_US) || defined(VERSION_EU)
    int test_index;
#else
    const char **description;
#endif
    int transmission_briefing;
};

struct LicenseTestInfo *current_license_test(void);

#endif
