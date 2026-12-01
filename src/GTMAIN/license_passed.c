unsigned char *license_group_ranks(void);
int license_group_test_count(void);

int license_earlier_tests_passed(void)
{
    unsigned char *medals = license_group_ranks();
    int count = license_group_test_count();
    int i;
    for (i = 0; i < count - 1; i++) {
        if (medals[i] == 0) {
            return 0;
        }
    }
    return 1;
}
