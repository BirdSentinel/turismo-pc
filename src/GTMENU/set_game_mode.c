/* Fills the race-start record: game mode, its selection and the two VS cars. */
#include <sys/types.h>
#include <stdio.h>
#include "game_mode.h"
extern char g_gtmenu_launch_game_mode[];
int game_day_advance();
int crt_memcpy();

struct MenuEntry {
    unsigned short number;
    char data[94];
};

struct MenuGameMode {
    char version;
    char mode;
    char course;
    char after_course_reserved;
    char selection;
    char license_test;
    struct MenuEntry players[2];
};


void set_game_mode(int mode, int selection, const void *player1, const void *player2, int option)
{
    struct MenuGameMode *game;

    printf("\ngame mode=");
    game = (struct MenuGameMode *)g_gtmenu_launch_game_mode;
    ((struct MenuGameMode *)g_gtmenu_launch_game_mode)->mode = mode;
    game->version = 2;
    switch (mode) {
    case GAME_MODE_ARCADE:
        printf("ARCADE\n");
        break;
    case GAME_MODE_LICENSE:
        printf("LICENSE\n");
        game->selection = selection;
        game->license_test = option;
        break;
    case GAME_MODE_CHAMPIONSHIP:
        printf("CHAMPIONSHIP\n");
        game->selection = selection;
        break;
    case GAME_MODE_SPECIAL_EVENT:
        printf("SPECIAL_EVENT\n");
        game->course = option;
        break;
    case GAME_MODE_2P_BATTLE:
        printf("2PBATTLE\n");
        game->course = 0;
        game->selection = option;
        crt_memcpy(&game->players[0], player1, sizeof game->players[0]);
        crt_memcpy(&game->players[1], player2, sizeof game->players[1]);
        game->players[0].number++;
        game->players[1].number++;
        game_day_advance(1);
        break;
    case GAME_MODE_TIME_TRIAL:
        printf("T.T. COURSE=%d\n", option);
        game->course = option;
        break;
    case GAME_MODE_HIFI:
        printf("Hifi. COURSE=%d\n", option);
        game->course = option;
        break;
    case GAME_MODE_SAVE_LOAD:
        printf("SAVE & LOAD\n");
        game->course = selection;
        break;
    }
}
