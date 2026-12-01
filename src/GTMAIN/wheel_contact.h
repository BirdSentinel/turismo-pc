#ifndef GTMAIN_WHEEL_CONTACT_H
#define GTMAIN_WHEEL_CONTACT_H

#include "car_physics.h"

#define WHEEL_QUERY_SCRATCHPAD 0x1f800004

void probe_wheel_surfaces(CarSlot *cars, int count);
void update_wheel_contacts(CarSlot *cars, int count);

#endif
