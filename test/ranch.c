#include "global.h"
#include "allotment.h"
#include "clock.h"
#include "data.h"
#include "daycare.h"
#include "egg_hatch.h"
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
#include "ranch_hands.h"
#include "ranch_shows.h"
#include "regions.h"
#include "rtc.h"
#include "save.h"
#include "string_util.h"
#include "text.h"
#include "voyages.h"
#include "test/test.h"
#include "constants/allotment.h"
#include "constants/items.h"
#include "constants/moves.h"
#include "constants/pokeball.h"
#include "constants/ranch.h"
#include "constants/region_map_sections.h"
#include "constants/species.h"
#include "constants/voyages.h"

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
    EXPECT_EQ(count, 37);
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
    u32 i;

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
    EXPECT(RanchBooks_Move(25000)); // it comes out of the account
    Ranch_NewDay(7); // a Wednesday and a Saturday, whatever today is
    EXPECT_EQ(RANCH->loanPaymentsLeft, 18);
    EXPECT_EQ(RANCH->account, 22800);
    for (i = 0; i < 9; i++)
        Ranch_NewDay(7);
    EXPECT_EQ(RANCH->loanPaymentsLeft, 0);
    EXPECT_EQ(RANCH->account, 3000);
    Ranch_NewDay(7);
    EXPECT_EQ(RANCH->account, 3000);
    EXPECT_EQ(GetMoney(&gSaveBlock1Ptr->money), 5000); // and the purse is left alone
}

TEST("Ranch: a loan payment the account can't make is left for later")
{
    StartRanch();
    SetMoney(&gSaveBlock1Ptr->money, 9000);
    EXPECT(RanchBooks_Move(1500));
    Ranch_NewDay(56);
    EXPECT_EQ(RANCH->loanPaymentsLeft, 19);
    EXPECT_EQ(RANCH->account, 400);
    EXPECT_EQ(GetMoney(&gSaveBlock1Ptr->money), 7500);
    SetMoney(&gSaveBlock1Ptr->money, 19 * 1100);
    EXPECT_EQ(Ranch_PayOffLoan(), RANCH_BUY_DONE);
    EXPECT_EQ(GetMoney(&gSaveBlock1Ptr->money), 0);
    EXPECT_EQ(RANCH->loanPaymentsLeft, 0);
}

TEST("Ranch: Deng's eight lessons can be done in order")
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
    EXPECT(!Ranch_CanBreed());
    Ranch_StartNextQuest();

    // a pair, and their egg
    EXPECT_EQ(RANCH->quest, RANCH_QUEST_BREED);
    EXPECT_EQ(Ranch_GetQuestState(), RANCH_QUEST_TO_DO);
    EXPECT(Ranch_CanBreed());
    EXPECT(Ranch_SetPair(0, 0, 1));
    EXPECT(Ranch_LayEgg(0));
    Ranch_NewDay(1);
    EXPECT_EQ(Ranch_GetQuestState(), RANCH_QUEST_TO_DO);
    EXPECT(Ranch_HatchEgg(Ranch_GetEgg(0)));
    EXPECT_EQ(Ranch_GetQuestState(), RANCH_QUEST_DONE);
    Ranch_StartNextQuest();

    // a hand
    EXPECT_EQ(RANCH->quest, RANCH_QUEST_HANDS);
    EXPECT(Ranch_CanBreed());
    EXPECT_EQ(Ranch_GetQuestState(), RANCH_QUEST_TO_DO);
    SetMoney(&gSaveBlock1Ptr->money, 20000);
    EXPECT_EQ(RanchHands_Hire(RANCH_PERSON_BOON), RANCH_HIRE_NO_MONEY);
    EXPECT(RanchBooks_Move(20000));
    EXPECT_EQ(RanchHands_Hire(RANCH_PERSON_BOON), RANCH_HIRE_DONE);
    EXPECT_EQ(Ranch_GetQuestState(), RANCH_QUEST_DONE);
    Ranch_StartNextQuest();

    // and a profit, once there's something to sell
    EXPECT_EQ(Ranch_GetBuildingPrice(RANCH_BUILDING_PADDOCK2), 12000);
    Ranch_NewDay(7);
    EXPECT_EQ(Ranch_GetQuestState(), RANCH_QUEST_TO_DO);
    gSaveBlock3Ptr->allotment.goods[ALLOTMENT_GOOD_CUSHION] = 30;
    Ranch_NewDay(7);
    EXPECT_EQ(Ranch_GetQuestState(), RANCH_QUEST_DONE);
    EXPECT_EQ(RANCH->books[0][RANCH_BOOK_UPKEEP], 0);
    Ranch_StartNextQuest();
    EXPECT_EQ(Ranch_GetQuestState(), RANCH_QUESTS_OVER);
    EXPECT_EQ(Ranch_GetBuildingPrice(RANCH_BUILDING_PADDOCK2), 6000);
    Ranch_StartNextQuest();
    EXPECT_EQ(RANCH->quest, RANCH_QUEST_COUNT);
    Ranch_NewDay(7);
    EXPECT_EQ(RANCH->books[0][RANCH_BOOK_UPKEEP], -500);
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
    EXPECT_EQ(Ranch_GetNews(), RANCH_NEWS_SHORT); // there's a loan, and nothing in the account
    RANCH->account = RANCH->opening = 1100;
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
    for (i = 0; i < RANCH_HAND_COUNT; i++)
        RANCH->hands[i] = (struct RanchHand){.who = RANCH_PERSON_WEI_JIE, .away = TRUE};
    RANCH->books[0][RANCH_BOOK_WAGES] = -9999999;
    RANCH->loanPaymentsLeft = 18; // with nothing in the account
    RANCH->buildings |= 1 << RANCH_BUILDING_SHOW_RING;
    FakeRtc_AdvanceTimeBy(RanchShow_GetDaysLeft(), 0, 0, 0);
    Ranch_GetPhoneReport(gStringVar4);
    EXPECT(Contains(gStringVar4, COMPOUND_STRING("the show today")));
    EXPECT_LT(StringLength(gStringVar4), 1000);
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

