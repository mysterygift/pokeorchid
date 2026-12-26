#ifndef GUARD_CONSTANTS_SEVII_H
#define GUARD_CONSTANTS_SEVII_H

// Wavebreak Voyages: where a voyage to the Sevii Islands lands (dev_scripts/voyages/sevii/build_sevii.py).
// One Island's harbour dock, in front of the ferry sailor; warp id 1 is a landing-only warp event on that cell.
#define SEVII_ARRIVAL_MAP      MAP_ONE_ISLAND_HARBOR
#define SEVII_ARRIVAL_WARP_ID  1
#define SEVII_ARRIVAL_X        8
#define SEVII_ARRIVAL_Y        4

// Every island harbour (MAP_<N>_ISLAND_HARBOR, Three's is reached from Three Isle Port) uses the same landing
// cell and warp id; the ferry sailor stands at (8,5) and Mr. Briney's boat at (8,7).
#define SEVII_HARBOR_LANDING_WARP_ID  1

// ---------------------------------------------------------------- the Sevii League (docs/orchid/sevii.md)
// The main flag and variable lists are full, so the Sevii Islands' own are in gSaveBlock3Ptr->sevii. FlagGet, VarGet and the rest know these
// ranges, so scripts use them like any others (setflag, goto_if_eq, an object's "flag"...). They're saved: add new ones at the end of a
// block, and never renumber one.
#define SEVII_FLAGS_START           0x4800
#define SEVII_FLAG_BYTES            48
#define SEVII_FLAGS_COUNT           (SEVII_FLAG_BYTES * 8)
#define SEVII_FLAGS_END             (SEVII_FLAGS_START + SEVII_FLAGS_COUNT - 1)
#define SEVII_VARS_START            0x4800
#define SEVII_VARS_COUNT            32
#define SEVII_VARS_END              (SEVII_VARS_START + SEVII_VARS_COUNT - 1)

// The Badges. They're apart from Tosa's on purpose: NUM_BADGES stays at 8, and these don't change obedience or field moves
#define NUM_SEVII_BADGES            8
#define FLAG_SEVII_BADGE01_GET      (SEVII_FLAGS_START + 0x00) // Alloy: Celio, One Island
#define FLAG_SEVII_BADGE02_GET      (SEVII_FLAGS_START + 0x01) // Mirage: Lostelle, Two Island
#define FLAG_SEVII_BADGE03_GET      (SEVII_FLAGS_START + 0x02) // Bramble: Janine, Three Island
#define FLAG_SEVII_BADGE04_GET      (SEVII_FLAGS_START + 0x03) // Tundra: Lorelei, Four Island
#define FLAG_SEVII_BADGE05_GET      (SEVII_FLAGS_START + 0x04) // Wisp: Morty, Five Island
#define FLAG_SEVII_BADGE06_GET      (SEVII_FLAGS_START + 0x05) // Chitin: Lucy, Six Island
#define FLAG_SEVII_BADGE07_GET      (SEVII_FLAGS_START + 0x06) // Monolith: Crag, Seven Island
#define FLAG_SEVII_BADGE08_GET      (SEVII_FLAGS_START + 0x07) // Apex: Lance, Navel Rock

#define FLAG_SEVII_LEAGUE_SIGNED    (SEVII_FLAGS_START + 0x08) // the player's name is in the League's book

