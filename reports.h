#ifndef REPORTS_H
#define REPORTS_H

void printFinalReport(double current_time, int total_soldiers, int finished_count, int counts[3], int finished_squad_counts[3]);
void exportResultsToFile(double current_time, int total_soldiers, int finished_count);

#endif