// ---------------------------------------------------------------- breeding

// With Deng's lesson begun, and plenty to eat
static void StartBreeding(void)
{
    StartRanch();
    RANCH->quest = RANCH_QUEST_BREED;
    RANCH->feed = 99;
}

// Where the player is. What's met or hatched, and the region, are read from different places
static void GoTo(u32 map, u32 section)
{
    gSaveBlock1Ptr->location.mapGroup = MAP_GROUP(map);
    gSaveBlock1Ptr->location.mapNum = MAP_NUM(map);
    gMapHeader.regionMapSectionId = section;
}

static u32 AddAnimal(u32 species, u32 gender)
{
    struct Pokemon *mon = Alloc(sizeof(*mon));
    u32 animal;

    for (animal = 0; animal < RANCH_HERD_COUNT && Ranch_IsHere(animal); animal++)
        ;
    CreateMonWithIVs(mon, species, 20, GetMonPersonality(species, gender, NATURE_RANDOM, RANDOM_UNOWN_LETTER), OTID_STRUCT_PLAYER_ID, USE_RANDOM_IVS);
    GiveMonInitialMoveset(mon);
    *Ranch_GetMon(animal) = mon->box;
    RANCH->animals[animal] = (struct RanchAnimal){0};
    Free(mon);
    return animal;
}

static void AddPair(void)
{
    AddAnimal(SPECIES_WOOLOO, MON_MALE);
    AddAnimal(SPECIES_WOOLOO, MON_FEMALE);
    Ranch_SetPair(0, 0, 1);
}

static void Hold(u32 animal, u32 item)
{
    u16 held = item;

    SetBoxMonData(Ranch_GetMon(animal), MON_DATA_HELD_ITEM, &held);
}

static u32 Personality(u32 animal)
{
    return GetBoxMonData(Ranch_GetMon(animal), MON_DATA_PERSONALITY);
}

static void ExpectSame(struct BoxPokemon *a, struct BoxPokemon *b)
{
    u32 i;

    for (i = 0; i < sizeof(*a); i++)
    {
        if (((u8 *)a)[i] != ((u8 *)b)[i])
            Test_MgbaPrintf("byte %d: %d %d", i, ((u8 *)a)[i], ((u8 *)b)[i]);
    }
    EXPECT_EQ(memcmp(a, b, sizeof(*a)), 0);
}

// The same parents and the same random numbers at both. Everything about the two eggs has to be the same but where they were laid
TEST("Ranch: an egg inherits exactly what it would on Four Island")
{
    static const struct { u16 father, mother, fatherItem, motherItem, fatherMove; } sPairs[] =
    {
        {SPECIES_WOOLOO, SPECIES_WOOLOO},
        {SPECIES_DUBWOOL, SPECIES_WOOLOO, ITEM_DESTINY_KNOT, ITEM_EVERSTONE},
        {SPECIES_TAUROS, SPECIES_MILTANK, ITEM_EVERSTONE, ITEM_POWER_BRACER, MOVE_CURSE},
        {SPECIES_PONYTA, SPECIES_DITTO, ITEM_EVERSTONE, ITEM_DESTINY_KNOT},
        {SPECIES_DITTO, SPECIES_CHANSEY, ITEM_POWER_WEIGHT, ITEM_NONE},
        {SPECIES_AMPHAROS_DELTA, SPECIES_MAREEP, ITEM_DESTINY_KNOT, ITEM_NONE, MOVE_BODY_SLAM},
        {SPECIES_ARCANINE_HISUI, SPECIES_GROWLITHE_HISUI, ITEM_NONE, ITEM_EVERSTONE, MOVE_FLARE_BLITZ},
        {SPECIES_ARCANINE, SPECIES_GROWLITHE_HISUI},
        {SPECIES_OINKOLOGNE_M, SPECIES_OINKOLOGNE_F, ITEM_DESTINY_KNOT, ITEM_EVERSTONE},
        {SPECIES_COMBEE, SPECIES_VESPIQUEN},
        {SPECIES_STOUTLAND, SPECIES_MUDSDALE, ITEM_EVERSTONE, ITEM_DESTINY_KNOT, MOVE_DOUBLE_EDGE},
    };
    u32 i, pair = 0, ivs = 0, parents = 0, seed;
    u16 move;
    u8 ball = BALL_LUXURY;
    u32 ballValue = ball;
    metloc_u8_t laidAt = MAPSEC_PINESTAMP_TOWN;
    struct BoxPokemon *there;

    for (i = 0; i < ARRAY_COUNT(sPairs); i++)
    {
        PARAMETRIZE { pair = i; ivs = 719; parents = 31; }
        PARAMETRIZE { pair = i; ivs = 0; parents = 0; }
        PARAMETRIZE { pair = i; ivs = 345; parents = 10; }
    }
    SET_RNG(RNG_DAYCARE_INHERITED_STATS, ivs);
    SET_RNG(RNG_DAYCARE_PICK_IVS_PARENT, parents);
    there = Alloc(sizeof(*there));
    for (seed = 1; seed <= 8; seed++)
    {
        StartBreeding();
        AddAnimal(sPairs[pair].father, sPairs[pair].father == SPECIES_DITTO ? MON_GENDERLESS : MON_MALE);
        AddAnimal(sPairs[pair].mother, sPairs[pair].mother == SPECIES_DITTO ? MON_GENDERLESS : MON_FEMALE);
        Hold(0, sPairs[pair].fatherItem);
        Hold(1, sPairs[pair].motherItem);
        SetBoxMonData(Ranch_GetMon(1), MON_DATA_POKEBALL, &ballValue);
        move = sPairs[pair].fatherMove;
        if (move != MOVE_NONE)
            SetBoxMonData(Ranch_GetMon(0), MON_DATA_MOVE1, &move);
        EXPECT(Ranch_SetPair(0, 0, 1));

        // Four Island
        GoTo(MAP_FOUR_ISLAND, MAPSEC_FOUR_ISLAND);
        memset(&gSaveBlock1Ptr->daycare, 0, sizeof(gSaveBlock1Ptr->daycare));
        gSaveBlock1Ptr->daycare.mons[0].mon = *Ranch_GetMon(0);
        gSaveBlock1Ptr->daycare.mons[1].mon = *Ranch_GetMon(1);
        ZeroPlayerPartyMons();
        SeedRng(seed * 7919);
        GiveEggFromDaycare();
        EXPECT_EQ(CalculatePlayerPartyCount(), 1);
        *there = PartyMon(0)->box;
        memset(&gSaveBlock1Ptr->daycare, 0, sizeof(gSaveBlock1Ptr->daycare));

        // the ranch
        GoTo(MAP_TIMAH_CITY, MAPSEC_TIMAH_CITY);
        SeedRng(seed * 7919);
        Ranch_LayEgg(0);
        EXPECT_EQ(Ranch_GetEgg(0), 2);
        EXPECT_EQ(GetBoxMonData(Ranch_GetMon(2), MON_DATA_MET_LOCATION), MAPSEC_PINESTAMP_TOWN);
        EXPECT_EQ(GetBoxMonData(there, MON_DATA_MET_LOCATION), MAPSEC_FOUR_ISLAND);
        EXPECT_EQ(GetBoxMonData(Ranch_GetMon(2), MON_DATA_PERSONALITY), GetBoxMonData(there, MON_DATA_PERSONALITY));
        EXPECT_EQ(GetBoxMonData(Ranch_GetMon(2), MON_DATA_SPECIES), GetBoxMonData(there, MON_DATA_SPECIES));
        SetBoxMonData(there, MON_DATA_MET_LOCATION, &laidAt);
        ExpectSame(there, Ranch_GetMon(2));
    }
    Free(there);
}