// Each phase has a block of its own, so that two can be built at once
#define SEVII_FLAGS_ONE             (SEVII_FLAGS_START + 0x10) // S2: One Island, 24
#define FLAG_SEVII_MET_CELIO        (SEVII_FLAGS_ONE + 0x00) // he's explained the League
#define FLAG_SEVII_SWITCHBOARD_CORD (SEVII_FLAGS_ONE + 0x01) // the third cord, from the Trainer in the moon and drop room
#define FLAG_SEVII_SPA_REWARD       (SEVII_FLAGS_ONE + 0x02) // Celio's thanks for the relay
#define FLAG_SEVII_HIDE_CELIO_CENTER (SEVII_FLAGS_ONE + 0x03) // he's at his Gym
#define SEVII_FLAGS_TWO             (SEVII_FLAGS_START + 0x28) // S2: Two Island, 24
#define FLAG_SEVII_MIRROR_DOOR1     (SEVII_FLAGS_TWO + 0x00)
#define FLAG_SEVII_MIRROR_DOOR2     (SEVII_FLAGS_TWO + 0x01)
#define SEVII_FLAGS_THREE           (SEVII_FLAGS_START + 0x40) // S3: Three Island, 24
#define FLAG_SEVII_THREE_THANKS     (SEVII_FLAGS_THREE + 0x00) // the street's present, for a good night's sleep
#define SEVII_FLAGS_FOUR            (SEVII_FLAGS_START + 0x58) // S3: Four Island, 24
#define SEVII_FLAGS_FIVE            (SEVII_FLAGS_START + 0x70) // S4: Five Island, 40
#define FLAG_SEVII_RESORT_ROOM      (SEVII_FLAGS_FIVE + 0x00) // Tycoon Lee has given the player a room
#define FLAG_SEVII_HOLON_CRATE      (SEVII_FLAGS_FIVE + 0x01) // the punks' heavy crate has been read
#define FLAG_SEVII_LABYRINTH_EGG    (SEVII_FLAGS_FIVE + 0x02) // the Egg from the old man on the Water Labyrinth
#define FLAG_ITEM_SEVII_LOST_CAVE_SILK_SCARF (SEVII_FLAGS_FIVE + 0x03)
#define FLAG_ITEM_SEVII_LOST_CAVE_LAX_INCENSE (SEVII_FLAGS_FIVE + 0x04)
#define FLAG_ITEM_SEVII_LOST_CAVE_SEA_INCENSE (SEVII_FLAGS_FIVE + 0x05)
#define FLAG_ITEM_SEVII_LOST_CAVE_MAX_REVIVE (SEVII_FLAGS_FIVE + 0x06)
#define FLAG_ITEM_SEVII_LOST_CAVE_RARE_CANDY (SEVII_FLAGS_FIVE + 0x07)
#define SEVII_FLAGS_SIX             (SEVII_FLAGS_START + 0x98) // S5: Six Island, 32
#define FLAG_SEVII_LUCY_HIDES_WEST  (SEVII_FLAGS_SIX + 0x00) // hide and seek in Pattern Bush: which of three places she picked (neither: the top)
#define FLAG_SEVII_LUCY_HIDES_EAST  (SEVII_FLAGS_SIX + 0x01)
#define FLAG_SEVII_PATTERN_NIGHT    (SEVII_FLAGS_SIX + 0x02) // it's dark in Pattern Bush, whatever the clock says
#define FLAG_SEVII_DOTTED_WATCH     (SEVII_FLAGS_SIX + 0x03) // the scene at the Dotted Hole
#define FLAG_SEVII_LUCY_WALKS_HOME  (SEVII_FLAGS_SIX + 0x04) // and the one outside her Gym, after it
#define FLAG_ITEM_SEVII_GREEN_PATH_ULTRA_BALL (SEVII_FLAGS_SIX + 0x05)
#define FLAG_ITEM_SEVII_OUTCAST_ISLAND_PP_UP (SEVII_FLAGS_SIX + 0x06)
#define FLAG_ITEM_SEVII_OUTCAST_ISLAND_STAR_PIECE (SEVII_FLAGS_SIX + 0x07)
#define FLAG_ITEM_SEVII_OUTCAST_ISLAND_NET_BALL (SEVII_FLAGS_SIX + 0x0A)
#define FLAG_ITEM_SEVII_PATTERN_BUSH_SILVER_POWDER (SEVII_FLAGS_SIX + 0x08)
#define FLAG_ITEM_SEVII_ALTERING_CAVE_ABILITY_CAPSULE (SEVII_FLAGS_SIX + 0x09)
#define SEVII_FLAGS_SEVEN           (SEVII_FLAGS_START + 0xB8) // S6: Seven Island, 32
#define FLAG_SEVII_BOULDER1_FELL    (SEVII_FLAGS_SEVEN + 0x00) // Crag's Gym: the two boulders upstairs, gone down a hole
#define FLAG_SEVII_BOULDER2_FELL    (SEVII_FLAGS_SEVEN + 0x01)
#define FLAG_SEVII_HIDE_BOULDER_HOLE1 (SEVII_FLAGS_SEVEN + 0x02) // clear once a boulder lies under that hole, downstairs
#define FLAG_SEVII_HIDE_BOULDER_HOLE2 (SEVII_FLAGS_SEVEN + 0x03)
#define FLAG_SEVII_HIDE_BOULDER_HOLE3 (SEVII_FLAGS_SEVEN + 0x04)
#define FLAG_SEVII_BOULDER_DOOR     (SEVII_FLAGS_SEVEN + 0x05) // both switches have been down, and the stone door stays open
#define FLAG_ITEM_SEVII_TANOBY_LIGHT_CLAY (SEVII_FLAGS_SEVEN + 0x06) // Scufib Chamber
#define FLAG_ITEM_SEVII_TANOBY_PP_MAX (SEVII_FLAGS_SEVEN + 0x07) // Rixy Chamber
#define FLAG_ITEM_SEVII_TANOBY_STAR_PIECE (SEVII_FLAGS_SEVEN + 0x08) // Monean Chamber
#define SEVII_FLAGS_SEA             (SEVII_FLAGS_START + 0xD8) // S7: the sea routes, 24
#define FLAG_SEVII_TRENCH_OPEN      (SEVII_FLAGS_SEA + 0x00) // the boulder has gone from Soval Trench's cave. Hides it
#define FLAG_SEVII_SEA_DIVE_BALLS   (SEVII_FLAGS_SEA + 0x01) // the quiet angler's present
#define FLAG_ITEM_SEVII_UNDERWATER_HEART_SCALE (SEVII_FLAGS_SEA + 0x02)
#define FLAG_ITEM_SEVII_UNDERWATER_PEARL_STRING (SEVII_FLAGS_SEA + 0x03)
#define FLAG_ITEM_SEVII_UNDERWATER_DEEP_SEA_SCALE (SEVII_FLAGS_SEA + 0x04)
#define FLAG_ITEM_SEVII_UNDERWATER_MAX_ELIXIR (SEVII_FLAGS_SEA + 0x05)
#define FLAG_ITEM_SEVII_UNDERWATER_DEEP_SEA_TOOTH (SEVII_FLAGS_SEA + 0x06)
#define FLAG_ITEM_SEVII_UNDERWATER_SPLASH_PLATE (SEVII_FLAGS_SEA + 0x07)
#define FLAG_ITEM_SEVII_UNDERWATER_RARE_CANDY (SEVII_FLAGS_SEA + 0x08)
#define FLAG_ITEM_SEVII_UNDERWATER_PP_MAX (SEVII_FLAGS_SEA + 0x09)
#define FLAG_ITEM_SEVII_UNDERWATER_COMET_SHARD (SEVII_FLAGS_SEA + 0x0A)
#define FLAG_ITEM_SEVII_SEA_ROUTE_D_SHELL_BELL (SEVII_FLAGS_SEA + 0x0B)
#define FLAG_ITEM_SEVII_SEA_ROUTE_A_BIG_NUGGET (SEVII_FLAGS_SEA + 0x0C) // in the lagoon you dive into
#define FLAG_ITEM_SEVII_SEA_ROUTE_C_BOTTLE_CAP (SEVII_FLAGS_SEA + 0x0D) // in the lagoon you dive into
#define SEVII_FLAGS_NINE            (SEVII_FLAGS_START + 0xF0) // S8 and S9: Nine Island and Navel Rock, 32
#define FLAG_VISITED_NINE_ISLAND    (SEVII_FLAGS_NINE + 0x00) // set on entering the island (fly, region map)
#define FLAG_SEVII_NINE_FERRY       (SEVII_FLAGS_NINE + 0x01) // the old sailor's said that he goes there
#define FLAG_SEVII_NINE_DRAGON_SCALE (SEVII_FLAGS_NINE + 0x02) // the fisher's present
#define FLAG_ITEM_SEVII_NINE_ISLAND_DRAGON_FANG (SEVII_FLAGS_NINE + 0x03)
#define FLAG_ITEM_SEVII_NINE_ISLAND_MAX_REVIVE (SEVII_FLAGS_NINE + 0x04)
#define FLAG_ITEM_SEVII_NINE_ISLAND_PP_UP (SEVII_FLAGS_NINE + 0x05)
#define FLAG_SEVII_NINE_SWEEPER     (SEVII_FLAGS_NINE + 0x06) // the shrine keeper's word: the ticket seller lets the player up for nothing
#define FLAG_SEVII_NINE_LANCE_LEFT  (SEVII_FLAGS_NINE + 0x07) // the measurers are beaten, and Lance has flown down to his Gym
#define FLAG_SEVII_CELIO_QUAKE      (SEVII_FLAGS_NINE + 0x08) // Celio has told the player what's gone from the machine
#define FLAG_ITEM_SEVII_NAVEL_ROCK_MAX_ELIXIR (SEVII_FLAGS_NINE + 0x09)
#define FLAG_ITEM_SEVII_NAVEL_ROCK_SACRED_ASH (SEVII_FLAGS_NINE + 0x0A)
#define FLAG_ITEM_SEVII_NAVEL_ROCK_BIG_NUGGET (SEVII_FLAGS_NINE + 0x0B)
#define SEVII_FLAGS_LAB             (SEVII_FLAGS_START + 0x110) // S10: the laboratory, 32
#define FLAG_SEVII_LAB_FABA_GONE    (SEVII_FLAGS_LAB + 0x00) // Faba's been taken away, and Lee with him
#define FLAG_ITEM_SEVII_LAB_MAX_REVIVE (SEVII_FLAGS_LAB + 0x01)
#define SEVII_FLAGS_SHRINES         (SEVII_FLAGS_START + 0x130) // S11: the shrines and the caves, 32
#define FLAG_SEVII_GOT_WHIRLPOOL    (SEVII_FLAGS_SHRINES + 0x00) // Marina's present at Resort Gorgeous: HM05 Whirlpool
#define FLAG_SEVII_CAUGHT_LUGIA     (SEVII_FLAGS_SHRINES + 0x01) // the Bronze Shrine. Until then it comes back
#define FLAG_SEVII_CAUGHT_HO_OH     (SEVII_FLAGS_SHRINES + 0x02) // the Tin Shrine
#define FLAG_SEVII_CAUGHT_KYOGRE    (SEVII_FLAGS_SHRINES + 0x03) // the end of Soval Trench
#define FLAG_SEVII_CAUGHT_GROUDON   (SEVII_FLAGS_SHRINES + 0x04) // the far end of Magma Pass
#define FLAG_SEVII_MAXIE_GONE       (SEVII_FLAGS_SHRINES + 0x05) // he's said his piece in Magma Pass and gone
#define FLAG_SEVII_BRONZE_SAGE      (SEVII_FLAGS_SHRINES + 0x06) // the sage at the Bronze Shrine has spoken
#define FLAG_SEVII_TIN_SAGE         (SEVII_FLAGS_SHRINES + 0x07) // and at the Tin Shrine
#define FLAG_ITEM_SEVII_EMBER_VENTS_FIRE_STONE (SEVII_FLAGS_SHRINES + 0x08)
#define FLAG_ITEM_SEVII_EMBER_VENTS_MAX_REVIVE (SEVII_FLAGS_SHRINES + 0x09)
#define FLAG_ITEM_SEVII_EMBER_VENTS_HEAT_ROCK (SEVII_FLAGS_SHRINES + 0x0A)
#define FLAG_ITEM_SEVII_MAGMA_PASS_MAGMARIZER (SEVII_FLAGS_SHRINES + 0x0B)
#define FLAG_ITEM_SEVII_MAGMA_PASS_PP_MAX (SEVII_FLAGS_SHRINES + 0x0C)
#define FLAG_ITEM_SEVII_WHIRL_SEA_PEARL_STRING (SEVII_FLAGS_SHRINES + 0x0D)
#define SEVII_FLAGS_CUP             (SEVII_FLAGS_START + 0x150) // S12: the Navel Cup, 16
#define FLAG_SEVII_CUP_WON          (SEVII_FLAGS_CUP + 0x00) // the Navel Cup won at least once
#define SEVII_FLAGS_DAILY           (SEVII_FLAGS_START + 0x160) // cleared every day, 32
#define SEVII_FLAGS_DAILY_BYTES     4
#define FLAG_SEVII_DAILY_CELIO      (SEVII_FLAGS_DAILY + 0x00) // beaten Celio again today
#define FLAG_SEVII_DAILY_LOSTELLE   (SEVII_FLAGS_DAILY + 0x01) // beaten Lostelle again today
#define FLAG_SEVII_DAILY_JANINE     (SEVII_FLAGS_DAILY + 0x02) // beaten Janine again today
#define FLAG_SEVII_DAILY_LORELEI    (SEVII_FLAGS_DAILY + 0x03) // beaten Lorelei again today
#define FLAG_SEVII_DAILY_MORTY      (SEVII_FLAGS_DAILY + 0x04) // beaten Morty again today
#define FLAG_SEVII_DAILY_LUCY       (SEVII_FLAGS_DAILY + 0x05) // beaten Lucy again today
#define FLAG_SEVII_DAILY_CRAG       (SEVII_FLAGS_DAILY + 0x06) // beaten Crag again today
#define FLAG_SEVII_DAILY_LANCE      (SEVII_FLAGS_DAILY + 0x07) // beaten Lance again today
#define FLAG_SEVII_DAILY_CUP        (SEVII_FLAGS_DAILY + 0x08) // won the Navel Cup today
#define FLAG_SEVII_DAILY_RUINS_1     (SEVII_FLAGS_DAILY + 0x09) // the Abyssal Ruins: the day's find 1 picked up
#define FLAG_SEVII_DAILY_RUINS_2     (SEVII_FLAGS_DAILY + 0x0A) // the Abyssal Ruins: the day's find 2 picked up
#define FLAG_SEVII_DAILY_RUINS_3     (SEVII_FLAGS_DAILY + 0x0B) // the Abyssal Ruins: the day's find 3 picked up
#define FLAG_SEVII_DAILY_RUINS_4     (SEVII_FLAGS_DAILY + 0x0C) // the Abyssal Ruins: the day's find 4 picked up
#define FLAG_SEVII_DAILY_RUINS_5     (SEVII_FLAGS_DAILY + 0x0D) // the Abyssal Ruins: the day's find 5 picked up
#define FLAG_SEVII_DAILY_RUINS_6     (SEVII_FLAGS_DAILY + 0x0E) // the Abyssal Ruins: the day's find 6 picked up
#define FLAG_SEVII_DAILY_RUINS_7     (SEVII_FLAGS_DAILY + 0x0F) // the Abyssal Ruins: the day's find 7 picked up
#define FLAG_SEVII_DAILY_RUINS_8     (SEVII_FLAGS_DAILY + 0x10) // the Abyssal Ruins: the day's find 8 picked up
#define FLAG_SEVII_DAILY_RUINS_9     (SEVII_FLAGS_DAILY + 0x11) // the Abyssal Ruins: the day's find 9 picked up
#define FLAG_SEVII_DAILY_RUINS_10    (SEVII_FLAGS_DAILY + 0x12) // the Abyssal Ruins: the day's find 10 picked up
#define FLAG_SEVII_DAILY_RUINS_11    (SEVII_FLAGS_DAILY + 0x13) // the Abyssal Ruins: the day's find 11 picked up
#define FLAG_SEVII_DAILY_RUINS_12    (SEVII_FLAGS_DAILY + 0x14) // the Abyssal Ruins: the day's find 12 picked up

