# Military Shooting Range & Resource Simulation (C)

Discrete-event simulation written in C modeling a military shooting range with trainee arrival/waiting queues, instructor-to-trainee capacity constraints, target occupancy, simulation reporting, and resource optimization suggestions.

## Architecture & Modules
- **Simulation & Event Engine (`simulation.c`, `simulation.h`, `events.c`, `events.h`):** Manages a time-sorted Future Event List (FEL) handling arrival and end-of-shooting events.
- **Data Structures (`linked_list.c`, `linked_list.h`, `entities.h`):** Implements a FIFO waiting queue and models soldiers (grouped by squad), targets, and mentors.
- **I/O & Configuration (`io_manager.c`, `io_manager.h`, `config.txt`, `soldiers.txt`):** Loads simulation parameters and soldier rosters from input files.
- **Reports & Optimization (`reports.c`, `reports.h`, `improve.c`, `improve.h`):** Generates run summaries and calculates time, target, or mentor adjustments when trainees remain unserved.
