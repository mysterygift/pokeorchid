#ifndef GUARD_COTTAGE_H
#define GUARD_COTTAGE_H

// The farm cottage's room. Positions are in the room unless they say otherwise, and it's never wider or taller than
// a decoration's position can say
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
    COTTAGE_FIXTURE_COUNT, // the last one's only in the way
    COTTAGE_FIXTURE_FIREWOOD = COTTAGE_FIXTURE_COUNT,
    COTTAGE_FIXTURE_NONE,
};

// Cottage_CheckPlacement
enum CottagePlacement
{
    COTTAGE_PLACE_FITS,
    COTTAGE_PLACE_CANT,     // it doesn't go there
    COTTAGE_PLACE_IN_WAY,   // it does, but there'd be no getting past it
};

bool32 CurMapIsCottage(void);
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
