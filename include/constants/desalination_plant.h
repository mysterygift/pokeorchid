#ifndef GUARD_CONSTANTS_DESALINATION_PLANT_H
#define GUARD_CONSTANTS_DESALINATION_PLANT_H

// VAR_DESALINATION_STORY
#define DESALINATION_NOT_THERE  0
#define DESALINATION_AT_GATE    1 // Haru has seen the staff marched inside, and is getting them out
#define DESALINATION_IN_HALL    2 // Haru has caught up in the boiler hall
#define DESALINATION_WON        3 // Matt and Courtney are beaten, and Boiler 2 is lit

// ValveHall_Turn, in VAR_RESULT: where the water goes now
#define VALVE_HALL_NOTHING      0
#define VALVE_HALL_SALT_TRAP    1
#define VALVE_HALL_BOILER_FED   2

#endif // GUARD_CONSTANTS_DESALINATION_PLANT_H