TEST("Ranch: the chance of an egg is the day care's, with the Oval Charm, and Four Island's own pair are left alone")
{
    u32 i;
    struct Pokemon *mon = Alloc(sizeof(*mon));

    StartBreeding();
    AddAnimal(SPECIES_WOOLOO, MON_MALE);
    AddAnimal(SPECIES_WOOLOO, MON_FEMALE);
    AddAnimal(SPECIES_MAREEP, MON_MALE);
    AddAnimal(SPECIES_DITTO, MON_GENDERLESS);
    AddAnimal(SPECIES_COMBEE, MON_FEMALE);
    for (i = 0; i < sizeof(gSaveBlock1Ptr->daycare); i++)
        ((u8 *)&gSaveBlock1Ptr->daycare)[i] = i;
    FlagClear(FLAG_PENDING_DAYCARE_EGG);
    RemoveBagItem(ITEM_OVAL_CHARM, 1);
    EXPECT_EQ(Ranch_GetEggChance(0, 1), 50);
    EXPECT_EQ(Ranch_GetEggChance(2, 1), 20);
    EXPECT_EQ(Ranch_GetEggChance(3, 0), 20);
    EXPECT_EQ(Ranch_GetEggChance(0, 2), 0); // two males
    EXPECT_EQ(Ranch_GetEggChance(0, 4), 0); // a field Pokémon and a bug
    EXPECT_EQ(Ranch_GetEggChance(0, 0), 0);
    EXPECT_EQ(Ranch_GetEggChance(0, 9), 0); // nobody there
    CreateMonWithIVs(mon, SPECIES_WOOLOO, 20, GetMonPersonality(SPECIES_WOOLOO, MON_FEMALE, NATURE_RANDOM, RANDOM_UNOWN_LETTER), OTID_STRUCT_PRESET(12345), USE_RANDOM_IVS);
    *Ranch_GetMon(1) = mon->box; // somebody else's
    Free(mon);
    EXPECT_EQ(Ranch_GetEggChance(0, 1), 70);
    AddBagItem(ITEM_OVAL_CHARM, 1);
    EXPECT_EQ(Ranch_GetEggChance(0, 1), 88);
    RemoveBagItem(ITEM_OVAL_CHARM, 1);
    EXPECT(Ranch_SetPair(0, 0, 1));
    EXPECT(Ranch_LayEgg(0));
    Ranch_NewDay(3);
    EXPECT(!FlagGet(FLAG_PENDING_DAYCARE_EGG));
    for (i = 0; i < sizeof(gSaveBlock1Ptr->daycare); i++)
        EXPECT_EQ(((u8 *)&gSaveBlock1Ptr->daycare)[i], (u8)i);
    memset(&gSaveBlock1Ptr->daycare, 0, sizeof(gSaveBlock1Ptr->daycare));
}

