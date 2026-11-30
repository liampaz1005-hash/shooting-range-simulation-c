include <stdio.h>
#include <string.h>
#include "io_manager.h"

// load configurations from file
int loadConfig(double* max_time, int* targets_count, int* mentors_count) {
    FILE* config_file = fopen("config.txt", "r");
    if (!config_file) {
        printf("Error: Cannot find config.txt\n");
        return 0;
    }
    fscanf(config_file, "%lf %d %d", max_time, targets_count, mentors_count);
    fclose(config_file);
    return 1;
}

// override config stats from file to new from user
void updateConfig(double new_time, int new_targets, int new_mentors) {
    FILE* config_file = fopen("config.txt", "w");
    if (config_file) {
        fprintf(config_file, "%.2f %d %d\n", new_time, new_targets, new_mentors);
        fclose(config_file);
        printf("Parameters updated successfully in config.txt!\n");
    }
}

// load soldiers and platoon nums from file
int loadSoldiers(Soldier** matrix, int counts[3]) {
    FILE* soldiers_file = fopen("soldiers.txt", "r");
    if (!soldiers_file) return 0;

    char line[100];
    int id_counter = 1;

    while (fgets(line, sizeof(line), soldiers_file)) {
        char name[MAX_NAME];
        int squad_id;

        if (sscanf(line, "%s %d", name, &squad_id) == 2) { // sscanf returns number of parametes found if it found a name and number it return 2 and starts the process
            if (squad_id >= SQUAD_1 && squad_id <= SQUAD_3) {
                int idx = squad_id - 1;
                matrix[idx][counts[idx]].id = id_counter++;
                strcpy(matrix[idx][counts[idx]].name, name);
                matrix[idx][counts[idx]].squad = squad_id;
                matrix[idx][counts[idx]].next = NULL;
                counts[idx]++;
            }
        }
    }
    fclose(soldiers_file);
    return 1;
}