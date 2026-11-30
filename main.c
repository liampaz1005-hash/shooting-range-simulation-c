#include <stdio.h>
#include <stdlib.h>
#include "simulation.h"
#include "io_manager.h"

int main() {
    int keep_running = 1;

    while (keep_running) {
        double max_time = 0.0;
        int targets_count = 0, mentors_count = 0;

        if (loadConfig(&max_time, &targets_count, &mentors_count) == NULL) { // loading stats from config
            return 1;
        }

        printf("\n==================================================\n");
        printf("       IDF SHOOTING RANGE SIMULATION (DES)        \n");
        printf("==================================================\n\n");

        printf("Loading configuration from config.txt...\n");
        printf("Maximum time for the range: %.2f mins\n", max_time);
        printf("Total number of targets: %d\n", targets_count);
        printf("Total number of mentors: %d\n\n", mentors_count);

        Soldier** matrix = (Soldier*)malloc(3 * sizeof(Soldier));
        for (int i = 0; i < 3; i++) {
            matrix[i] = (Soldier*)malloc(50 * sizeof(Soldier)); // allocate matrix for 3 platoons
        }
        int counts[3] = { 0, 0, 0 };

        loadSoldiers(matrix, counts);

        printf("Loading data from soldiers.txt...\n"); // prints the amount of soldiers in each platoon
        printf("Successfully loaded soldiers:\n");
        printf("- Platoon 1: %d\n", counts[0]);
        printf("- Platoon 2: %d\n", counts[1]);
        printf("- Platoon 3: %d\n\n", counts[2]);

        runSimulation(max_time, targets_count, mentors_count, matrix, counts); // starts the simulations

        for (int i = 0; i < 3; i++) {
            free(matrix[i]);
        }
        free(matrix);

        // options menu for updating config.txt and re-running the program or EXIT
        int choice;
        printf("\n==================================================\n");
        printf("1. Update parameters (Edit config.txt) and run again\n");
        printf("2. Exit\n");
        printf("Select option: ");

        // checks for eligel output
        if (scanf("%d", &choice) != 1) {
            printf("Invalid input, enter a valid number.\n");
            while (getchar() != '\n');
            printf("Press Enter to try again.");
            while (getchar() != '\n');
            continue;
        }

        if (choice == 2) {
            keep_running = 0;
            printf("Exiting Simulation Engine\n");
        }
        else if (choice == 1) {
            double new_time;
            int new_targets, new_mentors;
            printf("\n--- UPDATE PARAMETERS ---\n");

            printf("Enter Max Time (e.g. 20.0): ");
            if (scanf("%lf", &new_time) != 1) {
                printf("Invalid input! Restarting menu...\n");
                while (getchar() != '\n');
                continue;
            }

            printf("Enter Number of Targets: ");
            if (scanf("%d", &new_targets) != 1) {
                printf("Invalid input! Restarting menu...\n");
                while (getchar() != '\n');
                continue;
            }

            printf("Enter Number of Mentors: ");
            if (scanf("%d", &new_mentors) != 1) {
                printf("Invalid input! Restarting menu...\n");
                while (getchar() != '\n');
                continue;
            }

            updateConfig(new_time, new_targets, new_mentors);
        }
        else {
            printf("Invalid option. Please select 1 or 2.\n");
        }
    }

    return 0;
}