TEST("Ranch: an egg's form and where it's from are the ranch's, wherever the player is when it's laid")
{
    u32 place = 0, species = 0, egg = 0;
    static const u16 sPlaces[] = {MAPSEC_PINESTAMP_TOWN, MAPSEC_TIMAH_CITY, MAPSEC_FOUR_ISLAND, KANTO_MAPSEC_START};
    struct DayCare *daycare;
    u32 i;

    for (i = 0; i < ARRAY_COUNT(sPlaces); i++)
    {
        PARAMETRIZE { place = sPlaces[i]; species = SPECIES_GROWLITHE_HISUI; egg = SPECIES_GROWLITHE; }
        PARAMETRIZE { place = sPlaces[i]; species = SPECIES_RAPIDASH_GALAR; egg = SPECIES_PONYTA; }
    }
    StartBreeding();
    AddAnimal(species, MON_MALE);
    AddAnimal(species, MON_FEMALE);
    EXPECT(Ranch_SetPair(0, 0, 1));
    gMapHeader.regionMapSectionId = place;
    EXPECT(Ranch_LayEgg(0));
    EXPECT_EQ(GetBoxMonData(Ranch_GetMon(2), MON_DATA_SPECIES), egg);
    EXPECT_EQ(GetBoxMonData(Ranch_GetMon(2), MON_DATA_MET_LOCATION), MAPSEC_PINESTAMP_TOWN);
    EXPECT(Ranch_GetWork(egg) != RANCH_WORK_NONE);

    // where it's laid does matter, so it has to be asked for
    daycare = AllocZeroed(sizeof(*daycare));
    daycare->mons[0].mon = *Ranch_GetMon(0);
    daycare->mons[1].mon = *Ranch_GetMon(1);
    EXPECT_EQ(GetDaycareEggSpecies(daycare, species == SPECIES_GROWLITHE_HISUI ? REGION_HISUI : REGION_GALAR), GetEggSpecies(species));
    EXPECT_NE(GetEggSpecies(species), egg);
    Free(daycare);
    gMapHeader.regionMapSectionId = MAPSEC_PINESTAMP_TOWN;
}

TEST("Ranch: one pair until there's a hatchery, and nobody's in two")
{
    StartRanch();
    AddAnimal(SPECIES_WOOLOO, MON_MALE);
    AddAnimal(SPECIES_WOOLOO, MON_FEMALE);
    AddAnimal(SPECIES_MILTANK, MON_FEMALE);
    AddAnimal(SPECIES_TAUROS, MON_MALE);
    EXPECT(!Ranch_SetPair(0, 0, 1)); // before Deng's lesson
    EXPECT_EQ(Ranch_GetNest(0), RANCH_NEST_NONE);
    RANCH->quest = RANCH_QUEST_BREED;
    EXPECT_EQ(Ranch_GetNest(0), RANCH_NEST_EMPTY);
    EXPECT_EQ(Ranch_GetNest(1), RANCH_NEST_NONE);
    EXPECT(!Ranch_SetPair(0, 0, 2 + RANCH_HERD_COUNT));
    EXPECT(Ranch_SetPair(0, 0, 1));
    EXPECT_EQ(Ranch_GetNest(0), RANCH_NEST_PAIR);
    EXPECT_EQ(Ranch_CheckMate(0), RANCH_MATE_TAKEN);
    EXPECT_EQ(Ranch_CheckMate(2), RANCH_MATE_READY);
    EXPECT(!Ranch_SetPair(1, 3, 2));
    SetMoney(&gSaveBlock1Ptr->money, 11999);
    EXPECT_EQ(Ranch_Build(RANCH_BUILDING_HATCHERY), RANCH_BUY_NO_MONEY);
    SetMoney(&gSaveBlock1Ptr->money, 12500);
    EXPECT_EQ(Ranch_Build(RANCH_BUILDING_HATCHERY), RANCH_BUY_DONE);
    EXPECT_EQ(Ranch_Build(RANCH_BUILDING_HATCHERY), RANCH_BUY_DONE); // and it's only paid for once
    EXPECT_EQ(GetMoney(&gSaveBlock1Ptr->money), 500);
    EXPECT(!Ranch_SetPair(1, 3, 1));
    EXPECT(Ranch_SetPair(1, 3, 2));
    EXPECT(!Ranch_SetPair(0, 3, 1));
    EXPECT(Ranch_SetPair(0, 1, 0)); // the same two again, the other way round
    EXPECT_EQ(Ranch_GetPairOf(3), 1);
    Ranch_SplitPair(1);
    EXPECT_EQ(Ranch_GetPairOf(3), RANCH_NONE);
    EXPECT(Ranch_SetPair(0, 3, 1));
    EXPECT_EQ(Ranch_CheckMate(0), RANCH_MATE_READY);
    RANCH->animals[0].dengs = TRUE;
    EXPECT_EQ(Ranch_CheckMate(0), RANCH_MATE_DENGS);
    RANCH->animals[0].dengs = FALSE;
    RANCH->animals[0].daysToWork = 2;
    EXPECT_EQ(Ranch_CheckMate(0), RANCH_MATE_YOUNG);
    EXPECT_EQ(Ranch_CheckMate(17), RANCH_MATE_NOBODY);
}

TEST("Ranch: a pair lay in the morning if they've both eaten, there's room, and the last one's gone")
{
    u32 lays = FALSE, i;

    PARAMETRIZE { lays = TRUE; }
    PARAMETRIZE { lays = FALSE; }
    SET_RNG(RNG_DAYCARE_MAKE_EGG, lays);
    StartBreeding();
    AddPair();
    RANCH->feed = 1;
    Ranch_NewDay(1); // only one of them ate
    EXPECT_EQ(Ranch_GetEgg(0), RANCH_NONE);
    RANCH->feed = 99;
    Ranch_NewDay(1);
    EXPECT_EQ(Ranch_GetNest(0), lays ? RANCH_NEST_EGG : RANCH_NEST_PAIR);
    EXPECT_EQ(Ranch_CountHerd(), 2 + lays);
    EXPECT_EQ(Ranch_CountAnimals(), 2);
    if (!lays)
        return;
    Ranch_NewDay(1);
    EXPECT_EQ(Ranch_GetNest(0), RANCH_NEST_READY);
    Ranch_NewDay(58); // it waits, and so do they
    EXPECT_EQ(Ranch_GetNest(0), RANCH_NEST_READY);
    EXPECT_EQ(Ranch_CountHerd(), 3);
    EXPECT(Ranch_HatchEgg(2));
    EXPECT_EQ(Ranch_GetNest(0), RANCH_NEST_PAIR);
    RANCH->feed = 99;
    for (i = 0; i < 3; i++)
        AddAnimal(SPECIES_COMBEE, MON_MALE);
    Ranch_NewDay(5); // nowhere to put one
    EXPECT_EQ(Ranch_CountHerd(), 6);
    EXPECT_EQ(Ranch_GetNest(0), RANCH_NEST_PAIR);
    EXPECT(!Ranch_LayEgg(0));
}

