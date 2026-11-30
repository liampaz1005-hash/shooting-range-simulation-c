#include <stdlib.h>
#include "linked_list.h"

// enteres soldier into the  waiting queue
void enqueue(SoldierQueue* q, Soldier* s) {
    s->next = NULL;
    if (q->tail == NULL) {
        q->head = q->tail = s;
    }
    else {
        q->tail->next = s;
        q->tail = s;
    }
}

// dequeue soldier from the waiting line
Soldier* dequeue(SoldierQueue* q) {
    if (q->head == NULL) return NULL;
    Soldier* s = q->head;
    q->head = q->head->next;
    if (q->head == NULL) q->tail = NULL;
    return s;
}

// free waiting line
void freeSoldierQueue(SoldierQueue* q) {
    while (q->head != NULL) {
        Soldier* temp = q->head;
        q->head = q->head->next;
        free(temp);
    }
    q->tail = NULL;
}