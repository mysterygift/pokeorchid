// Quest data (PSF Unbound Quest Menu format, include/quests.h). Edits to quests are made here.
// Quest names live in include/constants/quests.h (QUEST_GBA_BATTERIES ...); QUEST_9 onward are PSF's numbered
// placeholders, hidden until a script unlocks them. Tray text: 2 lines of about 26 characters.

#define sub_quest(i, n, d, m, s, st, t) {.id = i, .name = n, .desc = d, .map = m, .sprite = s, .spritetype = st, .type = t}
#define side_quest(n, d, dd, m, s, st, sq, ns) {.name = n, .desc = d, .donedesc = dd, .map = m, .sprite = s, .spritetype = st, .subquests = sq, .numSubquests = ns}

static const u8 sText_TosaPort[] = _("Tosa Port");
static const u8 sText_PinestampTown[] = _("Pinestamp Town");

// subquest ids are unique across all quests (bits in gSaveBlock2Ptr->subQuests)
static const struct SubQuest sSubQuests_GbaBatteries[QUEST_GBA_BATTERIES_SUB_COUNT] =
{
    sub_quest(0, COMPOUND_STRING("Find the kid's dad"), COMPOUND_STRING("He should be somewhere\naround the port."),
              sText_TosaPort, ITEM_CELL_BATTERY, ITEM, NULL),
    sub_quest(1, COMPOUND_STRING("Back to the fruit stall"), COMPOUND_STRING("Bring the Cell Battery\nto the kid."),
              sText_TosaPort, ITEM_CELL_BATTERY, ITEM, NULL),
};

