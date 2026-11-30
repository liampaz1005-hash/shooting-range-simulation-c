#include <stdio.h>
#include "improve.h"

#define SHOOTING_TIME 10.0 // זמן ירי קבוע לכולם

void printOptimizationSuggestions(int unfinished_soldiers, double max_sim_time, int total_targets, int total_mentors) {
    printf("\n==================================================\n");
    printf("             OPTIMIZATION SUGGESTIONS             \n");
    printf("==================================================\n");
    if (unfinished_soldiers == 0) {
        printf("All soldiers finished on time\n");
    }
    else {
        printf("%d soldiers did not manage to shoot.\n", unfinished_soldiers);
        printf("To improve efficiency, consider the following:\n\n");

        // caclculates the number of free targets by calculating the mentors times 2
        int active_lanes = total_targets;
        if (total_mentors * 2 < total_targets) {
            active_lanes = total_mentors * 2;
        }
        if (active_lanes == 0) active_lanes = 1; // defends from deviding in 0

        // count how many rounds are left
        int extra_waves = (unfinished_soldiers + active_lanes - 1) / active_lanes;
        double extra_time = extra_waves * SHOOTING_TIME;

        if (max_sim_time <= SHOOTING_TIME) {
            printf("TARGETS:adding targets wont help.\n", max_sim_time);
            printf("TIME: add at least %.2f mins (add %.2f mins).\n", max_sim_time + extra_time, extra_time);
        }
        else {
            // checks if the amount of mentors and targets required
            int mentors_needed = (unfinished_soldiers + 1) / 2; // handles odd int numbers devided by 2 by adding +1
            printf("TARGETS: add at least %d more targets and %d more mentors.\n", unfinished_soldiers, mentors_needed);
            printf("TIME: Alternatively, allocate at least %.2f mins (add %.2f mins).\n", max_sim_time + extra_time, extra_time);
        }
    }
    printf("==================================================\n");
}