// The chapters of the story, and each island's quest. An island's quest counts up from 0, and its values are named beside its flags
#define VAR_SEVII_STORY             (SEVII_VARS_START + 0x00) // SEVII_STORY_*
#define VAR_SEVII_ONE               (SEVII_VARS_START + 0x01)
#define VAR_SEVII_TWO               (SEVII_VARS_START + 0x02)
#define VAR_SEVII_THREE             (SEVII_VARS_START + 0x03)
#define VAR_SEVII_FOUR              (SEVII_VARS_START + 0x04)
#define VAR_SEVII_FIVE              (SEVII_VARS_START + 0x05)
#define VAR_SEVII_SIX               (SEVII_VARS_START + 0x06)
#define VAR_SEVII_SEVEN             (SEVII_VARS_START + 0x07)
#define VAR_SEVII_NINE              (SEVII_VARS_START + 0x08)
#define VAR_SEVII_LEE               (SEVII_VARS_START + 0x09)
#define VAR_SEVII_LAB               (SEVII_VARS_START + 0x0A)
#define VAR_SEVII_BIRDS             (SEVII_VARS_START + 0x0B)
#define VAR_SEVII_CUP               (SEVII_VARS_START + 0x0C)
#define VAR_SEVII_AIR               (SEVII_VARS_START + 0x0D) // Eight Island: steps of air left in the Abyssal Ruins (0-300)
#define VAR_SEVII_ECHO              (SEVII_VARS_START + 0x0E) // the Echo Halls: right turns taken (0-4)
#define VAR_SEVII_BILLY             (SEVII_VARS_START + 0x0F) // Billy Billions: bits 0-6, the relics sold since his last whole set
#define VAR_SEVII_RUINS_SEED        (SEVII_VARS_START + 0x18) // the day's scatter in the ruins, rolled when the day changes

