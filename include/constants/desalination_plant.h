#ifndef GUARD_CONSTANTS_DESALINATION_PLANT_H
#define GUARD_CONSTANTS_DESALINATION_PLANT_H

// VAR_DESALINATION_STORY
#define DESALINATION_NOT_THERE  0
#define DESALINATION_AT_GATE    1 // Haru has seen the staff marched inside, and is getting them out
#define DESALINATION_IN_HALL    2 // Haru has caught up in the boiler hall
#define DESALINATION_GONE       3 // it has just blown up, and everybody is outside
#define DESALINATION_OVER       4
#define DESALINATION_SEEN_SITE  5 // the view of the crane has played, once WATER_PLANT_COURTNEY_BEATEN
#define DESALINATION_SEEN_OPEN  6 // the view of the new roof has played, once WATER_PLANT_OPEN

// VAR_TEMP_1 on MAP_DESALINATION_PLANT: the view that's still to play, at the top of the drive
#define DESALINATION_VIEW_NONE  0
#define DESALINATION_VIEW_SITE  1
#define DESALINATION_VIEW_OPEN  2

// BoilerHall_SetLight, in VAR_0x8004
#define BOILER_HALL_LOW         0 // as you walk in: cold, and half the lamps off
#define BOILER_HALL_RED         1 // Boiler 2 is the only lamp

// ValveHall_Turn, in VAR_RESULT: where the water goes now
#define VALVE_HALL_NOTHING      0
#define VALVE_HALL_SALT_TRAP    1
#define VALVE_HALL_BOILER_FED   2

#endif // GUARD_CONSTANTS_DESALINATION_PLANT_H
