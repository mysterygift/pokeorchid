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

// its argument, in VAR_0x8004
#define PLANT_DOOR_OF_STATION   0
#define PLANT_DOOR_OF_HALL      1
#define PLANT_DOOR_OF_LIFT      2

// PowerPlant_ReadBreaker, in VAR_RESULT
#define PLANT_BREAKER_CONNECT   0
#define PLANT_BREAKER_CUT       1
#define PLANT_BREAKER_LEAVE     2 // it's all over, and the line is live

// PowerPlant_ReadBlock, in VAR_RESULT
#define PLANT_BLOCK_ARC         0
#define PLANT_BLOCK_ARC_OUT     1
#define PLANT_BLOCK_DOOR_DOWN   2
#define PLANT_BLOCK_DOOR_UP     3
#define PLANT_BLOCK_WEDGED      4
#define PLANT_BLOCK_DEAD        5 // Shelly is beaten

#endif // GUARD_CONSTANTS_POWER_PLANT_H
