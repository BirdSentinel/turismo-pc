void trade_draw();
void trade_poll_card();
void trade_update_state();

void trade_event(int event)
{
    trade_poll_card();
    trade_update_state(event);
    trade_draw(event);
}
