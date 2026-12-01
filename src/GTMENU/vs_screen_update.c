/* The VS screen's memory-card reads, one player at a time, and its per-frame update. */
#include "mc_request.h"
#include "vs_screen.h"

int save_checksum_ok(unsigned char *);
void save_unpack_car_ids(void *);
void crt_memcpy(void *, void *, int);
void vs_card_failed(VsState *, int);

void vs_read_card(VsState *vs)
{
    int player = vs->card;
    int state = vs->state[player];
    int error = vs->error[player];
    register void *mc __asm__("$4") = &vs->request;

    switch (state) {
    case VS_CHECK_CARD:
        vs->button[player] = 0;
        vs->top[player] = 0;
        vs->car_index[player] = 0;
        mc_request_queue_check(mc, player * 4);
        state = VS_READ_CARD;
        error = VS_ERROR_NONE;
        break;
    case VS_READ_CARD:
#ifdef VERSION_US
        switch (mc_request_read(mc, "BASCUS-94194GT", g_gtmenu_vs_save_buf_ptr, 5)) {
#elif defined(VERSION_EU)
        switch (mc_request_read(mc, "BESCES-00984GT", g_gtmenu_vs_save_buf_ptr, 5)) {
#else
        switch (mc_request_read(mc, "BISCPS-10045GT", g_gtmenu_vs_save_buf_ptr, 5)) {
#endif
        case 2:
            state = VS_CARD_ERROR;
            error = VS_ERROR_READ;
            break;
        case 1:
            state = VS_CARD_ERROR;
            error = VS_ERROR_NO_DATA;
            break;
        default:
            state = VS_CHECK_DATA;
            error = VS_ERROR_NONE;
            break;
        }
        break;
    case VS_CHECK_DATA: {
        unsigned char *hdr = g_gtmenu_vs_save_buf_ptr + 512;
        VsGarage *garage = (VsGarage *)(g_gtmenu_vs_save_buf_ptr + 524);
        if (save_checksum_ok(hdr) == 0) {
            __asm__("");
            state = VS_CARD_ERROR;
            error = VS_ERROR_CORRUPT;
        } else {
            save_unpack_car_ids(g_gtmenu_vs_save_buf_ptr + 512);
            crt_memcpy(&vs->garages[player], garage, 11080);
            if (garage->count == 0) {
                state = VS_CARD_ERROR;
                error = VS_ERROR_NO_CARS;
            } else {
                state = VS_CHOOSE_CAR;
            }
        }
        break;
    }
    }
    vs->state[player] = state;
    vs->error[player] = error;
    if (state < VS_QUIT) {
        __asm__("");
        if (state >= 0) {
            vs->card = player ^ 1;
        }
    }
}

void vs_card_failed(VsState *vs, int status)
{
    int player;
    int state;
    int error;

    player = vs->card;
    state = vs->state[player];
    error = VS_ERROR_READ;
    if (state >= 0) {
        if (state < VS_CHECK_CARD) {
            goto done;
        }
        if (state == VS_CHECK_DATA) {
            goto store;
        }
    }
    switch (status) {
    case 3:
        error = VS_ERROR_NO_CARD;
        break;
    case 5:
        error = VS_ERROR_UNFORMATTED;
        break;
    case 2:
        error = VS_ERROR_CARD_IO;
        break;
    }
store:
    vs->state[player] = VS_CARD_ERROR;
    vs->error[player] = error;
done:
    mc_request_finish(&vs->request);
}

int vs_screen_close();

void vs_screen_update(VsState *vs)
{
    int status;
    int quit;
    MemoryCardRequest *req = &vs->request;

    if (req->state == MC_REQUEST_IDLE) {
        vs_read_card(vs);
    } else {
        switch (status = mc_request_poll(req)) {
        case 2: case 3: case 5:
            vs_card_failed(vs, status);
            /* fall through */
        case 1:
            vs_read_card(vs);
            break;
        }
    }
    quit = 0;
    switch (vs->state[0]) {
    case VS_QUIT:
        quit = 1;
        break;
    case VS_CHOOSE_CAR: case VS_CARD_ERROR: case VS_CHOOSE_GEAR: case VS_CHOSEN: case VS_TO_COURSE:
        break;
    default:
        return;
    }
    switch (vs->state[1]) {
    case VS_QUIT:
        quit = 1;
        break;
    case VS_CHOOSE_CAR: case VS_CARD_ERROR: case VS_CHOOSE_GEAR: case VS_CHOSEN: case VS_TO_COURSE:
        break;
    default:
        return;
    }
    if (quit) {
        vs_screen_close();
    }
    if (*(int *)vs->state == (VS_CHOSEN << 16 | VS_CHOSEN)) {
        vs->state[0] = VS_TO_COURSE;
        vs->state[1] = VS_TO_COURSE;
        vs->button[0] = 0;
    }
}
