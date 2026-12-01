#ifndef GTMAIN_MC_EVENTS_H
#define GTMAIN_MC_EVENTS_H

/* Each handler sets its own bit of the pending card-event flags:
   HwCARD events in the low nibble, SwCARD events in the high one. */
void mc_set_event_flag(unsigned short flag);

void mc_hw_ioe(void);
void mc_hw_error(void);
void mc_hw_timeout(void);
void mc_hw_new_card(void);
void mc_sw_ioe(void);
void mc_sw_error(void);
void mc_sw_timeout(void);
void mc_sw_new_card(void);

void mc_open_events(void);
void mc_close_events(void);

#endif
