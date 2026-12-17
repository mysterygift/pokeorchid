#ifndef GUARD_CONSTANTS_POWER_PLANT_H
#define GUARD_CONSTANTS_POWER_PLANT_H

// VAR_POWER_PLANT_STORY (docs/orchid/power_plant.md)
#define POWER_PLANT_CALM        0
#define POWER_PLANT_MO_BEATEN   1 // the bang is waiting outside Senoko Gym
#define POWER_PLANT_BANG        2 // the plant has gone dark
#define POWER_PLANT_MO_SPOKEN   3 // Mo has explained the boards
#define POWER_PLANT_HALL        4 // inside the Generating Hall
#define POWER_PLANT_SHELLY      5 // Shelly is beaten
#define POWER_PLANT_SAVED       6

// PowerPlant_ReadBoard, in VAR_RESULT
#define PLANT_BOARD_NOT_NEEDED  0 // before the bang, or after it's all over
#define PLANT_BOARD_NO_POWER    1
#define PLANT_BOARD_SWITCH_ON   2
#define PLANT_BOARD_CUT         3

// PowerPlant_StartTurbine, in VAR_RESULT
#define PLANT_TURBINE_STARTED   0
#define PLANT_TURBINE_TURNING   1
#define PLANT_TURBINE_CALM      2

// PowerPlant_ReadDoor, in VAR_RESULT
#define PLANT_DOOR_LOCKED       0 // an ordinary day
#define PLANT_DOOR_NO_POWER     1
#define PLANT_DOOR_OPEN         2

#endif // GUARD_CONSTANTS_POWER_PLANT_H
