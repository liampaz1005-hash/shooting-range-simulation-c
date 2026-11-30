#include <stdio.h>
#include <stdlib.h>
#include "simulation.h"
#include "reports.h"
#include "improve.h"

// looks for free target and mentor then makes a soldier start shooting, if there arent any free targets/mentors the soldier enters the queue
void handleArrival(SimulationEvent* e, SoldierQueue* q, EventList* fel, Target* targets, int total_targets, Mentor* mentors, int total_mentors, double* current_time, int* finished_count) {
    Target* available_target = NULL;
    Mentor* available_mentor = NULL;

    for (int i = 0; i < total_targets; i++) {
        if (targets[i].is_occupied == 0) { available_target = &targets[i]; break; }
    }
    for (int i = 0; i < total_mentors; i++) {
        if (mentors[i].current_trainees < 2) { available_mentor = &mentors[i]; break; }
    }

    if (available_target != NULL && available_mentor != NULL) {
        available_target->is_occupied = 1;
        available_mentor->current_trainees++;
        printf("[T = %5.2f]: Soldier %s (P.%d) took Target ID %d under Mentor ID %d.\n", *current_time, e->soldier->name, e->soldier->squad, available_target->id, available_mentor->id);
        scheduleEvent(fel, *current_time + SHOOTING_TIME, EVENT_END_SHOOTING, e->soldier, available_target, available_mentor);
    }
    else {
        printf("[T = %5.2f]: Soldier %s (P.%d) placed in waiting queue.\n", *current_time, e->soldier->name, e->soldier->squad);
        enqueue(q, e->soldier);
    }
}

// mark target and mentor as unoccupied and updates the amount of soldiers that finished shooting
void handleEndShooting(SimulationEvent* e, SoldierQueue* q, EventList* fel, Target* targets, int total_targets, Mentor* mentors, int total_mentors, double* current_time, int* finished_count, int finished_squad_counts[3]) {
    e->target->is_occupied = 0;
    e->mentor->current_trainees--;
    (*finished_count)++;

    finished_squad_counts[e->soldier->squad - 1]++;

    printf("[T = %5.2f]: Soldier %s (P.%d) finished zeroing successfully and left.\n", *current_time, e->soldier->name, e->soldier->squad);

    Soldier* next_soldier = dequeue(q);
    if (next_soldier != NULL) {
        e->target->is_occupied = 1;
        e->mentor->current_trainees++;
        printf("[T = %5.2f]: Soldier %s (P.%d) pulled from queue to Target ID %d under Mentor ID %d.\n", *current_time, next_soldier->name, next_soldier->squad, e->target->id, e->mentor->id);
        scheduleEvent(fel, *current_time + SHOOTING_TIME, EVENT_END_SHOOTING, next_soldier, e->target, e->mentor);
    }
}

// resets all of the variables to 0, allocates targets and mentors, then runs the simulation
void runSimulation(double max_sim_time, int total_targets, int total_mentors, Soldier** matrix, int counts[3]) {
    EventList fel = { NULL };
    SoldierQueue queue = { NULL, NULL };
    double current_time = 0.0;
    int finished_count = 0;
    int finished_squad_counts[3] = { 0, 0, 0 };
    int total_soldiers = counts[0] + counts[1] + counts[2];

    Target* targets = (Target*)malloc(total_targets * sizeof(Target));
    for (int i = 0; i < total_targets; i++) {
        targets[i].id = i + 1; targets[i].is_occupied = 0;
    }

    Mentor* mentors = (Mentor*)malloc(total_mentors * sizeof(Mentor));
    for (int i = 0; i < total_mentors; i++) {
        mentors[i].id = i + 1; mentors[i].current_trainees = 0;
    }

    printf("--- Simulation Engine Started ---\n");

    for (int squad = 0; squad < 3; squad++) {
        for (int i = 0; i < counts[squad]; i++) {
            printf("[T = %5.2f]: Soldier %s (P.%d) arrived at the range.\n", 0.0, matrix[squad][i].name, matrix[squad][i].squad);
            scheduleEvent(&fel, 0.0, EVENT_ARRIVAL, &matrix[squad][i], NULL, NULL);
        }
    }

    while (fel.head != NULL && current_time <= max_sim_time) {
        SimulationEvent* current_event = fel.head;
        if (current_event->time > max_sim_time) break;

        fel.head = fel.head->next;
        current_time = current_event->time;

        if (current_event->type == EVENT_ARRIVAL) {
            handleArrival(current_event, &queue, &fel, targets, total_targets, mentors, total_mentors, &current_time, &finished_count);
        }
        else if (current_event->type == EVENT_END_SHOOTING) {
            handleEndShooting(current_event, &queue, &fel, targets, total_targets, mentors, total_mentors, &current_time, &finished_count, finished_squad_counts);
        }
        free(current_event);
    }

    printf("[T = %5.2f]: Range closed! Time limit reached.\n", max_sim_time);
    printf("--- Simulation Engine Ended ---\n");

    // transfer data to functions who made reports
    printFinalReport(current_time, total_soldiers, finished_count, counts, finished_squad_counts);
    exportResultsToFile(current_time, total_soldiers, finished_count);
    printOptimizationSuggestions(total_soldiers - finished_count, max_sim_time, total_targets, total_mentors);

    freeEventList(&fel);
    free(targets);
    free(mentors);
}