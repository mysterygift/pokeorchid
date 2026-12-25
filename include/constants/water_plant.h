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
#define WATER_PLANT_COURTNEY_BEATEN  6 // the work at Kantu Falls stops for good, and the Desalination Plant is being rebuilt by Inka City
#define WATER_PLANT_OPEN             7 // the rebuilt plant at Inka City is running, the limits are over and the Reserve's wells are filled in
#define WATER_PLANT_STAGE_COUNT      8

// VAR_WATER_PETITION: what the player signed. They can change it until WATER_PLANT_APPROVED, and it's kept for good
#define WATER_PETITION_NOT_SIGNED    0
#define WATER_PETITION_FOR           1
#define WATER_PETITION_AGAINST       2

// What WaterPetition_GetResult says once the vote has been counted
#define WATER_PETITION_PASSED        0
#define WATER_PETITION_REFUSED       1

// Whether signing against it stops the plant. FALSE: the vote passes whatever the player signs. The lines for both are written
// (data/scripts/water_petition.pory). Anything later that needs the plant has to ask WaterPetition_GetResult first if this is ever TRUE
#define WATER_PETITION_CAN_STOP_PLANT  FALSE

// W7, Matt's ship. The pump room: where the water ends (MattShip_PumpTurn's VAR_RESULT). The valves start at MATT_SHIP_PUMP_START, and
// each FLAG_MATT_SHIP_VALVE_n turns one from there (dev_scripts/water_plant/w7_ship.py, PUMP_START)
#define MATT_SHIP_PUMP_START         1
#define PUMP_TO_CAP                  0 // a capped end
#define PUMP_TO_BILGE                1 // straight back out into the bilge
#define PUMP_TO_INLET                2 // tank water at the engine's cooling inlet: the watertight door opens
#define PUMP_TO_BALLAST_INLET        3 // the inlet, but through the ballast tanks first: no good to the engine

// The engine room: three generators of 1 each, and what the switchboard's breakers take (MattShip_Power)
#define MATT_SHIP_BREAKER_SHUTTER    0
#define MATT_SHIP_BREAKER_DOOR       1
#define MATT_SHIP_BREAKER_GATE       2
#define MATT_SHIP_BREAKER_LIGHTS     3
#define MATT_SHIP_COST_SHUTTER       3
#define MATT_SHIP_COST_DOOR          1
#define MATT_SHIP_COST_GATE          1
#define MATT_SHIP_COST_LIGHTS        2 // the lights and the galley's cookers, on one breaker

#endif // GUARD_CONSTANTS_WATER_PLANT_H
