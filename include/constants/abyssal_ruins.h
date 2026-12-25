#ifndef GUARD_CONSTANTS_ABYSSAL_RUINS_H
#define GUARD_CONSTANTS_ABYSSAL_RUINS_H

// Written by dev_scripts/eight_island/install_ruins.py, for src/abyssal_ruins.c: where things are in the chambers

#define RUINS_RING_X 8 // the Still Room's ring: x, y, its 3 x 3
#define RUINS_RING_Y 8
#define RUINS_WALK_PATH {{9, 12}, {9, 11}, {9, 10}, {8, 10}, {7, 10}, {7, 9}, {7, 8}, {7, 7}, {7, 6}, {8, 6}, {9, 6}, {10, 6}, {11, 6}, {12, 6}, {12, 5}, {12, 4}, {11, 4}, {10, 4}, {9, 4}, {9, 3}}
#define RUINS_WALK_START_X 9
#define RUINS_WALK_START_Y 13
#define RUINS_STONES {{6, 8}, {14, 8}}
#define RUINS_CURRENT_X 9 // where the current from the Treasury leaves you, in the Gate Hall
#define RUINS_CURRENT_Y 12

// the day's twelve spots: map, object, spot, its three squares
#define RUINS_SPOTS { \
    {MAP_ABYSSAL_RUINS_GATE_HALL, LOCALID_RUINS_SPOT_1, 1, {{2, 4}, {8, 8}, {5, 7}}}, \
    {MAP_ABYSSAL_RUINS_GATE_HALL, LOCALID_RUINS_SPOT_2, 2, {{18, 4}, {12, 8}, {18, 11}}}, \
    {MAP_ABYSSAL_RUINS_RUBBLE_HALL, LOCALID_RUINS_SPOT_3, 3, {{3, 8}, {16, 11}, {8, 11}}}, \
    {MAP_ABYSSAL_RUINS_STILL_ROOM, LOCALID_RUINS_SPOT_4, 4, {{3, 10}, {15, 9}, {12, 11}}}, \
    {MAP_ABYSSAL_RUINS_DARK_GALLERY, LOCALID_RUINS_SPOT_5, 5, {{2, 9}, {21, 12}, {12, 3}}}, \
    {MAP_ABYSSAL_RUINS_WALK, LOCALID_RUINS_SPOT_6, 6, {{13, 5}, {6, 8}, {10, 11}}}, \
    {MAP_ABYSSAL_RUINS_GUARDIANS_HALL, LOCALID_RUINS_SPOT_7, 7, {{2, 8}, {8, 12}, {3, 13}}}, \
    {MAP_ABYSSAL_RUINS_GUARDIANS_HALL, LOCALID_RUINS_SPOT_8, 8, {{18, 8}, {12, 12}, {19, 13}}}, \
    {MAP_ABYSSAL_RUINS_ECHO_HALLS, LOCALID_RUINS_SPOT_9, 9, {{2, 4}, {14, 4}, {5, 10}}}, \
    {MAP_ABYSSAL_RUINS_OLDEST_DOOR, LOCALID_RUINS_SPOT_10, 10, {{2, 8}, {14, 8}, {5, 11}}}, \
    {MAP_ABYSSAL_RUINS_ALTAR, LOCALID_RUINS_SPOT_11, 11, {{5, 13}, {2, 15}, {8, 15}}}, \
    {MAP_ABYSSAL_RUINS_ALTAR, LOCALID_RUINS_SPOT_12, 12, {{17, 13}, {20, 15}, {14, 15}}} \
}

#endif // GUARD_CONSTANTS_ABYSSAL_RUINS_H