TEST("Ranch: what hatches is the egg's own Pokémon, in the same place, and it starts work in two days")
{
    u32 egg, personality, species, i;
    u32 ivs[NUM_STATS];

    StartBreeding();
    AddPair();
    EXPECT(Ranch_LayEgg(0));
    egg = Ranch_GetEgg(0);
    personality = Personality(egg);
    species = GetBoxMonData(Ranch_GetMon(egg), MON_DATA_SPECIES);
    for (i = 0; i < NUM_STATS; i++)
        ivs[i] = GetBoxMonData(Ranch_GetMon(egg), MON_DATA_HP_IV + i);
    EXPECT(!Ranch_HatchEgg(egg)); // not today
    EXPECT(!Ranch_HatchEgg(0));   // and not that one
    Ranch_NewDay(1);
    gMapHeader.regionMapSectionId = MAPSEC_PINESTAMP_TOWN;
    EXPECT(Ranch_HatchEgg(egg));
    EXPECT(!Ranch_HatchEgg(egg)); // only once
    EXPECT(!Ranch_IsEgg(egg));
    EXPECT_EQ(RANCH->eggs[0], 0);
    EXPECT_EQ(Personality(egg), personality);
    EXPECT_EQ(GetBoxMonData(Ranch_GetMon(egg), MON_DATA_SPECIES), species);
    EXPECT_EQ(GetBoxMonData(Ranch_GetMon(egg), MON_DATA_MET_LEVEL), 0);
    EXPECT_EQ(GetBoxMonData(Ranch_GetMon(egg), MON_DATA_MET_LOCATION), MAPSEC_PINESTAMP_TOWN);
    EXPECT_EQ(GetFriendship(egg), 120);
    EXPECT(GetSetPokedexFlag(SpeciesToNationalPokedexNum(species), FLAG_GET_CAUGHT));
    for (i = 0; i < NUM_STATS; i++)
        EXPECT_EQ(GetBoxMonData(Ranch_GetMon(egg), MON_DATA_HP_IV + i), ivs[i]);
    RANCH->pairs[0][0] = RANCH->pairs[0][1] = 0;
    EXPECT(Ranch_IsYoung(egg));
    Ranch_NewDay(1);
    EXPECT(Ranch_IsYoung(egg));
    Ranch_NewDay(1);
    EXPECT(!Ranch_IsYoung(egg));
    EXPECT_EQ(RANCH->animals[egg].produce + RANCH->animals[egg].progress, 0);
    EXPECT_EQ(GetFriendship(egg), 122); // it ate, all the same
    Ranch_NewDay(1);
    EXPECT_NE(RANCH->animals[egg].produce + RANCH->animals[egg].progress, 0);
}

TEST("Ranch: an egg hatched at the ranch is the same as one hatched in the party")
{
    struct BoxPokemon *egg = Alloc(sizeof(*egg));

    StartBreeding();
    GoTo(MAP_PINESTAMP_RANCH, MAPSEC_PINESTAMP_TOWN);
    AddPair();
    ASSUME(Ranch_LayEgg(0));
    *egg = *Ranch_GetMon(2);
    Ranch_NewDay(1);
    ASSUME(Ranch_HatchEgg(2));
    RANCH->questsDone = 0;
    BoxMonToMon(egg, PartyMon(0));
    CalculatePlayerPartyCount();
    gSpecialVar_0x8004 = 0;
    ScriptHatchMon();
    ExpectSame(&PartyMon(0)->box, Ranch_GetMon(2));
    EXPECT(GetMonData(PartyMon(0), MON_DATA_HP) != 0);
    EXPECT_EQ(Ranch_GetQuestState(), RANCH_QUEST_DONE); // walking it counts too
    Free(egg);
}

TEST("Ranch: an egg isn't an animal: it isn't fed, brushed, seen outside, counted or set to work")
{
    u32 i, cycles;

    StartBreeding();
    AddAnimal(SPECIES_LILLIPUP, MON_MALE);
    AddAnimal(SPECIES_LILLIPUP, MON_FEMALE);
    ASSUME(Ranch_SetPair(0, 0, 1));
    ASSUME(Ranch_LayEgg(0));
    cycles = GetFriendship(2);
    EXPECT_EQ(Ranch_GetStars(2), 0);
    EXPECT_EQ(Ranch_CheckMate(2), RANCH_MATE_NOBODY);
    EXPECT_EQ(Ranch_CareFor(2, RANCH_CARE_FEED), RANCH_CARE_NOTHING);
    EXPECT_EQ(Ranch_CareFor(2, RANCH_CARE_BRUSH), RANCH_CARE_NOTHING);
    EXPECT_EQ(RANCH->feed, 99);
    Ranch_NewDay(1);
    EXPECT_EQ(RANCH->feed, 97);
    RANCH->feed = 0;
    Ranch_NewDay(10);
    EXPECT_EQ(GetFriendship(2), cycles);
    Ranch_ChooseOutside();
    for (i = 0; i < RANCH_OUTSIDE_COUNT; i++)
        EXPECT_NE(RANCH->outside[i], 3);
    ASSUME(Ranch_TakeMon(0));
    ASSUME(Ranch_TakeMon(1));
    EXPECT(!Ranch_HasHerder());
    EXPECT(!Ranch_HasWorker(RANCH_WORK_HERDING));
    RANCH->loanPaymentsLeft = 0;
    EXPECT_EQ(Ranch_GetNews(), RANCH_NEWS_PAIR_EGG); // an empty bin doesn't matter to an egg
    EXPECT(Ranch_HatchEgg(2));
    EXPECT(!Ranch_HasHerder());
    EXPECT(!Ranch_HasWorker(RANCH_WORK_HERDING));
    RANCH->feed = 9;
    Ranch_NewDay(2);
    EXPECT(Ranch_HasHerder());
}

