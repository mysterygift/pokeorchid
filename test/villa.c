#include "global.h"
#include "contest_lobby.h"
#include "cottage.h"
#include "decoration.h"
#include "decoration_inventory.h"
#include "event_data.h"
#include "fieldmap.h"
#include "link.h"
#include "malloc.h"
#include "overworld.h"
#include "pokemon.h"
#include "ribbon_syndicate.h"
#include "secret_base.h"
#include "string_util.h"
#include "text.h"
#include "villa.h"
#include "test/test.h"
#include "constants/characters.h"
#include "constants/decorations.h"
#include "constants/flags.h"
#include "constants/map_groups.h"
#include "constants/metatile_behaviors.h"
#include "constants/moves.h"
#include "constants/species.h"

static const u16 sVillaMaps[VILLA_ROOM_COUNT] =
{
    [VILLA_HALL]        = MAP_BATTLE_RESORT_VILLA_HALL,
    [VILLA_LOUNGE]      = MAP_BATTLE_RESORT_VILLA_LOUNGE,
    [VILLA_BEDROOM]     = MAP_BATTLE_RESORT_VILLA_BEDROOM,
    [VILLA_TROPHY_ROOM] = MAP_BATTLE_RESORT_VILLA_TROPHY_ROOM,
};

static const u16 sSheetFlags[VILLA_ROOM_COUNT] =
{
    FLAG_VILLA_SHEETS_OFF_HALL, FLAG_VILLA_SHEETS_OFF_LOUNGE, FLAG_VILLA_SHEETS_OFF_BEDROOM, FLAG_VILLA_SHEETS_OFF_TROPHY_ROOM,
};

static void EnterMap(u32 map)
{
    gSaveBlock1Ptr->location.mapGroup = MAP_GROUP(map);
    gSaveBlock1Ptr->location.mapNum = MAP_NUM(map);
    gMapHeader = *Overworld_GetMapHeaderByGroupAndId(MAP_GROUP(map), MAP_NUM(map));
    InitMap();
    if (CurMapIsFurnished())
        Cottage_SetUpRoom();
}

static void EmptyVilla(void)
{
    u32 room;

    ClearDecorationInventories();
    ClearSecretBases();
    FlagClear(FLAG_VILLA_KEYS);
    FlagClear(FLAG_VILLA_HAS_VISITORS);
    FlagClear(FLAG_VILLA_PARTY);
    FlagClear(FLAG_RESORT_HAS_SYNDICATE);
    for (room = 0; room < VILLA_ROOM_COUNT; room++)
        FlagSet(sSheetFlags[room]);
}

static void SetOut(struct SecretBase *base, u32 i, u32 decor, u32 x, u32 y)
{
    base->decorations[i] = decor;
    base->decorationPositions[i] = x << 4 | y;
}

TEST("Villa: each room has a slot of its own, and the cottage and everywhere else have the first")
{
    u32 room;

    EmptyVilla();
    for (room = 0; room < VILLA_ROOM_COUNT; room++)
    {
        EnterMap(sVillaMaps[room]);
        EXPECT_EQ(Villa_GetRoom(), room);
        EXPECT(CurMapIsFurnished());
        EXPECT(Cottage_GetBase() == &gSaveBlock1Ptr->secretBases[VILLA_FIRST_SLOT + room]);
    }
    EnterMap(MAP_PINESTAMP_COTTAGE);
    EXPECT(CurMapIsFurnished());
    EXPECT_EQ(Villa_GetRoom(), VILLA_ROOM_COUNT);
    EXPECT(Cottage_GetBase() == &gSaveBlock1Ptr->secretBases[0]);
    EnterMap(MAP_BATTLE_RESORT);
    EXPECT(!CurMapIsFurnished());
    EXPECT(Cottage_GetBase() == &gSaveBlock1Ptr->secretBases[0]);
}

