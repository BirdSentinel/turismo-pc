#ifndef GTMENU_VS_SCREEN_H
#define GTMENU_VS_SCREEN_H

#include "mc_request.h"

/* A player's game data as read from their memory card: the garage's car count and its 96-byte cars. */
typedef struct {
    unsigned char lead_padding[14];
    short count;
    unsigned char between_count_and_cars_padding[400];
    unsigned char cars[100][96];
    unsigned char tail_padding[1064];
} VsGarage;

/* A player's step through the VS screen, which also picks its status line. */
enum {
    VS_CHOOSE_CAR,
    VS_CARD_ERROR,
    VS_CHOOSE_GEAR,
    VS_CHOSEN,
    VS_QUIT,
    VS_TO_COURSE,
    VS_CHECK_CARD,
    VS_READ_CARD,
    VS_CHECK_DATA
};

/* The message shown in VS_CARD_ERROR. */
enum {
    VS_ERROR_NONE,
    VS_ERROR_NO_CARD,
    VS_ERROR_CARD_IO,
    VS_ERROR_UNFORMATTED,
    VS_ERROR_READ,
    VS_ERROR_CORRUPT,
    VS_ERROR_NO_DATA,
    VS_ERROR_NO_CARS
};

/* Paired fields are per player; player 0 reads memory card 1. */
typedef struct {
    short input_delay;      /* drawn frames left before pad input is taken */
    short button[2];        /* two-button choice: 0 YES or START, 1 EXIT */
    short top[2];           /* first garage row shown */
    short selection;        /* index of the page's VS_C1..VS_CA command */
    short transmission[2];  /* 0 AT, 1 MT */
    short car_index[2];     /* garage row under the cursor */
    short card;             /* player whose card is read next */
    MemoryCardRequest request;
    short state[2];
    short error[2];
    VsGarage garages[2];
    short frame;
} VsState;

extern unsigned char *g_gtmenu_vs_save_buf_ptr;

void vs_screen_open(void);

#endif
