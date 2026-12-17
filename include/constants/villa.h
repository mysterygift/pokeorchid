#ifndef GUARD_CONSTANTS_VILLA_H
#define GUARD_CONSTANTS_VILLA_H

// Villa de Pula's rooms (docs/orchid/battle_resort.md), in the order of their slots in gSaveBlock1Ptr->secretBases
enum VillaRoom
{
    VILLA_HALL,
    VILLA_LOUNGE,
    VILLA_BEDROOM,
    VILLA_TROPHY_ROOM,
    VILLA_ROOM_COUNT,
};

#define VILLA_FIRST_SLOT       SECRET_BASES_SHARED
#define VILLA_FURNISHED_PIECES 8 // out of the 16 a room holds
#define VILLA_ROOMS_FOR_PARTY  2

#endif // GUARD_CONSTANTS_VILLA_H