// From any of the doors the player can come in at, with the dust sheets on and off
TEST("Villa: what's built in can be reached, and so can every doorway's step")
{
    u32 room, sheets, i, x, y, fixtures = 0, floor = 0;
    const struct MapEvents *events;

    PARAMETRIZE { room = VILLA_HALL; sheets = FALSE; }
    PARAMETRIZE { room = VILLA_LOUNGE; sheets = FALSE; }
    PARAMETRIZE { room = VILLA_BEDROOM; sheets = FALSE; }
    PARAMETRIZE { room = VILLA_TROPHY_ROOM; sheets = FALSE; }
    PARAMETRIZE { room = VILLA_HALL; sheets = TRUE; }
    PARAMETRIZE { room = VILLA_LOUNGE; sheets = TRUE; }
    PARAMETRIZE { room = VILLA_BEDROOM; sheets = TRUE; }
    PARAMETRIZE { room = VILLA_TROPHY_ROOM; sheets = TRUE; }

    EmptyVilla();
    if (sheets)
        FlagClear(sSheetFlags[room]);
    EnterMap(sVillaMaps[room]);
    for (y = 0; y < gMapHeader.mapLayout->height; y++)
    {
        for (x = 0; x < gMapHeader.mapLayout->width; x++)
        {
            fixtures |= 1 << Cottage_GetFixtureAt(x + MAP_OFFSET, y + MAP_OFFSET);
            // a mat changes nothing, so the only thing that can stop it is the room itself being shut in
            if (Cottage_CheckPlacement(DECOR_GLITTER_MAT, x, y, -1, -1) == COTTAGE_PLACE_FITS)
                floor++;
            EXPECT(Cottage_CheckPlacement(DECOR_GLITTER_MAT, x, y, -1, -1) != COTTAGE_PLACE_IN_WAY);
        }
    }
    EXPECT(floor > 40);
    EXPECT(fixtures & (1 << COTTAGE_FIXTURE_CATALOGUE));
    EXPECT_EQ((fixtures >> COTTAGE_FIXTURE_SHEETS) & 1, sheets);
    EXPECT_EQ((fixtures >> COTTAGE_FIXTURE_BED) & 1, room == VILLA_BEDROOM);
    EXPECT_EQ((fixtures >> COTTAGE_FIXTURE_DOOR_MIDDLE) & 1, room == VILLA_HALL);
    events = gMapHeader.events;
    for (i = 0; i < events->warpCount; i++)
    {
        s32 wx = events->warps[i].x + MAP_OFFSET, wy = events->warps[i].y + MAP_OFFSET;
        u32 behavior = MapGridGetMetatileBehaviorAt(wx, wy);

        EXPECT(behavior == MB_SOUTH_ARROW_WARP || behavior == MB_NON_ANIMATED_DOOR);
        EXPECT_EQ(MapGridGetCollisionAt(wx, wy), 0);
    }
}

TEST("Villa: nothing can be put in front of the hall's doors, or off the edge of a small room")
{
    EmptyVilla();
    EnterMap(MAP_BATTLE_RESORT_VILLA_HALL);
    EXPECT_EQ(Cottage_CheckPlacement(DECOR_FENCE_WIDTH, 2, 2, -1, -1), COTTAGE_PLACE_IN_WAY);
    EXPECT_EQ(Cottage_CheckPlacement(DECOR_FENCE_WIDTH, 7, 2, -1, -1), COTTAGE_PLACE_IN_WAY);
    EXPECT_EQ(Cottage_CheckPlacement(DECOR_FENCE_WIDTH, 12, 2, -1, -1), COTTAGE_PLACE_IN_WAY);
    // the catalogue's stand can be read from either side as well, so it's only shut off with all three taken
    EXPECT_EQ(Cottage_CheckPlacement(DECOR_FENCE_WIDTH, 4, 3, -1, -1), COTTAGE_PLACE_FITS);
    ShowDecorationOnMap(3 + MAP_OFFSET, 2 + MAP_OFFSET, DECOR_FENCE_WIDTH);
    ShowDecorationOnMap(5 + MAP_OFFSET, 2 + MAP_OFFSET, DECOR_FENCE_WIDTH);
    EXPECT_EQ(Cottage_CheckPlacement(DECOR_FENCE_WIDTH, 4, 3, -1, -1), COTTAGE_PLACE_IN_WAY);
    EXPECT_EQ(Cottage_CheckPlacement(DECOR_FENCE_WIDTH, 9, 3, -1, -1), COTTAGE_PLACE_FITS);
    EnterMap(MAP_BATTLE_RESORT_VILLA_BEDROOM); // 12 by 10
    EXPECT_EQ(Cottage_CheckPlacement(DECOR_RAGGED_DESK, 9, 7, -1, -1), COTTAGE_PLACE_FITS);
    EXPECT_EQ(Cottage_CheckPlacement(DECOR_RAGGED_DESK, 10, 7, -1, -1), COTTAGE_PLACE_CANT);
    EXPECT_EQ(Cottage_CheckPlacement(DECOR_FENCE_WIDTH, 3, 10, -1, -1), COTTAGE_PLACE_CANT);
}

