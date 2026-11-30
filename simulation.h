#ifndef SIMULATION_H
#define SIMULATION_H

#include "entities.h"
#include "events.h"
#include "linked_list.h"

#define SHOOTING_TIME 10.0 

void handleArrival(SimulationEvent* e, SoldierQueue* q, EventList* fel, Target* targets, int total_targets, Mentor* mentors, int total_mentors, double* current_time, int* finished_count);
void handleEndShooting(SimulationEvent* e, SoldierQueue* q, EventList* fel, Target* targets, int total_targets, Mentor* mentors, int total_mentors, double* current_time, int* finished_count, int finished_squad_counts[3]);
void runSimulation(double max_sim_time, int total_targets, int total_mentors, Soldier** matrix, int counts[3]);

#endif