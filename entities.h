#ifndef ENTITIES_H
#define ENTITIES_H

#define MAX_NAME 50

// defines Platoon number
typedef enum {
    SQUAD_1 = 1,
    SQUAD_2 = 2,
    SQUAD_3 = 3
} SquadType;

// soldier qullities
typedef struct Soldier {
    int id;
    char name[MAX_NAME];
    SquadType squad;
    struct Soldier* next;
} Soldier;

// Target qullities
typedef struct Target {
    int id;
    int is_occupied; // occupied = 1, free = 0
} Target;

// mentro qullities
typedef struct Mentor {
    int id;
    int current_trainees; // 1/0 free, 2 = occupied
} Mentor;

#endif