TEST("Ranch: taking a parent home ends the pair, and their egg still hatches")
{
    u32 personality, taken = 0;

    PARAMETRIZE { taken = 0; }
    PARAMETRIZE { taken = 1; }
    StartBreeding();
    SetParty(0, SPECIES_WOBBUFFET);
    AddPair();
    ASSUME(Ranch_LayEgg(0));
    personality = Personality(2);
    EXPECT(Ranch_TakeMon(taken));
    EXPECT_EQ(Ranch_GetPairOf(taken ^ 1), RANCH_NONE);
    EXPECT_EQ(Ranch_GetNest(0), RANCH_NEST_EGG);
    AddAnimal(SPECIES_MILTANK, MON_FEMALE); // in the same place. It isn't the other one's mate
    EXPECT_EQ(Ranch_GetParent(0, 0), RANCH_NONE);
    Ranch_NewDay(40);
    EXPECT_EQ(Ranch_GetNest(0), RANCH_NEST_READY);
    EXPECT(Ranch_HatchEgg(2));
    EXPECT_EQ(Personality(2), personality);
    EXPECT_EQ(Ranch_GetNest(0), RANCH_NEST_EMPTY);
    EXPECT_EQ(Ranch_CountHerd() + CalculatePlayerPartyCount(), 5);
}

TEST("Ranch: an egg can be taken along if there's room in the party, and then the nest's empty")
{
    u32 i, personality;

    StartBreeding();
    AddPair();
    for (i = 0; i < PARTY_SIZE; i++)
        SetParty(i, SPECIES_WOBBUFFET);
    ASSUME(Ranch_LayEgg(0));
    personality = Personality(2);
    EXPECT_EQ(Ranch_CheckTake(2), RANCH_PARTY_FULL);
    EXPECT(!Ranch_TakeMon(2));
    EXPECT_EQ(Ranch_GetNest(0), RANCH_NEST_EGG);
    ZeroMonData(PartyMon(5));
    CalculatePlayerPartyCount();
    EXPECT(Ranch_TakeMon(2));
    EXPECT(GetMonData(PartyMon(5), MON_DATA_IS_EGG));
    EXPECT_EQ(GetMonData(PartyMon(5), MON_DATA_PERSONALITY), personality);
    EXPECT_EQ(Ranch_GetNest(0), RANCH_NEST_PAIR);
    EXPECT_EQ(Ranch_CountHerd(), 2);
    EXPECT_EQ(Ranch_CheckMon(5), RANCH_NOT_AN_EGG); // it can't be put back
    EXPECT(Ranch_LayEgg(0)); // and they can have another
    EXPECT_NE(Personality(2), personality);
}

// Everything that can happen, in any order. Whoever's been seen once is always in exactly one place, and nobody else turns up
TEST("Ranch: nobody's lost or doubled, whatever pairs, eggs, hatching, orders and days away do")
{
    u32 i, j, slot, known = 0, count, seen, laid = 0, hatched = 0, sold = 0, taken = 0;
    u32 *ids, run = 0;

    for (i = 1; i <= 6; i++)
        PARAMETRIZE { run = i; }
    SeedRng(run * 104729);
    ids = AllocZeroed(400 * sizeof(u32));

    StartBreeding();
    RANCH->buildings |= 1 << RANCH_BUILDING_HATCHERY;
    if (Random() % 2)
        RANCH->buildings |= 1 << RANCH_BUILDING_PADDOCK2;
    Ranch_DidQuest(RANCH_QUEST_BREED);
    SetParty(0, SPECIES_WOBBUFFET);
    for (i = 0; i < 4; i++)
        AddAnimal(i < 2 ? SPECIES_WOOLOO : SPECIES_LECHONK, i % 2 ? MON_FEMALE : MON_MALE);
    ids[known++] = GetMonData(PartyMon(0), MON_DATA_PERSONALITY);
    for (i = 0; i < 4; i++)
        ids[known++] = Personality(i);
    for (i = 0; i < 700; i++)
    {
        u32 animal = Random() % RANCH_HERD_COUNT, nest = Random() % 2, before = 0, gone = RANCH_NONE;

        RANCH->feed = Random() % 4 ? 99 : 0;
        switch (Random() % 9)
        {
        case 0: Ranch_SetPair(nest, animal, Random() % RANCH_HERD_COUNT); break;
        case 1: Ranch_LeaveMon(Random() % PARTY_SIZE); break;
        case 2: if (Random() % 6 == 0) taken += Ranch_TakeMon(animal); break;
        case 3:
        case 4: hatched += Ranch_HatchEgg(Ranch_GetEgg(nest)); break;
        case 5: Ranch_NewDay(1 + Random() % 70); break;
        case 6: Ranch_NewDay(1); break;
        case 7: Ranch_LayEgg(nest); break;
        case 8:
            RANCH->order = (struct RanchOrder){.species = GetBoxMonData(Ranch_GetMon(animal), MON_DATA_SPECIES), .stars = 1, .daysLeft = 5};
            before = Personality(animal);
            memset(gSaveBlock3Ptr->allotment.goods, 0, sizeof(gSaveBlock3Ptr->allotment.goods)); // or the store fills up, and nobody can go
            Ranch_Collect(animal);
            if (Ranch_SellToOrder(animal))
                gone = before, sold++;
            break;
        }
        // the one that was sold is gone
        for (j = 0; gone != RANCH_NONE && j < known; j++)
        {
            if (ids[j] == gone)
                ids[j] = ids[--known];
        }
        // anybody new has to be an egg in a nest
        for (animal = 0; animal < RANCH_HERD_COUNT; animal++)
        {
            for (j = 0; Ranch_IsHere(animal) && j < known && ids[j] != Personality(animal); j++)
                ;
            if (!Ranch_IsHere(animal) || j != known)
                continue;
            EXPECT(Ranch_GetEgg(0) == animal || Ranch_GetEgg(1) == animal);
            ASSUME(known < 400);
            ids[known++] = Personality(animal);
            laid++;
        }
        count = CalculatePlayerPartyCount() + Ranch_CountHerd();
        EXPECT_EQ(count, known);
        for (j = 0; j < known; j++)
        {
            seen = 0;
            for (slot = 0; slot < PARTY_SIZE; slot++)
                seen += GetMonData(PartyMon(slot), MON_DATA_SPECIES) != SPECIES_NONE && GetMonData(PartyMon(slot), MON_DATA_PERSONALITY) == ids[j];
            for (animal = 0; animal < RANCH_HERD_COUNT; animal++)
                seen += Ranch_IsHere(animal) && Personality(animal) == ids[j];
            EXPECT_EQ(seen, 1);
        }
        EXPECT_LE(Ranch_CountHerd(), Ranch_GetCapacity());
        // anybody in a pair is there, and in only one
        for (animal = 0; animal < RANCH_HERD_COUNT; animal++)
        {
            for (seen = 0, j = 0; j < 4; j++)
                seen += RANCH->pairs[j / 2][j % 2] == animal + 1;
            EXPECT_LE(seen, 1);
            if (seen)
                EXPECT(Ranch_IsHere(animal) && !Ranch_IsEgg(animal));
        }
    }
    Test_MgbaPrintf("laid %d, hatched %d, taken %d, sold %d", laid, hatched, taken, sold);
    EXPECT_GT(laid, 2);
    EXPECT_GT(hatched, 2);
    EXPECT_GT(taken, 0);
    EXPECT_GT(sold, 0);
    Free(ids);
}

