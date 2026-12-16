#include "global.h"
#include "allotment.h"
#include "clock.h"
#include "data.h"
#include "event_data.h"
#include "event_object_movement.h"
#include "fake_rtc.h"
#include "item.h"
#include "mail.h"
#include "malloc.h"
#include "money.h"
#include "overworld.h"
#include "pokedex.h"
#include "pokemon.h"
#include "pokemon_storage_system.h"
#include "random.h"
#include "ranch.h"
#include "rtc.h"
#include "save.h"
#include "string_util.h"
#include "text.h"
#include "test/test.h"
#include "constants/allotment.h"
#include "constants/items.h"
#include "constants/moves.h"
#include "constants/ranch.h"
#include "constants/region_map_sections.h"
#include "constants/species.h"

#define RANCH (&gSaveBlock3Ptr->ranch)

static struct Pokemon *PartyMon(u32 slot)
{
    return &gParties[B_TRAINER_PLAYER][slot];
}

// With a paddock, and nobody in it
static struct Ranch *StartRanch(void)
{
    Allotment_DebugReset();
    Ranch_DebugReset();
    Ranch_DebugOpen();
    ZeroPlayerPartyMons();
    SetMoney(&gSaveBlock1Ptr->money, 0);
    Ranch_BuyPaddock(TRUE);
    return RANCH;
}

static void SetParty(u32 slot, u32 species)
{
    CreateRandomMonWithIVs(PartyMon(slot), species, 20, USE_RANDOM_IVS);
    CalculatePlayerPartyCount();
}

// Straight into the herd, with a second Pokémon in the party to battle
static u32 Leave(u32 species)
{
    SetParty(0, SPECIES_WOBBUFFET);
    SetParty(1, species);
    return Ranch_LeaveMon(1);
}

static void SetIVs(u32 animal, u32 iv, u32 friendship)
{
    u32 i;
    u8 value = iv;

    for (i = 0; i < NUM_STATS; i++)
        SetBoxMonData(Ranch_GetMon(animal), MON_DATA_HP_IV + i, &value);
    value = friendship;
    SetBoxMonData(Ranch_GetMon(animal), MON_DATA_FRIENDSHIP, &value);
}

static u32 GetFriendship(u32 animal)
{
    return GetBoxMonData(Ranch_GetMon(animal), MON_DATA_FRIENDSHIP);
}

static bool32 Contains(const u8 *text, const u8 *find)
{
    u32 length = StringLength(find);

    for (; *text != EOS; text++)
    {
        if (StringCompareN(text, find, length) == 0)
            return TRUE;
    }
    return FALSE;
}

// Line breaks can fall anywhere, so they're spaces here
static const u8 *Report(void)
{
    u32 i;

    Ranch_GetPhoneReport(gStringVar4);
    for (i = 0; gStringVar4[i] != EOS; i++)
    {
        if (gStringVar4[i] == CHAR_NEWLINE || gStringVar4[i] == CHAR_PROMPT_CLEAR || gStringVar4[i] == CHAR_PROMPT_SCROLL)
            gStringVar4[i] = CHAR_SPACE;
    }
    return gStringVar4;
}

// ---------------------------------------------------------------- the save

TEST("Ranch: it's after the allotments in the save, the herd is the last thing in the PC, and both fit")
{
    EXPECT_EQ(sizeof(struct RanchAnimal), 4);
    EXPECT_EQ(sizeof(struct BoxPokemon), 80);
    EXPECT_EQ(sizeof(struct Ranch), 216);
    EXPECT_EQ(offsetof(struct SaveBlock3, ranch), offsetof(struct SaveBlock3, allotment) + sizeof(struct Allotment));
    EXPECT_EQ(offsetof(struct PokemonStorage, herd), offsetof(struct PokemonStorage, fusions) + sizeof(gPokemonStoragePtr->fusions));
    EXPECT_EQ(sizeof(struct PokemonStorage), offsetof(struct PokemonStorage, herd) + RANCH_HERD_COUNT * sizeof(struct BoxPokemon));
    EXPECT_LE(sizeof(struct PokemonStorage), (SECTOR_ID_PKMN_STORAGE_END - SECTOR_ID_PKMN_STORAGE_START + 1) * SECTOR_DATA_SIZE);
    EXPECT_LE(sizeof(struct SaveBlock3), SAVE_BLOCK_3_CHUNK_SIZE * NUM_SECTORS_PER_SLOT);
}

TEST("Ranch: a save from before it has a closed road, no paddock and nobody in the herd")
{
    u32 animal;

    Allotment_DebugReset();
    memset(RANCH, 0, sizeof(*RANCH));
    memset(gPokemonStoragePtr->herd, 0, sizeof(gPokemonStoragePtr->herd)); // what's past the end of an old save reads as
    EXPECT_EQ(Ranch_CountHerd(), 0);
    EXPECT_EQ(Ranch_GetCapacity(), 0);
    EXPECT(!Ranch_IsRoadOpen());
    EXPECT_EQ(Ranch_CheckRoad(), RANCH_ROAD_LAND);
    EXPECT_EQ(Ranch_GetQuestState(), RANCH_QUEST_NOT_SET);
    Ranch_NewDay(400);
    EXPECT_EQ(RANCH->feed, 0);
    for (animal = 0; animal < RANCH_HERD_COUNT; animal++)
        EXPECT(!Ranch_IsHere(animal));
    Ranch_ChooseOutside();
    EXPECT_EQ(RANCH->outside[0], 0);
    EXPECT(!Ranch_TryRing());
}

