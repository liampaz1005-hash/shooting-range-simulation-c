#ifndef EVENTS_H
#define EVENTS_H

#include "entities.h"

// event types
typedef enum {
    EVENT_ARRIVAL,
    EVENT_END_SHOOTING
}
EventType;

// struct for fel event
typedef struct SimulationEvent {
    double time;
    EventType type;
    Soldier* soldier;
    Target* target;
    Mentor* mentor;
    struct SimulationEvent* next;
} SimulationEvent;

// linked list for the FEL line
typedef struct {
    SimulationEvent* head;
} EventList;

void scheduleEvent(EventList* fel, double time, EventType type, Soldier* s, Target* tgt, Mentor* mnt);
void freeEventList(EventList* fel);

#endif