TEST("Ranch: a Mirror Herb passes an egg move on when two are paired, as on Four Island")
{
    u32 i, found = 0;
    u16 move = MOVE_CURSE, none = MOVE_NONE;

    StartBreeding();
    AddAnimal(SPECIES_MILTANK, MON_FEMALE);
    AddAnimal(SPECIES_TAUROS, MON_MALE);
    SetBoxMonData(Ranch_GetMon(1), MON_DATA_MOVE1, &move);
    for (i = 1; i < MAX_MON_MOVES; i++)
        SetBoxMonData(Ranch_GetMon(0), MON_DATA_MOVE1 + i, &none);
    EXPECT(Ranch_SetPair(0, 0, 1));
    for (i = 0; i < MAX_MON_MOVES; i++)
        found += GetBoxMonData(Ranch_GetMon(0), MON_DATA_MOVE1 + i) == MOVE_CURSE;
    EXPECT_EQ(found, 0);
    Hold(0, ITEM_MIRROR_HERB);
    EXPECT(Ranch_SetPair(0, 0, 1));
    for (i = 0; i < MAX_MON_MOVES; i++)
        found += GetBoxMonData(Ranch_GetMon(0), MON_DATA_MOVE1 + i) == MOVE_CURSE;
    EXPECT_EQ(found, 1);
}

TEST("Ranch: Ditto can stay, makes nothing, and gets along with nearly anybody")
{
    StartBreeding();
    ASSUME(Leave(SPECIES_DITTO) == 0);
    SetIVs(0, 31, 255);
    RANCH->feed = 50;
    Ranch_NewDay(10);
    EXPECT_EQ(RANCH->animals[0].produce + 0, 0);
    EXPECT_EQ(Ranch_Collect(0), 0);
    EXPECT_EQ(Ranch_CountReady(RANCH_WORK_NONE), 0);
    AddAnimal(SPECIES_TAUROS, MON_MALE);
    EXPECT(Ranch_SetPair(0, 0, 1));
    EXPECT(Ranch_LayEgg(0));
    EXPECT_EQ(GetBoxMonData(Ranch_GetMon(2), MON_DATA_SPECIES), SPECIES_TAUROS);
}

TEST("Ranch: a breeding order is for something the herd could have, and lapses after two weeks")
{
    u32 i, stars = 0;

    StartBreeding();
    AddAnimal(SPECIES_DUBWOOL, MON_MALE);
    AddAnimal(SPECIES_WOOLOO, MON_FEMALE);
    AddAnimal(SPECIES_TAUROS, MON_MALE);
    AddAnimal(SPECIES_COMBEE, MON_FEMALE);
    Ranch_NewOrder();
    EXPECT_EQ(RANCH->order.species, SPECIES_NONE); // Deng's lesson comes first
    Ranch_DidQuest(RANCH_QUEST_BREED);
    for (i = 0; i < 100; i++)
    {
        Ranch_NewOrder();
        EXPECT_EQ(RANCH->order.species, SPECIES_WOOLOO); // nobody could have a Tauros here, or a Combee
        EXPECT_GE(RANCH->order.stars, 2);
        EXPECT_LE(RANCH->order.stars, 5);
        EXPECT_GE(Ranch_GetOrderPays(), 3000);
        EXPECT_LE(Ranch_GetOrderPays(), 15000);
        stars |= 1 << RANCH->order.stars;
    }
    EXPECT_EQ(stars, 0x3C);
    RANCH->order.stars = 5;
    Ranch_NewDay(13);
    EXPECT_EQ(RANCH->order.species, SPECIES_WOOLOO);
    EXPECT_EQ(RANCH->order.daysLeft, 1);
    Ranch_NewDay(1);
    EXPECT(RANCH->order.species == SPECIES_NONE || RANCH->order.daysLeft == 14);
    EXPECT_EQ(Ranch_CountHerd(), 4);
}