// Eight Island: lists for EightIsland_PushHeld (src/eight_island.c)
#define EIGHT_LIST_RELICS           0
#define EIGHT_LIST_FOSSILS          1
#define EIGHT_LIST_TOPS             2
#define EIGHT_LIST_BOTTOMS          3
#define RUINS_AIR                   300 // steps of air on each dive
#define RUINS_OUT_OF_AIR            1000 // VAR_SEVII_AIR after running out, till you come to on the beach (under 0x4000: map script tables read values as var ids)

#define SEVII_ONE_GYM_OPEN          1 // the book's signed, and Celio has gone to his Gym
#define SEVII_ONE_SPA_ASKED         2 // Ember Spa is too hot: ask Celio for a relay
#define SEVII_ONE_SPA_PART          3
#define SEVII_ONE_SPA_FITTED        4
#define SEVII_ONE_SPA_DONE          5
#define SEVII_TWO_ASKED             1 // Lostelle's father: she's gone after Toby, to Berry Forest
#define SEVII_TWO_GYM_OPEN          2 // Toby's home, and so is she
#define SEVII_THREE_ASKED           1 // Janine's note, or the men in the road: she's one of the bikers
#define SEVII_THREE_GYM_OPEN        2 // found, and the night drivers have been told off
#define SEVII_FOUR_ASKED            1 // Lorelei's note: she's in Icefall Cave
#define SEVII_FOUR_CAVE_CLEAR       2 // Lee's ice cutters have gone
#define SEVII_FOUR_LAPRAS_OUT       3 // the chamber's under water; Lorelei and the Lapras are by the pond
#define SEVII_FOUR_GYM_OPEN         4
#define SEVII_FIVE_ASKED            1 // the spirits have left the pillar, and Morty's followed them into Lost Cave
#define SEVII_FIVE_CAVE             2 // Morty's been found in the last chamber, and the spirits have gone under the resort
#define SEVII_FIVE_GYM_OPEN         3 // the counter in the cellar's off, and he's home
#define SEVII_SIX_HIDING            1 // Lucy's lost the quiet game, and she's hiding in Pattern Bush
#define SEVII_SIX_LIGHTS            2 // found. She wants to count the lights there, after dark
#define SEVII_SIX_GYM_OPEN          3 // beaten at that as well, and the two of them have seen the Dotted Hole opened with a key
#define SEVII_SEVEN_QUARRY          1 // Grand Table is cutting Sevault Canyon, and Crag's in the way
#define SEVII_SEVEN_GYM_OPEN        2 // they've gone, and Crag's home
#define SEVII_SEVEN_KEY             3 // the Badge is won: Crag's at Tanoby Key
#define SEVII_SEVEN_RUINS           4 // the seven chambers are open, and Crag's in the last of them
#define SEVII_SEVEN_DONE            5 // the walls have been read
#define SEVII_NINE_TICKET           1 // the Rock is open: a ticket, or the keeper's word
#define SEVII_NINE_GYM_OPEN         2 // the measurers have gone from the top, and Lance is in his Gym
#define SEVII_LAB_OFF               1 // Faba's beaten and the machine's off: the weather clears
#define SEVII_LAB_DONE              2 // Looker and Anabel have been, and the player has the gems for Celio

