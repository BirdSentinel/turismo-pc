/* Whether the three flags a license-gated entry checks before showing NEED-CHAMP.HTM are all set. */
int get_race_trophy_us(int);

int champ_requirement_met(void)
{
    int ret = 0;

    if (get_race_trophy_us(0) == 1 && get_race_trophy_us(1) == 1) {
        ret = get_race_trophy_us(2) == 1;
    }
    return ret;
}