TEST("Ranch: clearing the PC for a new game clears the herd")
{
    StartRanch();
    ASSUME(Leave(SPECIES_WOOLOO) != RANCH_NONE);
    ResetPokemonStorageSystem();
    EXPECT_EQ(Ranch_CountHerd(), 0);
}

TEST("Ranch: whatever changes the herd is marked as unsaved until the PC's sectors are written")
{
    StartRanch();
    Ranch_WasSaved();
    EXPECT(!Ranch_IsUnsaved());
    ASSUME(Leave(SPECIES_WOOLOO) == 0);
    EXPECT(Ranch_IsUnsaved());
    Ranch_WasSaved();
    EXPECT(Ranch_TakeMon(0));
    EXPECT(Ranch_IsUnsaved());
}

// ---------------------------------------------------------------- in and out

TEST("Ranch: a Pokémon comes back exactly as it went in")
{
    static const u16 sSpecies[] = {SPECIES_WOOLOO, SPECIES_MAREEP_DELTA, SPECIES_MILTANK, SPECIES_GROWLITHE_HISUI, SPECIES_PONYTA_GALAR, SPECIES_TAUROS_PALDEA_AQUA, SPECIES_OINKOLOGNE_F, SPECIES_BLISSEY};
    static const u8 sName[] = _("Dumpling");
    struct Pokemon *before = Alloc(sizeof(*before));
    u32 i, species = 0, animal, value;
    u8 byte;
    u16 half;

    for (i = 0; i < ARRAY_COUNT(sSpecies); i++)
        PARAMETRIZE { species = sSpecies[i]; }
    StartRanch();
    SetParty(0, SPECIES_WOBBUFFET);
    CreateRandomMonWithIVs(PartyMon(1), species, 37, USE_RANDOM_IVS);
    SetMonData(PartyMon(1), MON_DATA_NICKNAME, sName);
    half = MOVE_TACKLE, SetMonData(PartyMon(1), MON_DATA_MOVE1, &half);
    half = MOVE_REST, SetMonData(PartyMon(1), MON_DATA_MOVE3, &half);
    byte = 3, SetMonData(PartyMon(1), MON_DATA_PP1, &byte);
    byte = 0, SetMonData(PartyMon(1), MON_DATA_PP3, &byte);
    byte = 0xE4, SetMonData(PartyMon(1), MON_DATA_PP_BONUSES, &byte);
    half = ITEM_LEFTOVERS, SetMonData(PartyMon(1), MON_DATA_HELD_ITEM, &half);
    byte = 77, SetMonData(PartyMon(1), MON_DATA_HP_EV, &byte);
    byte = 252, SetMonData(PartyMon(1), MON_DATA_SPEED_EV, &byte);
    byte = 31, SetMonData(PartyMon(1), MON_DATA_ATK_IV, &byte);
    byte = 0, SetMonData(PartyMon(1), MON_DATA_FRIENDSHIP, &byte);
    byte = TRUE, SetMonData(PartyMon(1), MON_DATA_IS_SHINY, &byte);
    byte = TRUE, SetMonData(PartyMon(1), MON_DATA_CHAMPION_RIBBON, &byte);
    byte = 2, SetMonData(PartyMon(1), MON_DATA_COOL_RIBBON, &byte);
    value = BALL_LUXURY, SetMonData(PartyMon(1), MON_DATA_POKEBALL, &value);
    CalculateMonStats(PartyMon(1));
    half = 9, SetMonData(PartyMon(1), MON_DATA_HP, &half); // hurt, and poisoned
    value = STATUS1_POISON, SetMonData(PartyMon(1), MON_DATA_STATUS, &value);
    CalculatePlayerPartyCount();
    *before = *PartyMon(1);

    animal = Ranch_LeaveMon(1);
    EXPECT_EQ(animal, 0);
    EXPECT_EQ(CalculatePlayerPartyCount(), 1);
    EXPECT_EQ(memcmp(&before->box, Ranch_GetMon(animal), sizeof(before->box)), 0);
    EXPECT(Ranch_TakeMon(animal));
    EXPECT_EQ(CalculatePlayerPartyCount(), 2);
    EXPECT(!Ranch_IsHere(animal));

    EXPECT_EQ(memcmp(&before->box, &PartyMon(1)->box, sizeof(before->box)), 0);
    EXPECT_EQ(GetMonData(PartyMon(1), MON_DATA_SPECIES), species);
    EXPECT_EQ(GetMonData(PartyMon(1), MON_DATA_LEVEL), 37);
    EXPECT_EQ(GetMonData(PartyMon(1), MON_DATA_HP), 9);
    EXPECT_EQ(GetMonData(PartyMon(1), MON_DATA_STATUS), STATUS1_POISON);
    EXPECT_EQ(GetMonData(PartyMon(1), MON_DATA_PP1), 3);
    EXPECT_EQ(GetMonData(PartyMon(1), MON_DATA_PP3), 0);
    EXPECT_EQ(GetMonData(PartyMon(1), MON_DATA_HELD_ITEM), ITEM_LEFTOVERS);
    EXPECT(GetMonData(PartyMon(1), MON_DATA_IS_SHINY));
    for (i = MON_DATA_MAX_HP; i <= MON_DATA_SPDEF; i++)
    {
        EXPECT_EQ(GetMonData(PartyMon(1), i), GetMonData(before, i));
    }
    Free(before);
}

