#include "mc_request.h"
#include "menu_event.h"

struct TradeConfirmState {
    short a;
    short b;
    char buf[4];
};
extern struct TradeConfirmState g_gtmenu_trade_selected_opt;
void trade_close(void);

static void trade_accept_start(void)
{
    if (g_gtmenu_trade_selected_opt.a == 0) {
        mc_request_queue_check(g_gtmenu_trade_selected_opt.buf, 4);
        g_gtmenu_trade_selected_opt.b = 1;
    } else {
        trade_close();
    }
}

int trade_set_page();

static void trade_accept_retry(void)
{
    if (g_gtmenu_trade_selected_opt.a == 0) {
        trade_set_page(0);
    } else {
        trade_close();
    }
}

int trade_buy_car();

static void trade_accept_buy(void)
{
    if (g_gtmenu_trade_selected_opt.a == 0) {
        trade_set_page(trade_buy_car());
    } else {
        trade_set_page(3);
    }
}

static void trade_cancel_buy(void)
{
    trade_set_page(3);
}

static void trade_accept_continue(void)
{
    if (g_gtmenu_trade_selected_opt.a == 0) {
        trade_set_page(3);
    } else {
        trade_close();
    }
}

int trade_handle_any_btn();

int trade_event_full(int event)
{
    return trade_handle_any_btn(event, (int)trade_close);
}

struct MenuSelection {
    short delay;
    short option;
    short state;
};

extern char g_gtmenu_trade_input_delay[];

void trade_list_event(MenuEvent *event);
void trade_read_card(void);
void trade_check_data(void);
void trade_handle_choice_pad(MenuEvent *event, void (*adjust)(int), void (*accept)(void), void (*cancel)(void));
void trade_choice_noop(void);
void trade_move_choice(int delta);
static void trade_accept_start(void);
static void trade_accept_retry(void);
static void trade_accept_buy(void);
static void trade_cancel_buy(void);
static void trade_accept_continue(void);
int trade_event_full(int event);

void trade_update_state(MenuEvent *event)
{
    struct MenuSelection *selection = (struct MenuSelection *)g_gtmenu_trade_input_delay;

    if (selection->delay == 0) {
        switch (selection->state) {
        case 0:
            trade_handle_choice_pad(event, trade_move_choice, trade_accept_start, trade_close);
            break;
        case 1:
            trade_read_card();
            break;
        case 2:
            trade_check_data();
            break;
        case 3:
            trade_list_event((MenuEvent *)event);
            break;
        case 4:
            trade_handle_choice_pad(event, trade_move_choice, trade_accept_buy, trade_cancel_buy);
            break;
        case 5:
        case 6:
            trade_handle_choice_pad(event, trade_move_choice, trade_accept_continue, trade_close);
            break;
        case 7:
            trade_event_full((int)event);
            break;
        case 8: {
#if defined(VERSION_US)
            extern void trade_adjust_stub_us(void);
            void (*adjust)(int) = (void (*)(int))trade_adjust_stub_us;
#elif defined(VERSION_EU)
            extern void trade_adjust_stub_eu(void);
            void (*adjust)(int) = (void (*)(int))trade_adjust_stub_eu;
#else
            void (*adjust)(int) = (void (*)(int))trade_choice_noop;
#endif

            trade_handle_choice_pad(event, adjust, trade_close, trade_close);
            break;
        }
        case 9:
        case 10:
        case 11:
        case 12:
        case 13:
        case 14:
            trade_handle_choice_pad(event, trade_move_choice, trade_accept_retry, trade_close);
            break;
        }
    }
}
