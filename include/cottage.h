#ifndef GUARD_COTTAGE_H
#define GUARD_COTTAGE_H

// The rooms the player furnishes: the farm cottage's, and Villa de Pula's four. Positions are in the room unless they say
// otherwise. This is the most any of them covers, and never more than a decoration's position can say
#define COTTAGE_WIDTH  16
#define COTTAGE_HEIGHT 12
#define COTTAGE_CELLS  (COTTAGE_WIDTH * COTTAGE_HEIGHT)

// What's in a cell, for Cottage_IsWayClear
enum CottageCell
{
    COTTAGE_CELL_BLOCKED,
    COTTAGE_CELL_OPEN,
    COTTAGE_CELL_DOOR,
    COTTAGE_CELL_FIXTURES, // and one for each of these:
};

// What's built in, and has to stay within reach
enum CottageFixture
{
    COTTAGE_FIXTURE_CATALOGUE,
    COTTAGE_FIXTURE_BED,
    COTTAGE_FIXTURE_TABLE,
    COTTAGE_FIXTURE_KITCHEN,
    COTTAGE_FIXTURE_DOOR_LEFT,   // from the villa's hall to its other rooms
    COTTAGE_FIXTURE_DOOR_MIDDLE,
    COTTAGE_FIXTURE_DOOR_RIGHT,
    COTTAGE_FIXTURE_COUNT, // the rest are only in the way
    COTTAGE_FIXTURE_FIREWOOD = COTTAGE_FIXTURE_COUNT,
    COTTAGE_FIXTURE_SHEETS,
    COTTAGE_FIXTURE_WINDOW,
    COTTAGE_FIXTURE_BOOKS,
    COTTAGE_FIXTURE_RIBBONS,
    COTTAGE_FIXTURE_PRIZES,
    COTTAGE_FIXTURE_NONE,
};

// Cottage_CheckPlacement
enum CottagePlacement
{
    COTTAGE_PLACE_FITS,
    COTTAGE_PLACE_CANT,     // it doesn't go there
    COTTAGE_PLACE_IN_WAY,   // it does, but there'd be no getting past it
};

bool32 CurMapIsFurnished(void);
struct SecretBase *Cottage_GetBase(void);
bool32 Cottage_IsPlacedElsewhere(u32 i, u32 *decor);
void Cottage_SetUpRoom(void);
bool32 Cottage_IsWayClear(const u8 *cells, s32 playerX, s32 playerY);
u32 Cottage_CheckPlacement(u32 decor, s32 x, s32 y, s32 playerX, s32 playerY);
enum CottageFixture Cottage_GetFixtureAt(s32 mapX, s32 mapY);
const u8 *Cottage_GetInteractedScript(s32 mapX, s32 mapY);
void Cottage_ClaimBase(void);
void Cottage_PackAway(void);
u32 Cottage_CountPlaced(void);

// callnative
void Cottage_EnterRoom(void);
void Cottage_CountFurniture(void);
void Cottage_PackEverything(void);
void Cottage_HideDoll(void);
void Cottage_DebugFurniture(void);

#endif // GUARD_COTTAGE_H