TEST("Ranch: nobody's copied or lost, whichever order they come and go in")
{
    u32 i, slot, seen, total;
    u32 personalities[6];

    StartRanch();
    for (i = 0; i < 6; i++)
    {
        SetParty(i, i == 0 ? SPECIES_WOBBUFFET : SPECIES_MILTANK);
        personalities[i] = GetMonData(PartyMon(i), MON_DATA_PERSONALITY);
    }
    for (i = 0; i < 400; i++)
    {
        if (Random() % 2)
            Ranch_LeaveMon(Random() % PARTY_SIZE);
        else
            Ranch_TakeMon(Random() % RANCH_HERD_COUNT);
        EXPECT_EQ(CalculatePlayerPartyCount() + Ranch_CountHerd(), 6);
    }
    for (i = 0; i < 6; i++)
    {
        seen = 0, total = 0;
        for (slot = 0; slot < CalculatePlayerPartyCount(); slot++)
            seen += (GetMonData(PartyMon(slot), MON_DATA_PERSONALITY) == personalities[i]), total++;
        for (slot = 0; slot < RANCH_HERD_COUNT; slot++)
            seen += (Ranch_IsHere(slot) && GetBoxMonData(Ranch_GetMon(slot), MON_DATA_PERSONALITY) == personalities[i]), total++;
        EXPECT_EQ(seen, 1);
    }
    EXPECT_EQ(total, CalculatePlayerPartyCount() + RANCH_HERD_COUNT);
}

TEST("Ranch: it won't take an egg, mail, a Pokémon that doesn't belong, or the last one that can battle")
{
    u16 item = ITEM_ORANGE_MAIL, hp = 0;
    u8 egg = TRUE;

    StartRanch();
    SetParty(0, SPECIES_MILTANK);
    EXPECT_EQ(Ranch_CheckMon(0), RANCH_LAST_TO_BATTLE);
    EXPECT_EQ(Ranch_LeaveMon(0), RANCH_NONE);
    SetParty(1, SPECIES_WOBBUFFET);
    EXPECT_EQ(Ranch_CheckMon(0), RANCH_CAN_COME);
    EXPECT_EQ(Ranch_CheckMon(1), RANCH_NOT_FOR_RANCH);
    SetMonData(PartyMon(1), MON_DATA_HP, &hp); // the other one's fainted
    EXPECT_EQ(Ranch_CheckMon(0), RANCH_LAST_TO_BATTLE);
    SetParty(1, SPECIES_WOBBUFFET);
    SetMonData(PartyMon(1), MON_DATA_IS_EGG, &egg); // or an egg
    EXPECT_EQ(Ranch_CheckMon(0), RANCH_LAST_TO_BATTLE);
    EXPECT_EQ(Ranch_CheckMon(1), RANCH_NOT_AN_EGG);
    SetParty(1, SPECIES_WOBBUFFET);
    SetMonData(PartyMon(0), MON_DATA_HELD_ITEM, &item);
    EXPECT_EQ(Ranch_CheckMon(0), RANCH_HAS_MAIL);
    EXPECT_EQ(Ranch_LeaveMon(0), RANCH_NONE);
    EXPECT_EQ(Ranch_CountHerd(), 0);
    EXPECT_EQ(CalculatePlayerPartyCount(), 2);
}

TEST("Ranch: six fit in the first paddock, and the party has to have room to take one back")
{
    u32 i;

    StartRanch();
    for (i = 0; i < 6; i++)
        EXPECT_EQ(Leave(SPECIES_COMBEE), i);
    SetParty(1, SPECIES_COMBEE);
    EXPECT_EQ(Ranch_CheckMon(1), RANCH_NO_ROOM);
    EXPECT_EQ(Ranch_LeaveMon(1), RANCH_NONE);
    for (i = 0; i < PARTY_SIZE; i++)
        SetParty(i, SPECIES_WOBBUFFET);
    EXPECT_EQ(Ranch_CheckTake(0), RANCH_PARTY_FULL);
    EXPECT(!Ranch_TakeMon(0));
    EXPECT_EQ(Ranch_CountHerd(), 6);
    EXPECT_EQ(Ranch_CheckTake(7), RANCH_NOBODY_THERE);
}

// ---------------------------------------------------------------- care and what they make

TEST("Ranch: every Pokémon that can stay walks about in the paddock in a 32 by 32 picture")
{
    u32 species, count = 0;

    for (species = 1; species < NUM_SPECIES; species++)
    {
        const struct ObjectEventGraphicsInfo *info;

        if (Ranch_GetWork(species) == RANCH_WORK_NONE)
            continue;
        count++;
        info = SpeciesToGraphicsInfo(species, FALSE, FALSE);
        EXPECT_EQ(info->width, 32);
        EXPECT_EQ(info->height, 32);
        EXPECT(gSpeciesInfo[species].overworldPalette != NULL);
        EXPECT(gSpeciesInfo[species].overworldShinyPalette != NULL);
    }
    EXPECT_EQ(count, 36);
}

TEST("Ranch: better IVs and more friendship make more stars, from one to five")
{
    u32 iv, stars, last = 0;

    StartRanch();
    ASSUME(Leave(SPECIES_MILTANK) == 0);
    SetIVs(0, 0, 0);
    EXPECT_EQ(Ranch_GetStars(0), 1);
    SetIVs(0, 31, 255);
    EXPECT_EQ(Ranch_GetStars(0), RANCH_STARS_MAX);
    for (iv = 0; iv <= 31; iv++)
    {
        SetIVs(0, iv, 100);
        stars = Ranch_GetStars(0);
        EXPECT_GE(stars, last);
        last = stars;
    }
    SetIVs(0, 16, 0);
    stars = Ranch_GetStars(0);
    SetIVs(0, 16, 255);
    EXPECT_GT(Ranch_GetStars(0), stars);
}

