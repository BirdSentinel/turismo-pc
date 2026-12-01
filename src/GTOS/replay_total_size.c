/* Size of the held replays as saved: player 2's follows in a 2P battle. */
#include "game_mode.h"
#include "replay.h"

int replay_total_size(void)
{
    int first;
    int second;

    first = replay_size(&replays[0]);
    second = 0;
    if (replays[0].mode == GAME_MODE_2P_BATTLE) {
        second = replay_size(&replays[1]);
    }
    return first + second;
}
