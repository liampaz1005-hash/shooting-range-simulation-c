#ifndef IO_MANAGER_H
#define IO_MANAGER_H

#include "entities.h"

int loadConfig(double* max_time, int* targets_count, int* mentors_count);
void updateConfig(double new_time, int new_targets, int new_mentors);
int loadSoldiers(Soldier** matrix, int counts[3]);

#endif