TEST("Ranch: five stars make 1.8 times what two do")
{
    u32 i, two = 0, five = 0;

    StartRanch();
    ASSUME(Leave(SPECIES_MILTANK) == 0);
    RANCH->feed = 99;
    for (i = 0; i < 40; i++)
    {
        SetIVs(0, 10, 70);
        ASSUME(Ranch_GetStars(0) == 2);
        Ranch_NewDay(1);
        two += RANCH->animals[0].produce;
        RANCH->animals[0].produce = 0;
    }
    RANCH->feed = 99;
    for (i = 0; i < 40; i++)
    {
        SetIVs(0, 31, 250);
        Ranch_NewDay(1);
        five += RANCH->animals[0].produce;
        RANCH->animals[0].produce = 0;
    }
    EXPECT_EQ(two, 40);
    EXPECT_EQ(five, 72);
}

TEST("Ranch: one that isn't fed makes nothing and sulks, and that's all")
{
    StartRanch();
    ASSUME(Leave(SPECIES_WOOLOO) == 0);
    SetIVs(0, 16, 80);
    Ranch_NewDay(1);
    EXPECT_EQ(RANCH->animals[0].produce + 0, 0);
    EXPECT(RANCH->animals[0].hungry);
    EXPECT_EQ(GetFriendship(0), 77);
    Ranch_NewDay(365);
    EXPECT_EQ(GetFriendship(0), 70);
    EXPECT(Ranch_IsHere(0));
    EXPECT_EQ(GetBoxMonData(Ranch_GetMon(0), MON_DATA_SPECIES), SPECIES_WOOLOO);
    SetIVs(0, 16, 20); // it isn't given any for being ignored, either
    Ranch_NewDay(1);
    EXPECT_EQ(GetFriendship(0), 20);
}

TEST("Ranch: Deng feeds them out of the bin, one feed each a day, and stops when it's empty")
{
    u32 i;

    StartRanch();
    for (i = 0; i < 3; i++)
        Leave(SPECIES_WOOLOO);
    RANCH->feed = 7;
    Ranch_NewDay(1);
    EXPECT_EQ(RANCH->feed, 4);
    Ranch_CareFor(0, RANCH_CARE_FEED); // what the player's done isn't done again
    EXPECT_EQ(RANCH->feed, 3);
    Ranch_NewDay(1);
    EXPECT_EQ(RANCH->feed, 1);
    Ranch_NewDay(1);
    EXPECT_EQ(RANCH->feed, 0);
    EXPECT_EQ(RANCH->animals[0].hungry + RANCH->animals[1].hungry + RANCH->animals[2].hungry, 2);
}

TEST("Ranch: feeding and brushing work once a day, and brushing makes friends")
{
    StartRanch();
    ASSUME(Leave(SPECIES_WOOLOO) == 0);
    SetIVs(0, 16, 100);
    EXPECT_EQ(Ranch_CareFor(0, RANCH_CARE_FEED), RANCH_CARE_NO_FEED);
    RANCH->feed = 5;
    EXPECT_EQ(Ranch_CareFor(0, RANCH_CARE_FEED), RANCH_CARE_DONE);
    EXPECT_EQ(Ranch_CareFor(0, RANCH_CARE_FEED), RANCH_CARE_ALREADY);
    EXPECT_EQ(RANCH->feed, 4);
    EXPECT_EQ(Ranch_CareFor(0, RANCH_CARE_BRUSH), RANCH_CARE_DONE);
    EXPECT_EQ(Ranch_CareFor(0, RANCH_CARE_BRUSH), RANCH_CARE_ALREADY);
    EXPECT_EQ(GetFriendship(0), 103);
    Ranch_NewDay(1);
    EXPECT_EQ(Ranch_CareFor(0, RANCH_CARE_BRUSH), RANCH_CARE_DONE);
    SetIVs(0, 16, 254);
    Ranch_NewDay(1);
    Ranch_CareFor(0, RANCH_CARE_BRUSH);
    EXPECT_EQ(GetFriendship(0), 255);
}

TEST("Ranch: what doesn't fit in the store waits on the animal, and it stops when it can't carry any more")
{
    StartRanch();
    ASSUME(Leave(SPECIES_WOOLOO) == 0);
    SetIVs(0, 31, 255);
    RANCH->feed = 99;
    Ranch_NewDay(30);
    EXPECT_EQ(RANCH->animals[0].produce + 0, 6);
    EXPECT_EQ(Ranch_GetRemark(0), RANCH_REMARK_FULL);
    gSaveBlock3Ptr->allotment.goods[ALLOTMENT_GOOD_WOOL] = Allotment_GetStoreLimit() - 2;
    EXPECT_EQ(Ranch_Collect(0), 2);
    EXPECT_EQ(RANCH->animals[0].produce + 0, 4);
    EXPECT_EQ(Ranch_Collect(0), 0);
    gSaveBlock3Ptr->allotment.goods[ALLOTMENT_GOOD_WOOL] = 0;
    EXPECT_EQ(Ranch_Collect(0), 4);
    EXPECT_EQ(gSaveBlock3Ptr->allotment.goods[ALLOTMENT_GOOD_WOOL], 4);
}

