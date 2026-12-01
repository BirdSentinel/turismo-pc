#ifndef CHAMPIONSHIP_STAGE_H
#define CHAMPIONSHIP_STAGE_H

enum ChampionshipStage {
    CHAMP_STAGE_QUALIFY = 0,
    CHAMP_STAGE_FINAL = 1,
    CHAMP_STAGE_PIT_MENU = 2
};

int setup_championship_stage(int stage);

#endif
