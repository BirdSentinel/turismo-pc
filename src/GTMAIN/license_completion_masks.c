int license_group_ranks();

int license_group_completion_masks(void)
{
    unsigned char *entries;
    int nonzero_mask;
    int rank3_mask;
    int i;

    entries = (unsigned char *)license_group_ranks();
    rank3_mask = 0;
    nonzero_mask = 0;
    for (i = 0; i < 8; i++, entries++) {
        int value = *entries;
        int bit = 1 << i;

        if (value != 0) {
            if (value == 3) {
                rank3_mask |= bit;
            }
            nonzero_mask |= bit;
        }
    }
    return nonzero_mask | (rank3_mask << 16);
}