TEST("Ranch: Honey and mushrooms go into the Bag")
{
    StartRanch();
    ASSUME(Leave(SPECIES_COMBEE) == 0);
    ASSUME(Leave(SPECIES_LECHONK) == 1);
    RANCH->animals[0].produce = 3;
    RANCH->animals[1].produce = 4;
    RemoveBagItem(ITEM_HONEY, CountTotalItemQuantityInBag(ITEM_HONEY));
    RemoveBagItem(ITEM_TINY_MUSHROOM, CountTotalItemQuantityInBag(ITEM_TINY_MUSHROOM));
    RemoveBagItem(ITEM_BIG_MUSHROOM, CountTotalItemQuantityInBag(ITEM_BIG_MUSHROOM));
    EXPECT_EQ(Ranch_CollectAll(), 7);
    EXPECT_EQ(CountTotalItemQuantityInBag(ITEM_HONEY), 3);
    EXPECT_EQ(CountTotalItemQuantityInBag(ITEM_TINY_MUSHROOM) + CountTotalItemQuantityInBag(ITEM_BIG_MUSHROOM), 4);
}

TEST("Ranch: a Pokémon that herds saves walking round, as long as it isn't hungry")
{
    StartRanch();
    ASSUME(Leave(SPECIES_WOOLOO) == 0);
    EXPECT(!Ranch_HasHerder());
    ASSUME(Leave(SPECIES_LILLIPUP) == 1);
    EXPECT(Ranch_HasHerder());
    Ranch_NewDay(1);
    EXPECT(!Ranch_HasHerder());
}

TEST("Ranch: up to six are out at once, of up to four kinds, and the same ones all day")
{
    static const u16 sSpecies[] = {SPECIES_WOOLOO, SPECIES_MILTANK, SPECIES_CHANSEY, SPECIES_COMBEE, SPECIES_LECHONK, SPECIES_PONYTA};
    u32 i, j, kinds, seed;
    u8 before[RANCH_OUTSIDE_COUNT];

    StartRanch();
    for (i = 0; i < ARRAY_COUNT(sSpecies); i++)
        ASSUME(Leave(sSpecies[i]) == i);
    for (seed = 0; seed < 50; seed++)
    {
        RANCH->seed = seed * 7717;
        Ranch_ChooseOutside();
        memcpy(before, RANCH->outside, sizeof(before));
        kinds = 0;
        for (i = 0; i < RANCH_OUTSIDE_COUNT; i++)
        {
            if (RANCH->outside[i] == 0)
                continue;
            EXPECT(Ranch_IsHere(RANCH->outside[i] - 1));
            EXPECT(Ranch_IsOutside(RANCH->outside[i] - 1));
            for (j = 0; j < i; j++)
                EXPECT_NE(RANCH->outside[i], RANCH->outside[j]);
            kinds++; // they're all different here
        }
        EXPECT_EQ(kinds, RANCH_OUTSIDE_SPECIES);
        Ranch_ChooseOutside();
        EXPECT_EQ(memcmp(before, RANCH->outside, sizeof(before)), 0);
    }
}

// ---------------------------------------------------------------- the road, the money and the lessons

TEST("Ranch: the road needs the third piece of land and two hearts with Uncle Seng")
{
    Allotment_DebugReset();
    Ranch_DebugReset();
    EXPECT_EQ(Ranch_CheckRoad(), RANCH_ROAD_LAND);
    Allotment_ClearLand(ALLOTMENT_LAND_ROCKS);
    EXPECT_EQ(Ranch_CheckRoad(), RANCH_ROAD_HEARTS);
    gSaveBlock3Ptr->allotment.friendship[ALLOTMENT_RESIDENT_SENG] = 2 * ALLOTMENT_FRIENDSHIP_MAX / ALLOTMENT_HEART_COUNT - 1;
    EXPECT_EQ(Ranch_CheckRoad(), RANCH_ROAD_HEARTS);
    gSaveBlock3Ptr->allotment.friendship[ALLOTMENT_RESIDENT_SENG]++;
    EXPECT_EQ(Ranch_CheckRoad(), RANCH_ROAD_READY);
    Ranch_OpenRoad();
    EXPECT_EQ(Ranch_CheckRoad(), RANCH_ROAD_OPEN);
}

TEST("Ranch: the paddock costs ¥20,000, or nothing today and ¥22,000 over twenty markets")
{
    Allotment_DebugReset();
    Ranch_DebugReset();
    Ranch_DebugOpen();
    SetMoney(&gSaveBlock1Ptr->money, 19999);
    EXPECT_EQ(Ranch_BuyPaddock(FALSE), RANCH_BUY_NO_MONEY);
    EXPECT(!Ranch_HasBuilding(RANCH_BUILDING_PADDOCK));
    SetMoney(&gSaveBlock1Ptr->money, 20000);
    EXPECT_EQ(Ranch_BuyPaddock(FALSE), RANCH_BUY_DONE);
    EXPECT_EQ(GetMoney(&gSaveBlock1Ptr->money), 0);
    EXPECT_EQ(RANCH->loanPaymentsLeft, 0);

    Ranch_DebugReset();
    Ranch_DebugOpen();
    SetMoney(&gSaveBlock1Ptr->money, 30000);
    EXPECT_EQ(Ranch_BuyPaddock(TRUE), RANCH_BUY_DONE);
    EXPECT_EQ(GetMoney(&gSaveBlock1Ptr->money), 30000);
    Ranch_NewDay(7); // a Wednesday and a Saturday, whatever today is
    EXPECT_EQ(RANCH->loanPaymentsLeft, 18);
    EXPECT_EQ(GetMoney(&gSaveBlock1Ptr->money), 27800);
    Ranch_NewDay(700);
    EXPECT_EQ(RANCH->loanPaymentsLeft, 0);
    EXPECT_EQ(GetMoney(&gSaveBlock1Ptr->money), 8000);
}