TEST("Ranch: only the right Pokémon goes to an order, once, and it's paid for")
{
    u32 egg;

    StartBreeding();
    AddPair();
    Ranch_DidQuest(RANCH_QUEST_BREED);
    SetMoney(&gSaveBlock1Ptr->money, 100);
    RANCH->order = (struct RanchOrder){.species = SPECIES_WOOLOO, .stars = 4, .daysLeft = 9};
    SetIVs(0, 31, 255);
    EXPECT_EQ(Ranch_CheckOrder(0), RANCH_ORDER_NOT_BRED); // however good it is, the player caught this one
    ASSUME(Ranch_LayEgg(0));
    egg = Ranch_GetEgg(0);
    EXPECT_EQ(Ranch_CheckOrder(egg), RANCH_ORDER_EGG);
    Ranch_NewDay(1);
    ASSUME(Ranch_HatchEgg(egg));
    SetIVs(egg, 10, 120);
    EXPECT_EQ(Ranch_CheckOrder(egg), RANCH_ORDER_STARS);
    EXPECT(!Ranch_SellToOrder(egg));
    SetIVs(egg, 31, 120);
    Hold(egg, ITEM_ORAN_BERRY);
    EXPECT_EQ(Ranch_CheckOrder(egg), RANCH_ORDER_ITEM);
    Hold(egg, ITEM_NONE);
    RANCH->animals[egg].produce = 1;
    EXPECT_EQ(Ranch_CheckOrder(egg), RANCH_ORDER_PRODUCE);
    RANCH->animals[egg].produce = 0;
    RANCH->pairs[1][0] = egg + 1;
    EXPECT_EQ(Ranch_CheckOrder(egg), RANCH_ORDER_PAIRED);
    RANCH->pairs[1][0] = 0;
    RANCH->order.species = SPECIES_MAREEP;
    EXPECT_EQ(Ranch_CheckOrder(egg), RANCH_ORDER_OTHER_KIND);
    RANCH->order.species = SPECIES_WOOLOO;
    EXPECT_EQ(Ranch_CheckOrder(egg), RANCH_ORDER_FITS);
    EXPECT_EQ(Ranch_CheckOrder(egg + 1), RANCH_ORDER_NONE);
    EXPECT(Ranch_SellToOrder(egg));
    EXPECT_EQ(RANCH->account, 9000);
    EXPECT_EQ(RANCH->books[0][RANCH_BOOK_ORDERS], 9000);
    EXPECT(!Ranch_IsHere(egg));
    EXPECT_EQ(Ranch_CountHerd(), 2);
    EXPECT(!Ranch_SellToOrder(egg));
    EXPECT_EQ(Ranch_CheckOrder(0), RANCH_ORDER_NONE);
    EXPECT_EQ(RANCH->account, 9000);
    EXPECT_EQ(GetMoney(&gSaveBlock1Ptr->money), 100);
}

TEST("Ranch: a ranch from before breeding carries on as it was")
{
    u32 i;
    struct BoxPokemon *before = Alloc(6 * sizeof(*before));

    StartRanch();
    for (i = 0; i < 6; i++)
        AddAnimal(i % 2 ? SPECIES_MILTANK : SPECIES_DUBWOOL, i % 2 ? MON_FEMALE : MON_MALE);
    RANCH->quest = RANCH_QUEST_BREED; // where phase 8 left it, with the lesson's five before it done
    RANCH->questsDone = 0x3E;
    RANCH->feed = 40;
    for (i = 0; i < 6; i++)
        before[i] = *Ranch_GetMon(i);
    EXPECT_EQ(Ranch_GetQuestState(), RANCH_QUEST_TO_DO);
    EXPECT_EQ(Ranch_GetNest(0), RANCH_NEST_EMPTY);
    EXPECT_EQ(RANCH->order.species, SPECIES_NONE);
    EXPECT_EQ(Ranch_CountAnimals(), 6);
    for (i = 0; i < 6; i++)
        EXPECT_EQ(memcmp(&before[i], Ranch_GetMon(i), sizeof(*before)), 0);
    Ranch_NewDay(30);
    EXPECT_EQ(Ranch_CountHerd(), 6);
    EXPECT_EQ(RANCH->order.species, SPECIES_NONE);
    for (i = 0; i < 6; i++)
        EXPECT_EQ(Personality(i), GetBoxMonData(&before[i], MON_DATA_PERSONALITY));
    Free(before);
}

TEST("Ranch: the old sailor waits for the last quest and for the Champion, whichever comes last")
{
    u32 quest = 0, champion = 0;

    PARAMETRIZE { quest = RANCH_QUEST_COUNT - 1; champion = TRUE; }
    PARAMETRIZE { quest = RANCH_QUEST_COUNT; champion = FALSE; }
    PARAMETRIZE { quest = RANCH_QUEST_COUNT; champion = TRUE; }
    StartRanch();
    RANCH->quest = quest;
    if (champion)
        FlagSet(FLAG_SYS_GAME_CLEAR);
    else
        FlagClear(FLAG_SYS_GAME_CLEAR);
    Ranch_PlaceObjects();
    EXPECT_EQ(!FlagGet(FLAG_TEMP_1B), quest == RANCH_QUEST_COUNT && champion);
    FlagClear(FLAG_SYS_GAME_CLEAR);
}

TEST("Ranch: the old sailor's password is the one that opens the Sevii Islands")
{
    FlagClear(FLAG_VOYAGE_SEVII);
    StringCopy(gStringVar2, COMPOUND_STRING("Seagallop"));
    Voyage_CheckCode();
    EXPECT_EQ(gSpecialVar_Result, VOYAGE_DEST_SEVII);
    EXPECT(FlagGet(FLAG_VOYAGE_SEVII));
    FlagClear(FLAG_VOYAGE_SEVII);
}
