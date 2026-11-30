#ifndef LINKED_LIST_H
#define LINKED_LIST_H

#include "entities.h"

// fifo wait in line queue
typedef struct {
    Soldier* head;
    Soldier* tail;
} SoldierQueue;

void enqueue(SoldierQueue* q, Soldier* s);
Soldier* dequeue(SoldierQueue* q);
void freeSoldierQueue(SoldierQueue* q);

#endif