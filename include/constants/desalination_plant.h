#ifndef GUARD_CONSTANTS_DESALINATION_PLANT_H
#define GUARD_CONSTANTS_DESALINATION_PLANT_H

// VAR_DESALINATION_STORY
#define DESALINATION_NOT_THERE  0
#define DESALINATION_AT_GATE    1 // Haru has seen the staff marched inside, and is getting them out
#define DESALINATION_IN_HALL    2 // Haru has caught up in the boiler hall
#define DESALINATION_GONE       3 // it has just blown up, and everybody is outside
#define DESALINATION_OVER       4

// BoilerHall_SetLight, in VAR_0x8004
#define BOILER_HALL_LOW         0 // as you walk in: cold, and half the lamps off
#define BOILER_HALL_RED         1 // Boiler 2 is the only lamp

// ValveHall_Turn, in VAR_RESULT: where the water goes now
#define VALVE_HALL_NOTHING      0
#define VALVE_HALL_SALT_TRAP    1
#define VALVE_HALL_BOILER_FED   2

#endif // GUARD_CONSTANTS_DESALINATION_PLANT_H
