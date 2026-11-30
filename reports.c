#include <stdio.h>
#include "reports.h"

void printFinalReport(double current_time, int total_soldiers, int finished_count, int counts[3], int finished_squad_counts[3]) {
    printf("\n==================================================\n");
    printf("             SIMULATION FINAL REPORT              \n");
    printf("==================================================\n");
    printf("Total Simulation Time:      %5.2f mins\n", current_time);
    printf("Total Soldiers Arrived:     %d\n", total_soldiers);
    printf("Soldiers Finished Shooting: %d\n", finished_count);
    printf("Soldiers Left Behind:       %d\n", total_soldiers - finished_count);

    // checks and prints how many soldiers did not manage to shoot from each Platoon
    int unfinished = total_soldiers - finished_count;
    if (unfinished > 0) {
        printf("\n* Note on unfinished soldiers per squad:\n");
        for (int i = 0; i < 3; i++) {
            int left_in_squad = counts[i] - finished_squad_counts[i];
            if (left_in_squad > 0) {
                printf("  - Squad %d: %d soldiers did not finish shooting.\n", i + 1, left_in_squad);
            }
        }
    }
    printf("==================================================\n");
}

void exportResultsToFile(double current_time, int total_soldiers, int finished_count) { // prints stats into result file and confirms if it was saved sucsesfully
    FILE* res_file = fopen("simulation_results.txt", "w");
    if (res_file != NULL) {
        fprintf(res_file, "Total Simulation Time: %.2f mins\n", current_time);
        fprintf(res_file, "Soldiers Finished: %d / %d\n", finished_count, total_soldiers);
        fclose(res_file);
        printf("\nReport successfully saved to file: simulation_results.txt\n");
    }
}