TEST("Villa: what's out in one room isn't free to put out in another")
{
    u32 i, decor, found;

    EmptyVilla();
    SetOut(&gSaveBlock1Ptr->secretBases[0], 0, DECOR_SMALL_DESK, 9, 5);
    SetOut(&gSaveBlock1Ptr->secretBases[VILLA_FIRST_SLOT + VILLA_LOUNGE], 3, DECOR_RAGGED_DESK, 3, 6);
    EnterMap(MAP_BATTLE_RESORT_VILLA_HALL);
    for (i = found = 0; Cottage_IsPlacedElsewhere(i, &decor); i++)
        found += decor;
    EXPECT_EQ(found, DECOR_SMALL_DESK + DECOR_RAGGED_DESK);
    EXPECT_EQ(i, (1 + VILLA_ROOM_COUNT) * DECOR_MAX_SECRET_BASE);
    EnterMap(MAP_BATTLE_RESORT_VILLA_LOUNGE); // its own aren't elsewhere
    for (i = found = 0; Cottage_IsPlacedElsewhere(i, &decor); i++)
        found += decor;
    EXPECT_EQ(found, DECOR_SMALL_DESK);
}

TEST("Villa: an old save's friend's base is cleared for the room, and the others are left alone")
{
    struct SecretBase *bases = gSaveBlock1Ptr->secretBases;

    EmptyVilla();
    bases[15].secretBaseId = bases[VILLA_FIRST_SLOT].secretBaseId = 11;
    SetOut(&bases[15], 0, DECOR_SMALL_DESK, 5, 5);
    SetOut(&bases[VILLA_FIRST_SLOT], 0, DECOR_SMALL_DESK, 5, 5);
    SetOut(&bases[0], 0, DECOR_SMALL_DESK, 9, 5);
    EXPECT_EQ(Villa_CountPlaced(VILLA_HALL), 0);
    EnterMap(MAP_BATTLE_RESORT_VILLA_HALL);
    EXPECT_EQ(bases[VILLA_FIRST_SLOT].secretBaseId, 0);
    EXPECT_EQ(bases[VILLA_FIRST_SLOT].decorations[0], DECOR_NONE);
    EXPECT_EQ(bases[15].secretBaseId, 11);
    EXPECT_EQ(bases[15].decorations[0], DECOR_SMALL_DESK);
    EXPECT_EQ(bases[0].decorations[0], DECOR_SMALL_DESK);
}

TEST("Villa: record mixing brings in other people's bases, and never into the villa's slots")
{
    u32 i, mixed;
    struct SecretBase *theirs = AllocZeroed(sizeof(gSaveBlock1Ptr->secretBases) * MAX_LINK_PLAYERS);

    EmptyVilla();
    for (i = 0; i < VILLA_ROOM_COUNT; i++)
        SetOut(&gSaveBlock1Ptr->secretBases[VILLA_FIRST_SLOT + i], 0, DECOR_SMALL_DESK + i, 5, 5);
    for (i = 0; i < SECRET_BASES_COUNT; i++)
    {
        theirs[SECRET_BASES_COUNT + i].secretBaseId = 1 + i;
        theirs[SECRET_BASES_COUNT + i].trainerId[0] = 1 + i;
        theirs[SECRET_BASES_COUNT + i].language = GAME_LANGUAGE;
        theirs[SECRET_BASES_COUNT + i].trainerName[0] = EOS;
    }
    gSaveBlock1Ptr->secretBases[3].registryStatus = 1;
    FlagSet(FLAG_RECEIVED_SECRET_POWER);
    ReceiveSecretBasesData(theirs, sizeof(gSaveBlock1Ptr->secretBases), 0);
    for (i = 1, mixed = 0; i < SECRET_BASES_SHARED; i++)
        mixed += (gSaveBlock1Ptr->secretBases[i].secretBaseId != 0);
    EXPECT(mixed > 4);
    for (i = 0; i < VILLA_ROOM_COUNT; i++)
    {
        EXPECT_EQ(gSaveBlock1Ptr->secretBases[VILLA_FIRST_SLOT + i].decorations[0], DECOR_SMALL_DESK + i);
        EXPECT_EQ(gSaveBlock1Ptr->secretBases[VILLA_FIRST_SLOT + i].secretBaseId, 0);
    }
    Free(theirs);
}

