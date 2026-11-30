#include <stdlib.h>
#include "events.h"

// starts an event and put the info inside the variables
void scheduleEvent(EventList* fel, double time, EventType type, Soldier* s, Target* tgt, Mentor* mnt) {
    SimulationEvent* new_event = (SimulationEvent*)malloc(sizeof(SimulationEvent));
    new_event->time = time;
    new_event->type = type;
    new_event->soldier = s;
    new_event->target = tgt;
    new_event->mentor = mnt;
    new_event->next = NULL;

    if (fel->head == NULL || fel->head->time > time) {
        new_event->next = fel->head;
        fel->head = new_event;
    }
    else {
        SimulationEvent* curr = fel->head;
        while (curr->next != NULL && curr->next->time <= time) {
            curr = curr->next;
        }
        new_event->next = curr->next;
        curr->next = new_event;
    }
}

// free current list
void freeEventList(EventList* fel) {
    while (fel->head != NULL) {
        SimulationEvent* temp = fel->head;
        fel->head = fel->head->next;
        free(temp);
    }
}