TEST("Ranch: a loan payment the player can't make is left for later")
{
    StartRanch();
    SetMoney(&gSaveBlock1Ptr->money, 1500);
    Ranch_NewDay(70);
    EXPECT_EQ(RANCH->loanPaymentsLeft, 19);
    EXPECT_EQ(GetMoney(&gSaveBlock1Ptr->money), 400);
    SetMoney(&gSaveBlock1Ptr->money, 19 * 1100);
    EXPECT_EQ(Ranch_PayOffLoan(), RANCH_BUY_DONE);
    EXPECT_EQ(GetMoney(&gSaveBlock1Ptr->money), 0);
    EXPECT_EQ(RANCH->loanPaymentsLeft, 0);
}

TEST("Ranch: Deng's five lessons can be done in order")
{
    u32 i;

    StartRanch();
    gMapHeader.regionMapSectionId = MAPSEC_PINESTAMP_TOWN;
    EXPECT_EQ(RANCH->quest, RANCH_QUEST_PADDOCK);
    EXPECT_EQ(Ranch_GetQuestState(), RANCH_QUEST_DONE);
    Ranch_StartNextQuest();

    // the pair of Wooloo
    EXPECT(Ranch_BringPair());
    EXPECT(Ranch_BringPair()); // only the once
    EXPECT_EQ(Ranch_CountHerd(), 2);
    EXPECT_EQ(Ranch_CheckTake(0), RANCH_STILL_DENGS);
    EXPECT_NE(GetBoxMonGender(Ranch_GetMon(0)), GetBoxMonGender(Ranch_GetMon(1)));
    EXPECT(!Ranch_HasWorker(RANCH_WORK_WOOL));
    RANCH->feed = 10;
    Ranch_CareFor(0, RANCH_CARE_FEED);
    Ranch_CareFor(0, RANCH_CARE_BRUSH);
    Ranch_CareFor(1, RANCH_CARE_FEED);
    EXPECT_EQ(Ranch_GetQuestState(), RANCH_QUEST_TO_DO);
    Ranch_NewDay(1); // not on the same day
    Ranch_CareFor(1, RANCH_CARE_BRUSH);
    EXPECT_EQ(Ranch_GetQuestState(), RANCH_QUEST_TO_DO);
    Ranch_CareFor(0, RANCH_CARE_BRUSH);
    for (i = 0; i < 2; i++)
        Ranch_CareFor(i, RANCH_CARE_FEED);
    EXPECT_EQ(Ranch_GetQuestState(), RANCH_QUEST_DONE);
    EXPECT_EQ(Ranch_CheckTake(0), RANCH_CAN_GO);
    EXPECT(GetSetPokedexFlag(SpeciesToNationalPokedexNum(SPECIES_WOOLOO), FLAG_GET_CAUGHT));
    Ranch_StartNextQuest();

    // a call, from somewhere else
    Ranch_GetPhoneReport(gStringVar4);
    EXPECT_EQ(Ranch_GetQuestState(), RANCH_QUEST_TO_DO);
    gMapHeader.regionMapSectionId = MAPSEC_TIMAH_CITY;
    Ranch_GetPhoneReport(gStringVar4);
    EXPECT_EQ(Ranch_GetQuestState(), RANCH_QUEST_DONE);
    Ranch_GiveWeeksFeed();
    EXPECT_EQ(gSpecialVar_Result, 14);
    Ranch_StartNextQuest();

    // selling wool
    gSaveBlock3Ptr->allotment.goods[ALLOTMENT_GOOD_PAK_CHOI] = 1;
    Allotment_Sell(ALLOTMENT_GOOD_PAK_CHOI, ALLOTMENT_BUYER_GREENGROCER, 1);
    EXPECT_EQ(Ranch_GetQuestState(), RANCH_QUEST_TO_DO);
    gSaveBlock3Ptr->allotment.goods[ALLOTMENT_GOOD_WOOL] = 1;
    Allotment_Sell(ALLOTMENT_GOOD_WOOL, ALLOTMENT_BUYER_FLORIST, 1);
    EXPECT_EQ(Ranch_GetQuestState(), RANCH_QUEST_DONE);
    Ranch_StartNextQuest();

    // making feed
    gSaveBlock3Ptr->allotment.goods[ALLOTMENT_GOOD_WHEAT] = 3;
    EXPECT(Allotment_KnowsRecipe(ALLOTMENT_RECIPE_FEED));
    EXPECT(!Allotment_KnowsRecipe(ALLOTMENT_RECIPE_HAY));
    EXPECT(Allotment_StartJob(ALLOTMENT_RECIPE_FEED, 3));
    Allotment_DebugFinishJobs();
    for (i = 0; i < ALLOTMENT_JOB_COUNT; i++)
        Allotment_CollectJob(i);
    EXPECT_EQ(gSaveBlock3Ptr->allotment.goods[ALLOTMENT_GOOD_FEED], 6);
    EXPECT_EQ(Ranch_GetQuestState(), RANCH_QUEST_DONE);
    Ranch_LearnHay();
    EXPECT(Allotment_KnowsRecipe(ALLOTMENT_RECIPE_HAY));
    Ranch_StartNextQuest();
    EXPECT_EQ(Ranch_GetQuestState(), RANCH_QUESTS_OVER);
    Ranch_StartNextQuest();
    EXPECT_EQ(RANCH->quest, RANCH_QUEST_BREED); // phase 9 starts here
}