TEST("Villa: the town waits for eight pieces in one room, and for the player to have been away")
{
    u32 i, pieces, away;

    PARAMETRIZE { pieces = 7; away = TRUE; }
    PARAMETRIZE { pieces = 8; away = FALSE; }
    PARAMETRIZE { pieces = 8; away = TRUE; }

    EmptyVilla();
    FlagSet(FLAG_VILLA_KEYS);
    for (i = 0; i < pieces; i++)
        SetOut(&gSaveBlock1Ptr->secretBases[VILLA_FIRST_SLOT + VILLA_BEDROOM], i, DECOR_SMALL_CHAIR, i, 7);
    gLastUsedWarp.mapGroup = MAP_GROUP(MAP_BATTLE_RESORT);
    gLastUsedWarp.mapNum = away ? MAP_NUM(MAP_RESORT_BOARDWALK) : MAP_NUM(MAP_BATTLE_RESORT_VILLA_HALL);
    Villa_EnterTown();
    EXPECT_EQ(FlagGet(FLAG_VILLA_HAS_VISITORS), pieces == 8 && away);
    EXPECT_EQ(FlagGet(FLAG_HIDE_VILLA_VISITORS), !(pieces == 8 && away));
}

TEST("Villa: the dust sheets are only there until they're taken off")
{
    EmptyVilla();
    FlagClear(FLAG_VILLA_SHEETS_OFF_HALL);
    EnterMap(MAP_BATTLE_RESORT_VILLA_HALL);
    EXPECT_EQ(Cottage_GetFixtureAt(2 + MAP_OFFSET, 4 + MAP_OFFSET), COTTAGE_FIXTURE_SHEETS);
    FlagSet(FLAG_VILLA_SHEETS_OFF_HALL);
    EnterMap(MAP_BATTLE_RESORT_VILLA_HALL);
    EXPECT_EQ(Cottage_GetFixtureAt(2 + MAP_OFFSET, 4 + MAP_OFFSET), COTTAGE_FIXTURE_NONE);
}

TEST("Villa: the party needs two furnished rooms, and the Ribbon Syndicate comes once the player's been away")
{
    u32 i, room, rooms;

    PARAMETRIZE { rooms = 1; }
    PARAMETRIZE { rooms = 2; }

    EmptyVilla();
    FlagSet(FLAG_VILLA_KEYS);
    FlagSet(FLAG_VILLA_HAS_VISITORS);
    for (room = 0; room < rooms; room++)
    {
        for (i = 0; i < VILLA_FURNISHED_PIECES; i++)
            SetOut(&gSaveBlock1Ptr->secretBases[VILLA_FIRST_SLOT + room], i, DECOR_SMALL_CHAIR, i, 7);
    }
    Villa_CanHaveParty();
    EXPECT_EQ(gSpecialVar_Result, rooms == 2);

    FlagSet(FLAG_VILLA_PARTY);
    gLastUsedWarp.mapGroup = MAP_GROUP(MAP_BATTLE_RESORT);
    gLastUsedWarp.mapNum = MAP_NUM(MAP_BATTLE_RESORT_VILLA_HALL);
    Villa_EnterTown();
    EXPECT(FlagGet(FLAG_VILLA_PARTY));
    EXPECT(!FlagGet(FLAG_RESORT_HAS_SYNDICATE));
    EXPECT(!FlagGet(FLAG_TEMP_RESORT_HIDE_PARTY));
    gLastUsedWarp.mapNum = MAP_NUM(MAP_RESORT_BOARDWALK);
    Villa_EnterTown();
    EXPECT(!FlagGet(FLAG_VILLA_PARTY));
    EXPECT(FlagGet(FLAG_RESORT_HAS_SYNDICATE));
    EXPECT(FlagGet(FLAG_TEMP_RESORT_HIDE_PARTY));
    Villa_CanHaveParty();
    EXPECT(!gSpecialVar_Result);
}