// each Gym's puzzle: which way it's set. 0x10 to 0x17, in the Badges' order
#define VAR_SEVII_GYM_PUZZLES       (SEVII_VARS_START + 0x10)
#define VAR_SEVII_GYM_PUZZLE_STOVES (VAR_SEVII_GYM_PUZZLES + 3) // the Cold Count: the stoves that burn the player's coal
#define VAR_SEVII_GYM_PUZZLE_LANTERNS (VAR_SEVII_GYM_PUZZLES + 4) // the Vault: lanterns lit, and wisps that are in them
#define VAR_SEVII_GYM_PUZZLE_SILK   (VAR_SEVII_GYM_PUZZLES + 5) // the Silk Curtains: how far in, and what's behind each curtain

#define SILK_CURTAIN_BATTLE         0
#define SILK_CURTAIN_PAIR           1
#define SILK_CURTAIN_POWDER         2
#define SILK_CURTAIN_REST           3
#define SILK_CURTAIN_NOTHING        4
#define SILK_CURTAIN_KINDS          5

#define SEVII_STORY_NONE            0
#define SEVII_STORY_SIGNED          1 // Celio's League has a challenger
#define SEVII_STORY_QUAKE           2 // the eighth Badge, and the gems are gone
#define SEVII_STORY_WEATHER         3 // Celio's rung, and the sun and the rain have come
#define SEVII_STORY_KEY             4 // Lee has handed over the key to the laboratory
#define SEVII_STORY_FINISHED        5 // FLAG_SEVII_ARC_FINISHED is set as well, for Tanoby Delta

#endif // GUARD_CONSTANTS_SEVII_H