TEST("Ranch: the pair wait until there's room for both")
{
    u32 i;

    StartRanch();
    for (i = 0; i < 5; i++)
        Leave(SPECIES_COMBEE);
    EXPECT(!Ranch_BringPair());
    EXPECT_EQ(Ranch_CountHerd(), 5);
    ASSUME(Ranch_TakeMon(0));
    EXPECT(Ranch_BringPair());
    EXPECT_EQ(Ranch_CountHerd(), 6);
}

TEST("Ranch: a player with no feed, no money and somebody to feed is lent some, once a day")
{
    StartRanch();
    Ranch_CheckSpareFeed();
    EXPECT(!gSpecialVar_Result);
    ASSUME(Leave(SPECIES_WOOLOO) == 0);
    Ranch_CheckSpareFeed();
    EXPECT(gSpecialVar_Result);
    EXPECT_EQ(RANCH->feed, 6);
    RANCH->feed = 0;
    Ranch_CheckSpareFeed();
    EXPECT(!gSpecialVar_Result);
    Ranch_NewDay(1);
    Ranch_CheckSpareFeed();
    EXPECT(gSpecialVar_Result);
}

TEST("Ranch: the feed bin holds 99, and what doesn't fit stays in the store or the purse")
{
    StartRanch();
    RANCH->feed = 95;
    gSaveBlock3Ptr->allotment.goods[ALLOTMENT_GOOD_FEED] = 10;
    EXPECT_EQ(Ranch_FillBin(), 4);
    EXPECT_EQ(RANCH->feed, 99);
    EXPECT_EQ(gSaveBlock3Ptr->allotment.goods[ALLOTMENT_GOOD_FEED], 6);
    SetMoney(&gSaveBlock1Ptr->money, 1000);
    EXPECT_EQ(Ranch_BuyFeed(6), RANCH_BUY_NO_ROOM);
    EXPECT_EQ(GetMoney(&gSaveBlock1Ptr->money), 1000);
    RANCH->feed = 0;
    EXPECT_EQ(Ranch_BuyFeed(12), RANCH_BUY_DONE);
    EXPECT_EQ(GetMoney(&gSaveBlock1Ptr->money), 700);
    EXPECT_EQ(Ranch_BuyFeed(48), RANCH_BUY_NO_MONEY);
    EXPECT_EQ(RANCH->feed, 12);
}

TEST("Ranch: people in town order what the ranch can make, and only what it can")
{
    u32 i, round, seen = 0;
    struct Allotment *farm = &gSaveBlock3Ptr->allotment;

    StartRanch();
    farm->lessonsDone = 1 << ALLOTMENT_LESSON_MAKE;
    ASSUME(Leave(SPECIES_WOOLOO) == 0);
    ASSUME(Leave(SPECIES_CHANSEY) == 1);
    for (round = 0; round < 300; round++)
    {
        memset(farm->orders, 0, sizeof(farm->orders));
        for (i = 0; i < ALLOTMENT_ORDER_COUNT; i++)
            Allotment_PostOrder();
        for (i = 0; i < ALLOTMENT_ORDER_COUNT; i++)
            seen |= 1u << farm->orders[i].good;
    }
    EXPECT(seen & (1u << ALLOTMENT_GOOD_WOOL));
    EXPECT(seen & (1u << ALLOTMENT_GOOD_EGGS));
    EXPECT(!(seen & (1u << ALLOTMENT_GOOD_MILK)));
    EXPECT(!(seen & (1u << ALLOTMENT_GOOD_CHEESE)));
    EXPECT(!(seen & (1u << ALLOTMENT_GOOD_FEED)));
}

// ---------------------------------------------------------------- Deng on the phone

TEST("Ranch: Deng's news is only ever what's true, and each thing is said once while it lasts")
{
    StartRanch();
    EXPECT_EQ(Ranch_GetNews(), RANCH_NEWS_NONE); // an empty bin with nobody to feed isn't news
    ASSUME(Leave(SPECIES_CHANSEY) == 0);
    EXPECT_EQ(Ranch_GetNews(), RANCH_NEWS_NO_FEED);
    RANCH->told |= 1 << RANCH_NEWS_NO_FEED;
    EXPECT_EQ(Ranch_GetNews(), RANCH_NEWS_NONE);
    RANCH->feed = 5;
    EXPECT_EQ(Ranch_GetNews(), RANCH_NEWS_NONE);
    RANCH->feed = 0;
    EXPECT_EQ(Ranch_GetNews(), RANCH_NEWS_NO_FEED); // it's run out again
    RANCH->feed = 5;
    RANCH->animals[0].produce = 1;
    EXPECT_EQ(Ranch_GetNews(), RANCH_NEWS_FIRST_EGG);
    RANCH->told |= 1 << RANCH_NEWS_FIRST_EGG;
    RANCH->animals[0].produce = 0;
    Ranch_GetNews();
    RANCH->animals[0].produce = 1;
    EXPECT_EQ(Ranch_GetNews(), RANCH_NEWS_NONE); // there's only one first egg
    gSaveBlock3Ptr->allotment.goods[ALLOTMENT_GOOD_CARROTS] = Allotment_GetStoreLimit();
    EXPECT_EQ(Ranch_GetNews(), RANCH_NEWS_STORE_FULL);
    EXPECT_EQ(Allotment_FindFullGood(), ALLOTMENT_GOOD_CARROTS);
}