TEST("Villa: the contest hall waits for all four rooms, and for the player to have been away")
{
    u32 i, room, rooms, away;

    PARAMETRIZE { rooms = 3; away = TRUE; }
    PARAMETRIZE { rooms = 4; away = FALSE; }
    PARAMETRIZE { rooms = 4; away = TRUE; }

    EmptyVilla();
    FlagClear(FLAG_RESORT_HAS_CONTESTS);
    FlagSet(FLAG_VILLA_KEYS);
    for (room = 0; room < rooms; room++)
    {
        for (i = 0; i < VILLA_FURNISHED_PIECES; i++)
            SetOut(&gSaveBlock1Ptr->secretBases[VILLA_FIRST_SLOT + room], i, DECOR_SMALL_CHAIR, i, 7);
    }
    gLastUsedWarp.mapGroup = MAP_GROUP(MAP_BATTLE_RESORT);
    gLastUsedWarp.mapNum = away ? MAP_NUM(MAP_RESORT_BOARDWALK) : MAP_NUM(MAP_BATTLE_RESORT_VILLA_HALL);
    Villa_EnterTown();
    EXPECT_EQ(FlagGet(FLAG_RESORT_HAS_CONTESTS), rooms == 4 && away);
    EXPECT_EQ(FlagGet(FLAG_TEMP_RESORT_HIDE_CONTESTS), !(rooms == 4 && away));
}

TEST("Contest hall: the judge reads out a Pokémon's condition and its moves, and what it says fits in the box")
{
    u8 cool = 255, full = 255;
    u32 sheen, appetite, i;
    u8 value;
    struct Pokemon *mon = &gParties[B_TRAINER_PLAYER][0];

    PARAMETRIZE { sheen = 0;   appetite = CONTEST_APPETITE_LARGE; }
    PARAMETRIZE { sheen = 200; appetite = CONTEST_APPETITE_SMALL; }
    PARAMETRIZE { sheen = 255; appetite = CONTEST_APPETITE_NONE; }

    ZeroPlayerPartyMons();
    CreateMon(mon, SPECIES_WOBBUFFET, 50, 0, OTID_STRUCT_PLAYER_ID);
    value = sheen;
    SetMonData(mon, MON_DATA_COOL, &cool);
    SetMonData(mon, MON_DATA_SHEEN, &value);
    SetMonMoveSlot(mon, MOVE_ICE_BEAM, 0);
    for (i = 1; i < MAX_MON_MOVES; i++)
        SetMonMoveSlot(mon, MOVE_NONE, i);
    gSpecialVar_0x8004 = 0;
    ContestLobby_JudgeMon();
    EXPECT(gSpecialVar_Result);
    EXPECT_EQ(gSpecialVar_0x8005, appetite);
    EXPECT_EQ(StringCompare(gStringVar2, COMPOUND_STRING("Cool 255, Beauty 0, Cute 0,\nSmart 0, Tough 0")), 0);
    EXPECT_EQ(StringCompare(gStringVar3, COMPOUND_STRING("Ice Beam: Beauty")), 0);

    SetMonData(mon, MON_DATA_BEAUTY, &full);
    SetMonData(mon, MON_DATA_CUTE, &full);
    SetMonData(mon, MON_DATA_SMART, &full);
    SetMonData(mon, MON_DATA_TOUGH, &full);
    ContestLobby_JudgeMon();
    EXPECT_LE(GetStringWidth(FONT_NORMAL, gStringVar2, 0), 208);
}