#define PLACEHOLDER_QUEST(n) \
    side_quest(COMPOUND_STRING("Quest " #n), COMPOUND_STRING("Description " #n), COMPOUND_STRING("Completed quest " #n), \
               COMPOUND_STRING("Map " #n), OBJ_EVENT_GFX_WALLY, OBJECT, NULL, 0)

const struct SideQuest gSideQuests[QUEST_COUNT] =
{
    [QUEST_GBA_BATTERIES] = {
        .name = COMPOUND_STRING("Flat Batteries"),
        .desc = COMPOUND_STRING("A kid at the fruit stall wants\nto play on his GBA. Find his dad!"),
        .donedesc = COMPOUND_STRING("The kid's dad gave him\nsome batteries."),
        .map = sText_TosaPort, .sprite = ITEM_CELL_BATTERY, .spritetype = ITEM,
        .subquests = sSubQuests_GbaBatteries, .numSubquests = QUEST_GBA_BATTERIES_SUB_COUNT,
    },
    [QUEST_HEART_SCALE] = {
        .name = COMPOUND_STRING("Scale as old as Time"),
        .desc = COMPOUND_STRING("Show the old man by the\nlighthouse a Heart Scale."),
        .donedesc = COMPOUND_STRING("He proposed all over again.\nShe said yes, of course!"),
        .map = sText_TosaPort, .sprite = ITEM_HEART_SCALE, .spritetype = ITEM,
    },
    [QUEST_TASTE_OF_HOME] = {
        .name = COMPOUND_STRING("A Taste of Home"),
        .desc = COMPOUND_STRING("Bring the homesick Kalos\nartist an Old Gateau."),
        .donedesc = COMPOUND_STRING("One bite and he was back\nin Lumiose. Magnifique!"),
        .map = COMPOUND_STRING("Changu City"), .sprite = ITEM_OLD_GATEAU, .spritetype = ITEM,
    },
    [QUEST_FARM_SOW] = {
        .name = COMPOUND_STRING("First Seeds"),
        .desc = COMPOUND_STRING("Sow something in your bed at\nthe Pinestamp allotments."),
        .donedesc = COMPOUND_STRING("The old bed has something\nin it again."),
        .map = sText_PinestampTown, .sprite = ITEM_GROWTH_MULCH, .spritetype = ITEM,
    },
    [QUEST_FARM_WATER] = {
        .name = COMPOUND_STRING("A Good Soaking"),
        .desc = COMPOUND_STRING("Water a crop. It'll give\nmore when it's ripe."),
        .donedesc = COMPOUND_STRING("You kept the soil damp and\nthe seedlings happy."),
        .map = sText_PinestampTown, .sprite = ITEM_WAILMER_PAIL, .spritetype = ITEM,
    },
    [QUEST_FARM_HARVEST] = {
        .name = COMPOUND_STRING("Worth the Wait"),
        .desc = COMPOUND_STRING("Pick a ripe crop. It goes\ninto the farm store."),
        .donedesc = COMPOUND_STRING("Your first harvest, safe\nin the farm store."),
        .map = sText_PinestampTown, .sprite = ITEM_BIG_ROOT, .spritetype = ITEM,
    },
    [QUEST_FARM_MAKE] = {
        .name = COMPOUND_STRING("Made by Hand"),
        .desc = COMPOUND_STRING("Make something at the work\ntable in your cottage."),
        .donedesc = COMPOUND_STRING("Made from things you grew\nyourself."),
        .map = sText_PinestampTown, .sprite = ITEM_BERRY_POUCH, .spritetype = ITEM,
    },
    [QUEST_FARM_SELL] = {
        .name = COMPOUND_STRING("Market Day"),
        .desc = COMPOUND_STRING("Sell to a market stall. They\ncome on Wed. and Sat."),
        .donedesc = COMPOUND_STRING("Uncle Seng gave you a Lucky Egg.\nThere's more land to clear!"),
        .map = sText_PinestampTown, .sprite = ITEM_LUCKY_EGG, .spritetype = ITEM,
    },
    [QUEST_RANCH_PADDOCK] = {
        .name = COMPOUND_STRING("A Field of One's Own"),
        .desc = COMPOUND_STRING("Talk to Deng, down the road\nwest of the allotments."),
        .donedesc = COMPOUND_STRING("Your first paddock, and Deng\nto help you look after it."),
        .map = sText_PinestampTown, .sprite = ITEM_TOWN_MAP, .spritetype = ITEM,
    },
    [QUEST_RANCH_CARE] = {
        .name = COMPOUND_STRING("Two of a Kind"),
        .desc = COMPOUND_STRING("Feed both the Wooloo and brush\nthem, all on the same day."),
        .donedesc = COMPOUND_STRING("They made up their minds.\nThe pair are yours!"),
        .map = sText_PinestampTown, .sprite = ITEM_SOOTHE_BELL, .spritetype = ITEM,
    },
    [QUEST_RANCH_PHONE] = {
        .name = COMPOUND_STRING("Phone a Farmer"),
        .desc = COMPOUND_STRING("Call Deng from another town\nto hear how the herd is."),
        .donedesc = COMPOUND_STRING("Deng had some feed left over,\nand it went in your bin."),
        .map = sText_PinestampTown, .sprite = ITEM_TEACHY_TV, .spritetype = ITEM,
    },
    [QUEST_RANCH_WOOL] = {
        .name = COMPOUND_STRING("The First Fleece"),
        .desc = COMPOUND_STRING("Collect some wool, then sell\nit at the market."),
        .donedesc = COMPOUND_STRING("Deng made you a wool rug\nfor the cottage."),
        .map = sText_PinestampTown, .sprite = ITEM_SILK_SCARF, .spritetype = ITEM,
    },
    [QUEST_RANCH_FEED] = {
        .name = COMPOUND_STRING("Make Hay"),
        .desc = COMPOUND_STRING("Make some feed out of wheat\nat a work table."),
        .donedesc = COMPOUND_STRING("Deng taught you how to make\nbetter hay."),
        .map = sText_PinestampTown, .sprite = ITEM_RICH_MULCH, .spritetype = ITEM,
    },
    [QUEST_RANCH_BREED] = {
        .name = COMPOUND_STRING("Good Breeding"),
        .desc = COMPOUND_STRING("Pair up two of the herd, and\nhatch the egg they have."),
        .donedesc = COMPOUND_STRING("Deng gave you an Everstone\nfor the next one."),
        .map = sText_PinestampTown, .sprite = ITEM_EVERSTONE, .spritetype = ITEM,
    },
    [QUEST_RANCH_HANDS] = {
        .name = COMPOUND_STRING("Many Hands"),
        .desc = COMPOUND_STRING("Pay into the ranch's account,\nand hire somebody to help."),
        .donedesc = COMPOUND_STRING("Deng found you ¥3,000. It was\nin the barn all along."),
        .map = sText_PinestampTown, .sprite = OBJ_EVENT_GFX_CAMPER, .spritetype = OBJECT,
    },
    [QUEST_RANCH_BOOKS] = {
        .name = COMPOUND_STRING("Balancing the Books"),
        .desc = COMPOUND_STRING("Have the ranch's books end a\nmarket in profit."),
        .donedesc = COMPOUND_STRING("Deng will build a second paddock\nfor half the price."),
        .map = sText_PinestampTown, .sprite = OBJ_EVENT_GFX_FARMER_M, .spritetype = OBJECT,
    },
    [QUEST_17] = PLACEHOLDER_QUEST(17),
    [QUEST_18] = PLACEHOLDER_QUEST(18), [QUEST_19] = PLACEHOLDER_QUEST(19), [QUEST_20] = PLACEHOLDER_QUEST(20),
    [QUEST_21] = PLACEHOLDER_QUEST(21), [QUEST_22] = PLACEHOLDER_QUEST(22), [QUEST_23] = PLACEHOLDER_QUEST(23),
    [QUEST_24] = PLACEHOLDER_QUEST(24), [QUEST_25] = PLACEHOLDER_QUEST(25), [QUEST_26] = PLACEHOLDER_QUEST(26),
    [QUEST_27] = PLACEHOLDER_QUEST(27), [QUEST_28] = PLACEHOLDER_QUEST(28), [QUEST_29] = PLACEHOLDER_QUEST(29),
    [QUEST_30] = PLACEHOLDER_QUEST(30),
};