TEST("Ranch: Deng's report matches what's on the ranch")
{
    u32 i;

    StartRanch();
    EXPECT(Contains(Report(), COMPOUND_STRING("The paddock's empty")));
    EXPECT(Contains(Report(), COMPOUND_STRING("20 payments left")));
    ASSUME(Leave(SPECIES_WOOLOO) == 0);
    ASSUME(Leave(SPECIES_MILTANK) == 1);
    ASSUME(Leave(SPECIES_CHANSEY) == 2);
    EXPECT(Contains(Report(), COMPOUND_STRING("The feed bin's empty!")));
    EXPECT(Contains(Report(), COMPOUND_STRING("nothing to collect")));
    EXPECT(Contains(Report(), COMPOUND_STRING("three who haven't been brushed")));
    Ranch_NewDay(1);
    EXPECT(Contains(Report(), COMPOUND_STRING("three of them went without")));
    RANCH->feed = 5;
    EXPECT(Contains(Report(), COMPOUND_STRING("three of them who've had nothing")));
    for (i = 0; i < 3; i++)
        Ranch_CareFor(i, RANCH_CARE_FEED);
    EXPECT(Contains(Report(), COMPOUND_STRING("nearly empty")));
    RANCH->feed = 50;
    EXPECT(Contains(Report(), COMPOUND_STRING("plenty in the bin")));
    EXPECT(!Contains(Report(), COMPOUND_STRING("farm store")));
    RANCH->animals[0].produce = 6;
    RANCH->animals[1].produce = 4;
    RANCH->animals[2].produce = 1;
    EXPECT(Contains(Report(), COMPOUND_STRING("six fleeces, four pails of milk and one egg waiting")));
    RANCH->animals[0].produce = RANCH->animals[1].produce = 0;
    EXPECT(Contains(Report(), COMPOUND_STRING("There's one egg waiting")));
    Ranch_CareFor(0, RANCH_CARE_BRUSH);
    Ranch_CareFor(1, RANCH_CARE_BRUSH);
    EXPECT(Contains(Report(), COMPOUND_STRING("hasn't been brushed today")));
    Ranch_CareFor(2, RANCH_CARE_BRUSH);
    EXPECT(!Contains(Report(), COMPOUND_STRING("brushed")));
    gSaveBlock3Ptr->allotment.goods[ALLOTMENT_GOOD_WOOL] = Allotment_GetStoreLimit();
    EXPECT(Contains(Report(), COMPOUND_STRING("The farm store's full of")));
    RANCH->loanPaymentsLeft = 1;
    EXPECT(Contains(Report(), COMPOUND_STRING("Only one more payment")));
    RANCH->loanPaymentsLeft = 0;
    EXPECT(!Contains(Report(), COMPOUND_STRING("payment")));
}

TEST("Ranch: even the longest report fits the phone's box and its buffer")
{
    u32 i, width = 0;
    const u8 *line;
    u8 text[2];

    StartRanch();
    for (i = 0; i < 6; i++)
    {
        static const u16 sSpecies[] = {SPECIES_WOOLOO, SPECIES_MILTANK, SPECIES_CHANSEY, SPECIES_COMBEE, SPECIES_LECHONK, SPECIES_WOOLOO};

        ASSUME(Leave(sSpecies[i]) == i);
        RANCH->animals[i].produce = 11;
        RANCH->animals[i].hungry = TRUE;
    }
    gSaveBlock3Ptr->allotment.goods[ALLOTMENT_GOOD_WOOL] = Allotment_GetStoreLimit();
    Ranch_GetPhoneReport(gStringVar4);
    EXPECT_LT(StringLength(gStringVar4), 900);
    text[1] = EOS;
    for (line = gStringVar4; *line != EOS; line++)
    {
        if (*line == CHAR_NEWLINE || *line == CHAR_PROMPT_CLEAR || *line == CHAR_PROMPT_SCROLL)
        {
            width = 0;
            continue;
        }
        text[0] = *line;
        width += GetStringWidth(FONT_NORMAL, text, 0);
        EXPECT_LE(width, 208);
    }
}

TEST("Ranch: Deng teaches cheese once there's milk, and Uncle Seng teaches nasi lemak once there are eggs, rice and sambal")
{
    StartRanch();
    Ranch_CheckCheese();
    EXPECT(!gSpecialVar_Result);
    ASSUME(Leave(SPECIES_SKIDDO) == 0);
    Ranch_CheckCheese();
    EXPECT(gSpecialVar_Result);
    Ranch_CheckCheese();
    EXPECT(!gSpecialVar_Result);
    ASSUME(Leave(SPECIES_CHANSEY) == 1);
    Allotment_CheckNasiLemak();
    EXPECT(!gSpecialVar_Result);
    gSaveBlock3Ptr->allotment.terraces = 1;
    Allotment_LearnRecipe(ALLOTMENT_RECIPE_SAMBAL);
    Allotment_CheckNasiLemak();
    EXPECT(gSpecialVar_Result);
    EXPECT(Allotment_KnowsRecipe(ALLOTMENT_RECIPE_FEED));
    EXPECT(Allotment_KnowsRecipe(ALLOTMENT_RECIPE_CHEESE));
    EXPECT(Allotment_KnowsRecipe(ALLOTMENT_RECIPE_NASI_LEMAK));
    EXPECT(!Allotment_KnowsRecipe(ALLOTMENT_RECIPE_HAY)); // these two are for the last lessons
    EXPECT(!Allotment_KnowsRecipe(ALLOTMENT_RECIPE_CUSHION));
}