TEST("Contest hall: an Egg can't be judged")
{
    bool32 egg = TRUE;
    struct Pokemon *mon = &gParties[B_TRAINER_PLAYER][0];

    ZeroPlayerPartyMons();
    CreateMon(mon, SPECIES_WOBBUFFET, 50, 0, OTID_STRUCT_PLAYER_ID);
    SetMonData(mon, MON_DATA_IS_EGG, &egg);
    gSpecialVar_0x8004 = 0;
    ContestLobby_JudgeMon();
    EXPECT(!gSpecialVar_Result);
}

TEST("Ribbons: the Syndicate's are counted and read out with the rest, and a contest's ranks are a ribbon each")
{
    u32 held = 0;
    u8 one = 1, two = 2, master = 4;
    struct Pokemon *mon = &gParties[B_TRAINER_PLAYER][0];

    ZeroPlayerPartyMons();
    CreateMon(mon, SPECIES_WOBBUFFET, 50, 0, OTID_STRUCT_PLAYER_ID);
    SetMonData(mon, MON_DATA_CHAMPION_RIBBON, &one);
    SetMonData(mon, MON_DATA_COOL_RIBBON, &two);
    gSpecialVar_0x8004 = 0;
    for (gSpecialVar_0x8005 = 0; gSpecialVar_0x8005 < SYNDICATE_RIBBON_COUNT; gSpecialVar_0x8005++)
    {
        Syndicate_HasRibbon();
        EXPECT(!gSpecialVar_Result);
        Syndicate_GiveRibbon();
        Syndicate_HasRibbon();
        EXPECT(gSpecialVar_Result);
    }
    Syndicate_LookAtMon();
    EXPECT(gSpecialVar_Result);
    EXPECT_EQ(gSpecialVar_0x8006, 3 + SYNDICATE_RIBBON_COUNT);
    EXPECT_EQ(Ribbons_CountKinds(GetMonData(mon, MON_DATA_RIBBONS)), 3 + SYNDICATE_RIBBON_COUNT);

    // another Pokémon's better rank counts, and the same ribbon twice doesn't
    Ribbons_AddTo(&held, GetMonData(mon, MON_DATA_RIBBONS));
    Ribbons_AddTo(&held, GetMonData(mon, MON_DATA_RIBBONS));
    SetMonData(mon, MON_DATA_COOL_RIBBON, &master);
    Ribbons_AddTo(&held, GetMonData(mon, MON_DATA_RIBBONS));
    EXPECT_EQ(Ribbons_CountKinds(held), 5 + SYNDICATE_RIBBON_COUNT);
}

TEST("Ribbons: every one at once can be read out, and each line fits in the box")
{
    u32 i, lines = 1;
    u8 *start = gStringVar4, *end;

    end = Ribbons_WriteList(gStringVar4, 0x7FFFFFF);
    EXPECT(end - gStringVar4 < 900);
    for (i = 0; gStringVar4 + i <= end; i++)
    {
        if (gStringVar4[i] == CHAR_NEWLINE || gStringVar4[i] == CHAR_PROMPT_CLEAR || gStringVar4[i] == EOS)
        {
            bool32 last = (gStringVar4[i] == EOS);

            gStringVar4[i] = EOS;
            EXPECT_LT(GetStringWidth(FONT_NORMAL, start, 0), 208);
            start = &gStringVar4[i + 1];
            if (last)
                break;
            lines++;
        }
    }
    EXPECT_EQ(lines, 12 + 5);
}

TEST("Ribbons: a treatment makes a Pokémon fonder of the player, up to a point")
{
    u8 friendship;
    struct Pokemon *mon = &gParties[B_TRAINER_PLAYER][0];

    PARAMETRIZE { friendship = 100; }
    PARAMETRIZE { friendship = 250; }
    PARAMETRIZE { friendship = 255; }

    ZeroPlayerPartyMons();
    CreateMon(mon, SPECIES_WOBBUFFET, 50, 0, OTID_STRUCT_PLAYER_ID);
    SetMonData(mon, MON_DATA_FRIENDSHIP, &friendship);
    gSpecialVar_0x8004 = 0;
    Syndicate_Treat();
    EXPECT_EQ(gSpecialVar_Result, friendship < 255);
    EXPECT_EQ(GetMonData(mon, MON_DATA_FRIENDSHIP), friendship == 100 ? 140 : 255);
}
