#ifndef GUARD_CONSTANTS_WATER_PLANT_H
#define GUARD_CONSTANTS_WATER_PLANT_H

// VAR_WATER_PLANT_STATE: what follows the Desalination Plant (docs/orchid/water_plant.md). src/water_plant.c moves it, one stage at most each
// time the player enters a town. Tosa is short of water from WATER_PLANT_PETITION until WATER_PLANT_OPEN
#define WATER_PLANT_NONE             0
#define WATER_PLANT_PETITION         1 // the Desalination Plant is gone, and officials want to dig for water
#define WATER_PLANT_APPROVED         2
#define WATER_PLANT_DIGGING          3
#define WATER_PLANT_BUILDING         4
#define WATER_PLANT_WARM_RIVER       5 // the river at Kantu Falls is warm
#define WATER_PLANT_COURTNEY_BEATEN  6
#define WATER_PLANT_OPEN             7 // the limits are over
#define WATER_PLANT_STAGE_COUNT      8

#endif // GUARD_CONSTANTS_WATER_PLANT_H
