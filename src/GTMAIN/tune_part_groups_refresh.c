void tune_group_refresh_labels();
void tune_part_groups_refresh(void)
{
    int v1;

    v1 = 0;
    do {
        tune_group_refresh_labels(v1);
        ++v1;
    } while ((unsigned char)(v1 < 4) != 0);
}
