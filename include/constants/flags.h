#ifndef GUARD_CONSTANTS_FLAGS_H
#define GUARD_CONSTANTS_FLAGS_H

#include "constants/trainers.h"
#include "constants/opponents.h"
#include "constants/rematches.h"
#include "constants/sevii.h" // the Sevii League's own: FLAG_SEVII_*


// Temporary Flags
// These temporary flags are are cleared every time a map is loaded. They are used
// for things like shortening an NPCs introduction text if the player already spoke
// to them once.
#define TEMP_FLAGS_START 0x0
#define FLAG_TEMP_1      (TEMP_FLAGS_START + 0x1)
#define FLAG_TEMP_2      (TEMP_FLAGS_START + 0x2)
#define FLAG_TEMP_3      (TEMP_FLAGS_START + 0x3)
#define FLAG_TEMP_4      (TEMP_FLAGS_START + 0x4)
#define FLAG_TEMP_5      (TEMP_FLAGS_START + 0x5)  // Unused Flag
#define FLAG_TEMP_6      (TEMP_FLAGS_START + 0x6)  // Unused Flag
#define FLAG_TEMP_7      (TEMP_FLAGS_START + 0x7)  // Unused Flag
#define FLAG_TEMP_8      (TEMP_FLAGS_START + 0x8)  // Unused Flag
#define FLAG_TEMP_9      (TEMP_FLAGS_START + 0x9)  // Unused Flag
#define FLAG_TEMP_A      (TEMP_FLAGS_START + 0xA)  // Unused Flag
#define FLAG_TEMP_B      (TEMP_FLAGS_START + 0xB)  // Unused Flag
#define FLAG_TEMP_C      (TEMP_FLAGS_START + 0xC)  // Unused Flag
#define FLAG_TEMP_D      (TEMP_FLAGS_START + 0xD)  // Unused Flag
#define FLAG_TEMP_E      (TEMP_FLAGS_START + 0xE)  // When set, follower Pokémon won't be spawned
#define FLAG_TEMP_F      (TEMP_FLAGS_START + 0xF)  // Unused Flag
#define FLAG_TEMP_10     (TEMP_FLAGS_START + 0x10) // Unused Flag
#define FLAG_TEMP_11     (TEMP_FLAGS_START + 0x11)
#define FLAG_TEMP_12     (TEMP_FLAGS_START + 0x12)
#define FLAG_TEMP_13     (TEMP_FLAGS_START + 0x13)
#define FLAG_TEMP_14     (TEMP_FLAGS_START + 0x14)
#define FLAG_TEMP_15     (TEMP_FLAGS_START + 0x15)
#define FLAG_TEMP_16     (TEMP_FLAGS_START + 0x16)
#define FLAG_TEMP_17     (TEMP_FLAGS_START + 0x17)
#define FLAG_TEMP_18     (TEMP_FLAGS_START + 0x18)
#define FLAG_TEMP_19     (TEMP_FLAGS_START + 0x19)
#define FLAG_TEMP_1A     (TEMP_FLAGS_START + 0x1A)
#define FLAG_TEMP_1B     (TEMP_FLAGS_START + 0x1B)
#define FLAG_TEMP_1C     (TEMP_FLAGS_START + 0x1C)
#define FLAG_TEMP_1D     (TEMP_FLAGS_START + 0x1D)
#define FLAG_TEMP_1E     (TEMP_FLAGS_START + 0x1E)
#define FLAG_TEMP_1F     (TEMP_FLAGS_START + 0x1F)
#define TEMP_FLAGS_END   FLAG_TEMP_1F
#define NUM_TEMP_FLAGS   (TEMP_FLAGS_END - TEMP_FLAGS_START + 1)

#if IS_FRLG

#include "constants/flags_frlg.h"

#else

// Orchid: FREE FLAGS
// A flag marked "// FREE" is a vanilla flag that nothing in Orchid uses any more: no map, script, C file or dev script
// names it (checked 2026-12-18). To claim one, rename it to your new flag's name and DELETE the "// FREE" mark, so the
// number stays the same. dev_scripts/flag_slots/check_free.py lists any flag still marked FREE that something now uses.
// The FRLG header defines the vanilla names as 0 for FRLG builds; that doesn't count as a use.
// Flags read by counting on from a base (badges, temp flags, decorations, union room, Sevii boulders) are not marked.

#define FLAG_HIDE_TOSA_GATEWAY_RIVAL         0x20 // Hide Rival in Tosa Gateway.
#define FLAG_DYNAMAX_BATTLE   0x21 // B_FLAG_DYNAMAX_BATTLE: Dynamax is allowed in battle
#define FLAG_TERA_ORB_CHARGED 0x22 // B_FLAG_TERA_ORB_CHARGED: set when the party is healed, cleared on Terastallizing
#define FLAG_COLD_STORAGE_GATE_OPEN              0x23 // Cold Storage: security gate unlocked with the Storage Key
#define FLAG_COLD_STORAGE_THAWED                 0x24 // Cold Storage: coolant switched off (meltable ice is thawed)
#define FLAG_HIDE_COLD_STORAGE_VILLAINS          0x25 // Cold Storage: leader and admin gone after the multi battle
#define FLAG_ITEM_COLD_STORAGE_STORAGE_KEY       0x26 // Cold Storage item ball
#define FLAG_ITEM_COLD_STORAGE_NEVER_MELT_ICE    0x27 // Cold Storage item ball
#define FLAG_ITEM_COLD_STORAGE_SUPER_POTION      0x28 // Cold Storage item ball
#define FLAG_HIDE_COLD_STORAGE_GRUNTS            0x29 // Cold Storage: the four grunts leave with the leader and admin
#define FLAG_HIDE_COLD_STORAGE_HARU              0x2A // Cold Storage: Haru is gone once the player has left after the multi battle
#define FLAG_VOYAGE_EON      0x2B // Orchid voyages: passcode SOULDEW unlocked Eon Island
#define FLAG_VOYAGE_SEVII    0x2C // Orchid voyages: passcode SEAGALLOP unlocked the Sevii Islands
#define FLAG_VOYAGE_HOLON    0x2D // Orchid G14: Stern has shown the player his map of Holon, and sails there from Wavebreak
#define FLAG_VOYAGE_NEWMOON 0x2E // Orchid voyages: passcode NIGHTMARE unlocked Newmoon Island
#define FLAG_VOYAGE_FULLMOON 0x2F // Orchid voyages: passcode LUNARWING unlocked Fullmoon Island
#define FLAG_TRAIN_UNLOCK_JURAN_CITY         0x30
#define FLAG_TRAIN_CLOSED_JURAN_CITY         0x31
#define FLAG_TRAIN_UNLOCK_SENOKO_CITY        0x32
#define FLAG_TRAIN_CLOSED_SENOKO_CITY        0x33
#define FLAG_TRAIN_UNLOCK_POKEMON_LEAGUE     0x34
#define FLAG_TRAIN_CLOSED_POKEMON_LEAGUE     0x35
#define FLAG_TRAIN_UNLOCK_POKETOPIA_GATE     0x36
#define FLAG_TRAIN_CLOSED_POKETOPIA_GATE     0x37
#define FLAG_TRAIN_UNLOCK_CORRAL_CITY        0x38
#define FLAG_TRAIN_CLOSED_CORRAL_CITY        0x39
#define FLAG_CAUGHT_VOYAGE_LATIAS 0x3A // Orchid voyages: Eon Island Latias caught
#define FLAG_CAUGHT_VOYAGE_LATIOS 0x3B // Orchid voyages: Eon Island Latios caught
#define FLAG_CAUGHT_VOYAGE_DARKRAI 0x3C // Orchid voyages: Newmoon Island Darkrai caught
#define FLAG_CAUGHT_VOYAGE_CRESSELIA 0x3D // Orchid voyages: Fullmoon Island Cresselia caught
#define FLAG_HIDE_EON_LATIAS 0x3E // Orchid voyages: Latias gone until the next voyage (set on faint/flee/catch)
#define FLAG_HIDE_EON_LATIOS 0x3F // Orchid voyages: Latios gone until the next voyage
// Tosa Rail (src/train_travel.c). UNLOCK opens a station without visiting it; CLOSED greys it out
// even when visited. Pairs are written by dev_scripts/train_ui/tosa_stations.py (station order).
#define FLAG_TRAIN_UNLOCK_TOSA_PORT          0x40
#define FLAG_TRAIN_CLOSED_TOSA_PORT          0x41
#define FLAG_TRAIN_UNLOCK_MOONGROVE_CITY     0x42
#define FLAG_TRAIN_CLOSED_MOONGROVE_CITY     0x43
#define FLAG_TRAIN_UNLOCK_TIMAH_CITY         0x44
#define FLAG_TRAIN_CLOSED_TIMAH_CITY         0x45
#define FLAG_TRAIN_UNLOCK_FABER_TOWN         0x46
#define FLAG_TRAIN_CLOSED_FABER_TOWN         0x47
#define FLAG_TRAIN_UNLOCK_CHANGU_CITY        0x48
#define FLAG_TRAIN_CLOSED_CHANGU_CITY        0x49
#define FLAG_TRAIN_UNLOCK_CHANGU_AIRPORT     0x4A
#define FLAG_TRAIN_CLOSED_CHANGU_AIRPORT     0x4B
#define FLAG_TRAIN_UNLOCK_INKA_CITY          0x4C
#define FLAG_TRAIN_CLOSED_INKA_CITY          0x4D
#define FLAG_TRAIN_UNLOCK_BURA_CITY          0x4E
#define FLAG_TRAIN_CLOSED_BURA_CITY          0x4F

// Scripts
#define FLAG_HIDE_SKY_PILLAR_TOP_RAYQUAZA_STILL  0x50
#define FLAG_SET_WALL_CLOCK                      0x51
#define FLAG_RESCUED_BIRCH                       0x52
#define FLAG_LEGENDARIES_IN_SOOTOPOLIS           0x53

// Tosa Port
#define FLAG_CHEF_STALL_MET                  0x54  // Skips first time dialogue with chef stall.
#define FLAG_HIDE_PASS_AIDE                  0x55  // Toggles visibility of aide who gives you the Tosa Pass.
#define FLAG_HIDE_CONTEST_POKE_BALL          0x56  // Always set after new game, object it hides is added directly
#define FLAG_RECEIVED_TOSA_PASS              0x57 // Set after receiving Tosa Pass from Palm's aid in Tosa Gateway.
#define FLAG_CASSIA_TABLE_CLEARED            0x58 // Orchid: Cassia's table cleared once, her prize given (was FLAG_BIRCH_AIDE_MET)
#define FLAG_CAUGHT_MERAPURA                  0x59 // Orchid: Merapura caught at the top of the Tiksi Temple, so it never comes back (was FLAG_DECLINED_BIKE)
#define FLAG_RECEIVED_BIKE                   0x5A
#define FLAG_WATTSON_REMATCH_AVAILABLE       0x5B
#define FLAG_COLLECTED_ALL_SILVER_SYMBOLS    0x5C
#define FLAG_CITY_HALL_KEY_CARD              0x5D // Changu City Hall: the casino key card found after the dinner for the water fund (was FLAG_GOOD_LUCK_SAFARI_ZONE)
#define FLAG_MATT_SHIP_KEY_CARD              0x5E // Orchid W7: Matt's ship (was FLAG_RECEIVED_WAILMER_PAIL)
#define FLAG_RECEIVED_POKEBLOCK_CASE         0x5F
#define FLAG_RECEIVED_SECRET_POWER           0x60
#define FLAG_MET_TEAM_AQUA_HARBOR            0x61
#define FLAG_MATT_SHIP_DEFEATED              0x62 // Orchid W7: Matt's ship (was FLAG_TV_EXPLAINED)
#define FLAG_MARLIN_OFFICE_REACHED           0x63 // Orchid W7: the player has been up to Unit 1's office, so its crane stays clear of the stairs (was FLAG_MAUVILLE_GYM_BARRIERS_STATE)
#define FLAG_CAUGHT_REGIGIGAS                0x64 // Orchid: Regigigas caught in the Tiksi Temple hall, so it never comes back (was FLAG_MOSSDEEP_GYM_SWITCH_1)
#define FLAG_MARLIN_POWER_LIGHTS             0x65 // Orchid W7: Unit 3's panel: the lights take power (was FLAG_MOSSDEEP_GYM_SWITCH_2)
#define FLAG_MARLIN_POWER_LIFT               0x66 // Orchid W7: Unit 3's panel: the goods lift takes power (was FLAG_MOSSDEEP_GYM_SWITCH_3)
#define FLAG_MARLIN_POWER_SHUTTER            0x67 // Orchid W7: Unit 3's panel: the shutter to Unit 1 takes power (was FLAG_MOSSDEEP_GYM_SWITCH_4)

#define FLAG_HIDE_NEWMOON_DARKRAI 0x68 // Orchid voyages: Darkrai gone until the next voyage

#define FLAG_OCEANIC_MUSEUM_MET_REPORTER     0x69
#define FLAG_RECEIVED_HM_STRENGTH            0x6A
#define FLAG_LODGE_PRESIDENT_FREED           0x6B // G9: the real President freed at the Snowbound Lodge (was FLAG_RECEIVED_HM_ROCK_SMASH)
#define FLAG_WHITEOUT_TO_LAVARIDGE           0x6C // Set after defeating Flannery, so the player can't white out from poison before receiving Go Goggles
#define FLAG_CAUGHT_REGIROCK                 0x6D // Orchid: Regirock caught, so it never comes back; beaten or run from, it's back next visit (was FLAG_RECEIVED_HM_FLASH)
#define FLAG_CAUGHT_REGICE                   0x6E // Orchid: Regice caught, so it never comes back; beaten or run from, it's back next visit (was FLAG_RECEIVED_HM_FLY)
#define FLAG_GROUDON_AWAKENED_MAGMA_HIDEOUT  0x6F
#define FLAG_TEAM_AQUA_ESCAPED_IN_SUBMARINE  0x70
#define FLAG_CAUGHT_REGISTEEL                0x71 // Orchid: Registeel caught, so it never comes back; beaten or run from, it's back next visit (was FLAG_UNUSED_RS_LEGENDARY_BATTLE_DONE)
#define FLAG_SCOTT_CALL_BATTLE_FRONTIER      0x72 // Used in order to activate a phone call from Scott, inviting the player to the SS Tidal.
#define FLAG_BURA_LIBRARY_TRADE_DONE         0x73 // Orchid G4: the reader in the Bura library has traded her Natu (was FLAG_RECEIVED_METEORITE)
#define FLAG_ADVENTURE_STARTED               0x74 // RECEIVED Pokédex.
#define FLAG_DEFEATED_MAGMA_SPACE_CENTER     0x75 // Set when Team Magma is defeated at Mossdeep's Space Center.
#define FLAG_CAUGHT_REGIELEKI                0x76 // Orchid: Regieleki caught, so it never comes back; beaten or run from, it's back next visit (was FLAG_MET_HIDDEN_POWER_GIVER)

#define FLAG_CANCEL_BATTLE_ROOM_CHALLENGE    0x77

#define FLAG_LANDMARK_MIRAGE_TOWER           0x78
#define FLAG_CAUGHT_REGIDRAGO                0x79 // Orchid: Regidrago caught, so it never comes back; beaten or run from, it's back next visit (was FLAG_RECEIVED_TM_BRICK_BREAK)
#define FLAG_RECEIVED_HM_SURF                0x7A
#define FLAG_RECEIVED_HM_DIVE                0x7B
#define FLAG_HOLON_PILLARS_TUNED             0x7C // Orchid G15: Holon Lake's three pillars tuned: the sphere glows, the west dome opens (was FLAG_REGISTER_RIVAL_POKENAV)
#define FLAG_HOLON_CRYSTAL_LIT               0x7D // Orchid G15: the crystal cave's light reached the big crystal: the east dome opens (was FLAG_DEFEATED_RIVAL_ROUTE_104)
#define FLAG_DEFEATED_WALLY_VICTORY_ROAD     0x7E
#define FLAG_HOLON_HOLLOW_CABLE_FOUND        0x7F // Orchid G15: the cable at the top of the dragons' hollow seen (G16 picks it up) (was FLAG_MET_PRETTY_PETAL_SHOP_OWNER)
#define FLAG_ENABLE_ROXANNE_FIRST_CALL       0x80 // Set after defeating Brawly. This will activate a call with Roxanne in order to register her.
#define FLAG_KYOGRE_ESCAPED_SEAFLOOR_CAVERN  0x81
#define FLAG_HOLON_GOT_TRANSCEIVER           0x82 // Orchid G15: the Researcher by the west dome gave the Holon Transceiver (was FLAG_DEFEATED_RIVAL_ROUTE103)
#define FLAG_GALANGAL_BERRIES_PLANTED        0x83 // Galangal Forest: its three berry trees have had their first berries (was FLAG_RECEIVED_DOLL_LANETTE)
#define FLAG_FABER_RELAID_SEEN                                      0x84 // Orchid: a save made since Faber Town, Route 303 and Route 307 were laid again (was FLAG_RECEIVED_POTION_OLDALE)
#define FLAG_RECEIVED_HM_ROCK_SMASH          0x85 // Rock Smash: the Machop boy on Corral City's beach gave HM06 (was FLAG_RECEIVED_AMULET_COIN)
#define FLAG_PENDING_DAYCARE_EGG             0x86
#define FLAG_BATOK_RELAID_SEEN                                      0x87 // Orchid: a save made since the whole of Mt. Batok was laid again (was FLAG_THANKED_FOR_PLAYING_WITH_WALLY)
#define FLAG_ENABLE_FIRST_WALLY_POKENAV_CALL 0x88 // Set after defeating Wally outside Mauville Gym. Will activate a call later to register Wally.
#define FLAG_DAMP_PATH_AUNTIE_THANKS         0x89 // Orchid: Damp Path, the auntie's cakes (was FLAG_RECEIVED_HM_CUT)
#define FLAG_SCOTT_CALL_FORTREE_GYM          0x8A // Triggers call from Scott after defeating Winona
#define FLAG_DEFEATED_EVIL_TEAM_MT_CHIMNEY   0x8B
#define FLAG_MATT_SHIP_GEN_1                 0x8C // Orchid W7: the engine room: generator 1 is running (was FLAG_RECEIVED_6_SODA_POP)
#define FLAG_MATT_SHIP_GEN_2                 0x8D // Orchid W7: the engine room: generator 2 is running (was FLAG_DEFEATED_SEASHORE_HOUSE)
#define FLAG_MATT_SHIP_GEN_3                 0x8E // Orchid W7: the engine room: generator 3 is running (was FLAG_DEVON_GOODS_STOLEN)
#define FLAG_MATT_SHIP_POWER_SHUTTER         0x8F // Orchid W7: the switchboard: the stairs' shutter up from the engine room takes power (was FLAG_RECOVERED_DEVON_GOODS)
#define FLAG_MATT_SHIP_POWER_DOOR            0x90 // Orchid W7: the switchboard: the tower's door on deck takes power (was FLAG_RETURNED_DEVON_GOODS)
#define FLAG_CAUGHT_LUGIA                    0x91
#define FLAG_CAUGHT_HO_OH                    0x92
#define FLAG_MATT_SHIP_SHORTCUT              0x93 // Orchid W7: the hold's stairs have been climbed: the hatch on the aft deck opens from both sides (was FLAG_MR_BRINEY_SAILING_INTRO)
#define FLAG_CAUGHT_GROTTO_EEVEE             0x94 // Orchid: the Tosa Reserve grotto's Pokemon (was FLAG_DOCK_REJECTED_DEVON_GOODS)
#define FLAG_DELIVERED_DEVON_GOODS           0x95
#define FLAG_CAUGHT_GROTTO_RIOLU             0x96 // Orchid: the Tosa Reserve grotto's Pokemon (was FLAG_RECEIVED_CONTEST_PASS)
#define FLAG_RECEIVED_CASTFORM               0x97
#define FLAG_CAUGHT_GROTTO_ABSOL             0x98 // Orchid: the Tosa Reserve grotto's Pokemon (was FLAG_RECEIVED_SUPER_ROD)
#define FLAG_ITEM_HOLLOW_GROVE_SWAMPERTITE           0x99 // Orchid: Moongrove Marsh
#define FLAG_NIGHT_SAFARI_TRADE_DONE         0x9A
#define FLAG_NIGHT_SAFARI_BERRIES_PLANTED    0x9B
#define FLAG_BATTLE_FRONTIER_TRADE_DONE      0x9C
#define FLAG_FORCE_MIRAGE_TOWER_VISIBLE      0x9D
#define FLAG_ITEM_SPRING_GROVE_LEFTOVERS             0x9E // Orchid: Moongrove Marsh
#define FLAG_ITEM_WRECK_GROVE_REAPER_CLOTH           0x9F // Orchid: Moongrove Marsh
#define FLAG_COOL_PAINTING_MADE              0xA0
#define FLAG_BEAUTY_PAINTING_MADE            0xA1
#define FLAG_CUTE_PAINTING_MADE              0xA2
#define FLAG_SMART_PAINTING_MADE             0xA3
#define FLAG_TOUGH_PAINTING_MADE             0xA4

// Gym TMs
#define FLAG_MATT_SHIP_VALVE_0               0xA5 // Orchid W7: the pump room: valve 1 turned from where the player found it (was FLAG_RECEIVED_TM_ROCK_TOMB)
#define FLAG_MATT_SHIP_VALVE_1               0xA6 // Orchid W7: the pump room: valve 2 turned (was FLAG_RECEIVED_TM_BULK_UP)
#define FLAG_MATT_SHIP_VALVE_2               0xA7 // Orchid W7: the pump room: valve 3 turned (was FLAG_RECEIVED_TM_SHOCK_WAVE)
#define FLAG_MATT_SHIP_VALVE_3               0xA8 // Orchid W7: the pump room: valve 4 turned (was FLAG_RECEIVED_TM_OVERHEAT)
#define FLAG_MATT_SHIP_VALVE_4               0xA9 // Orchid W7: the pump room: valve 5 turned (was FLAG_RECEIVED_TM_FACADE)
#define FLAG_MATT_SHIP_VALVE_5               0xAA // Orchid W7: the pump room: valve 6 turned (was FLAG_RECEIVED_TM_AERIAL_ACE)
#define FLAG_MATT_SHIP_POWER_GATE            0xAB // Orchid W7: the switchboard: the gate on deck takes power (was FLAG_RECEIVED_TM_CALM_MIND)
#define FLAG_MATT_SHIP_POWER_LIGHTS          0xAC // Orchid W7: the switchboard: the canteen's lights take power (was FLAG_RECEIVED_TM_WATER_PULSE)

#define FLAG_HIDE_SECRET_BASE_TRAINER        0xAD
#define FLAG_DECORATION_1                    0xAE
#define FLAG_DECORATION_2                    0xAF
#define FLAG_DECORATION_3                    0xB0
#define FLAG_DECORATION_4                    0xB1
#define FLAG_DECORATION_5                    0xB2
#define FLAG_DECORATION_6                    0xB3
#define FLAG_DECORATION_7                    0xB4
#define FLAG_DECORATION_8                    0xB5
#define FLAG_DECORATION_9                    0xB6
#define FLAG_DECORATION_10                   0xB7
#define FLAG_DECORATION_11                   0xB8
#define FLAG_DECORATION_12                   0xB9
#define FLAG_DECORATION_13                   0xBA
#define FLAG_DECORATION_14                   0xBB
#define FLAG_RECEIVED_POKENAV                0xBC
#define FLAG_DELIVERED_STEVEN_LETTER         0xBD
#define FLAG_CAUGHT_MARSH_SLIGGOO                    0xBE // Orchid: Moongrove Marsh
#define FLAG_CAUGHT_MARSH_DHELMISE                   0xBF // Orchid: Moongrove Marsh
#define FLAG_CAUGHT_MARSH_TREVENANT                  0xC0 // Orchid: Moongrove Marsh
#define FLAG_ITEM_MOONGROVE_MARSH_DAMP_ROCK          0xC1 // Orchid: Moongrove Marsh
#define FLAG_ITEM_MOONGROVE_MARSH_DUSK_STONE         0xC2 // Orchid: Moongrove Marsh
#define FLAG_ITEM_MOONGROVE_MARSH_BLACK_SLUDGE       0xC3 // Orchid: Moongrove Marsh
#define FLAG_ITEM_MOONGROVE_MARSH_PRISM_SCALE        0xC4 // Orchid: Moongrove Marsh
#define FLAG_ITEM_MOONGROVE_MARSH_TOXIC_ORB          0xC5 // Orchid: Moongrove Marsh
#define FLAG_ITEM_MOONGROVE_MARSH_ABILITY_CAPSULE    0xC6 // Orchid: Moongrove Marsh
#define FLAG_RUSTURF_TUNNEL_OPENED           0xC7
#define FLAG_CAUGHT_ROTOM                    0xC8 // Abandoned House: the Rotom in the study's television (was FLAG_RECEIVED_RED_SCARF)
#define FLAG_MANOR_ANSWERED_PHONE            0xC9 // Abandoned House: the telephone in the hall has rung (was FLAG_RECEIVED_BLUE_SCARF)
#define FLAG_MANOR_READ_DIARY                0xCA // Abandoned House: the library's diary has been read (was FLAG_RECEIVED_PINK_SCARF)
#define FLAG_ITEM_MOONGROVE_MARSH_SHINY_STONE        0xCB // Orchid: Moongrove Marsh
#define FLAG_ITEM_MOONGROVE_MARSH_PP_MAX             0xCC // Orchid: Moongrove Marsh
#define FLAG_CAUGHT_GROTTO_LARVITAR          0xCD // Orchid: the Tosa Reserve grotto's Pokemon (was FLAG_INTERACTED_WITH_STEVEN_SPACE_CENTER)
#define FLAG_ENCOUNTERED_LATIAS_OR_LATIOS    0xCE
#define FLAG_MET_ARCHIE_METEOR_FALLS         0xCF
#define FLAG_CAUGHT_GROTTO_HAWLUCHA          0xD0 // Orchid: the Tosa Reserve grotto's Pokemon (was FLAG_GOT_BASEMENT_KEY_FROM_WATTSON)
#define FLAG_CAUGHT_GROTTO_SLIGGOO           0xD1 // Orchid: the Tosa Reserve grotto's Pokemon (was FLAG_GOT_TM_THUNDERBOLT_FROM_WATTSON)
#define FLAG_ITEM_ROUTE311_WEST_GREAT_BALL                          0xD2 // Orchid: item ball (was FLAG_FAN_CLUB_STRENGTH_SHARED)
#define FLAG_ITEM_ROUTE311_WEST_SUPER_POTION                        0xD3 // Orchid: item ball (was FLAG_DEFEATED_RIVAL_RUSTBORO)
#define FLAG_RECEIVED_RED_OR_BLUE_ORB        0xD4
#define FLAG_ITEM_ROUTE311_WEST_REPEL                               0xD5 // Orchid: item ball (was FLAG_RECEIVED_PREMIER_BALL_RUSTBORO)
#define FLAG_ENABLE_WALLY_MATCH_CALL         0xD6
#define FLAG_ENABLE_SCOTT_MATCH_CALL         0xD7
#define FLAG_ENABLE_MOM_MATCH_CALL           0xD8
#define FLAG_ITEM_ROUTE311_EAST_QUICK_CLAW                          0xD9 // Orchid: item ball (was FLAG_MET_DIVING_TREASURE_HUNTER)
#define FLAG_ITEM_ROUTE311_EAST_GREAT_BALL                          0xDA // Orchid: item ball (was FLAG_MET_WAILMER_TRAINER)
#define FLAG_ITEM_ROUTE311_EAST_POTION                              0xDB // Orchid: item ball (was FLAG_EVIL_LEADER_PLEASE_STOP)

#define FLAG_NEVER_SET_0x0DC                 0xDC // This flag is read, but never written to

#define FLAG_RECEIVED_MYSTIC_WATER_ROUTE_312                        0xDD // Orchid: the quiet swimmer's gift, Route 312 (was FLAG_RECEIVED_GO_GOGGLES)
#define FLAG_ITEM_ROUTE312_WATER_STONE                              0xDE // Orchid: item ball (was FLAG_WINGULL_SENT_ON_ERRAND)
#define FLAG_ITEM_ROUTE312_BIG_PEARL                                0xDF // Orchid: item ball (was FLAG_RECEIVED_MENTAL_HERB)
#define FLAG_ITEM_ROUTE312_SHELL_BELL                               0xE0 // Orchid: item ball (was FLAG_WINGULL_DELIVERED_MAIL)
#define FLAG_RECEIVED_20_COINS               0xE1
#define FLAG_RECEIVED_STARTER_DOLL           0xE2
#define FLAG_ITEM_ROUTE313_FIRE_STONE                               0xE3 // Orchid: item ball (was FLAG_RECEIVED_GOOD_ROD)
#define FLAG_PALM_SIGNED                     0xE4 // Orchid G7: Professor Palm has signed for the League (four of his six quests, the evening in the lab)
#define FLAG_PALM_MET_OFF_BOAT               0xE5 // Orchid G7: Palm has met the player at Wavebreak dock, back from Tiksi
#define FLAG_EIGHT_BILLY_PALMS                0xE6 // Eight Island: Billy has told you about his palms (was FLAG_RECEIVED_TM_SLUDGE_BOMB)
#define FLAG_VISITED_EIGHT_ISLAND             0xE7 // Eight Island: been to the island: flying there (was FLAG_RECEIVED_TM_ROAR)
#define FLAG_EIGHT_HARBOR_WELCOME             0xE8 // Eight Island: the sailor's line on landing (was FLAG_RECEIVED_TM_GIGA_DRAIN)

#define FLAG_HIDE_FULLMOON_CRESSELIA 0xE9 // Orchid voyages: Cresselia gone until the next voyage

#define FLAG_RECEIVED_TM_REST                0xEA // Used in Changu Airport.
#define FLAG_ITEM_ROUTE313_HEAT_ROCK                                0xEB // Orchid: item ball (was FLAG_RECEIVED_TM_ATTRACT)
#define FLAG_ITEM_ROUTE313_NET_BALL                                 0xEC // Orchid: item ball (was FLAG_RECEIVED_GLASS_ORNAMENT)
#define FLAG_RECEIVED_SILVER_SHIELD          0xED
#define FLAG_RECEIVED_GOLD_SHIELD            0xEE
#define FLAG_ITEM_ROUTE313_STAR_PIECE                               0xEF // Orchid: item ball (was FLAG_USED_STORAGE_KEY)
#define FLAG_ITEM_ROUTE313_HYPER_POTION                             0xF0 // Orchid: item ball (was FLAG_USED_ROOM_1_KEY)
#define FLAG_ITEM_ROUTE314_SPLASH_PLATE                             0xF1 // Orchid: item ball (was FLAG_USED_ROOM_2_KEY)
#define FLAG_ITEM_ROUTE314_MAX_REVIVE                               0xF2 // Orchid: item ball (was FLAG_USED_ROOM_4_KEY)
#define FLAG_RECEIVED_BLACK_BELT_BATOK       0xF3 // Mt. Batok: Meru gave the Black Belt at the summit (was FLAG_USED_ROOM_6_KEY)
#define FLAG_STERN_INVITED                   0xF4 // Orchid G14: after Matt, Stern has taken the player home to Corral City (was FLAG_MET_PROF_COZMO)
#define FLAG_ITEM_ROUTE314_DIVE_BALL                                0xF5 // Orchid: item ball (was FLAG_RECEIVED_WAILMER_DOLL)
#define FLAG_ITEM_ROUTE314_PEARL                                    0xF6 // Orchid: item ball (was FLAG_RECEIVED_CHESTO_BERRY_ROUTE_104)
#define FLAG_DEFEATED_SS_TIDAL_TRAINERS      0xF7 // FREE
#define FLAG_RECEIVED_SPELON_BERRY           0xF8 // FREE
#define FLAG_RECEIVED_PAMTRE_BERRY           0xF9 // FREE
#define FLAG_SEVII_EIGHT_FERRY                0xFA // Eight Island: the old sailor's said that he goes there (was FLAG_RECEIVED_WATMEL_BERRY)
#define FLAG_EIGHT_BILLY_MET                  0xFB // Eight Island: Billy has met the player (was FLAG_RECEIVED_DURIN_BERRY)
#define FLAG_EIGHT_BILLY_SET                  0xFC // Eight Island: Billy has had a whole set: three Gold Bottle Caps given, his cases full (was FLAG_RECEIVED_BELUE_BERRY)
#define FLAG_ENABLE_RIVAL_MATCH_CALL         0xFD
#define FLAG_RUINS_LAMP_RUBBLE                0xFE // Eight Island: the Rubble Hall lamp (was FLAG_RECEIVED_CHARCOAL)
#define FLAG_LATIOS_OR_LATIAS_ROAMING        0xFF
#define FLAG_RUINS_LAMP_STILL                 0x100 // Eight Island: the Still Room lamp (was FLAG_RECEIVED_REPEAT_BALL)
#define FLAG_RUINS_LAMP_DARK                  0x101 // Eight Island: the Dark Gallery lamp (was FLAG_RECEIVED_OLD_ROD)
#define FLAG_RECEIVED_COIN_CASE              0x102
#define FLAG_RUINS_GUARDIANS                  0x103 // Eight Island: the Guardians' Hall door (was FLAG_RETURNED_RED_OR_BLUE_ORB)
#define FLAG_RUINS_ECHO                       0x104 // Eight Island: through the Echo Halls (was FLAG_RECEIVED_TM_SNATCH)
#define FLAG_RUINS_OLDEST_DOOR                0x105 // Eight Island: the Oldest Door open (was FLAG_RECEIVED_TM_DIG)
#define FLAG_RUINS_ALTAR                      0x106 // Eight Island: the Pearl given: the treasury is open (was FLAG_RECEIVED_TM_BULLET_SEED)
#define FLAG_ENTERED_ELITE_FOUR              0x107
#define FLAG_RUINS_OUT_OF_AIR_ONCE            0x108 // Eight Island: run out of air once: Billy's line on the beach (was FLAG_RECEIVED_TM_HIDDEN_POWER)
#define FLAG_RUINS_ENTERED                    0x109 // Eight Island: been down to the ruins: the aide's second line (was FLAG_RECEIVED_TM_TORMENT)
#define FLAG_EIGHT_RESTORER_MET               0x10A // Eight Island: the restorer's first words (was FLAG_RECEIVED_LAVARIDGE_EGG)
#define FLAG_EIGHT_LAB_GIFT                   0x10B // Eight Island: the Director's Fossilized Bird (was FLAG_RECEIVED_REVIVED_FOSSIL_MON)
#define FLAG_SECRET_BASE_REGISTRY_ENABLED    0x10C
#define FLAG_RECEIVED_TM_THIEF               0x10D // FREE
#define FLAG_CONTEST_SKETCH_CREATED          0x10E  // Set but never read
#define FLAG_EVIL_TEAM_ESCAPED_STERN_SPOKE   0x10F // FREE
#define FLAG_RECEIVED_EXP_SHARE              0x110
#define FLAG_POKERUS_EXPLAINED               0x111
#define FLAG_RECEIVED_RUNNING_SHOES          0x112
#define FLAG_MARLIN_CODE_1           0x113 // Orchid W7: Unit 2's clipboard has been read: code 1, for the door to Unit 4 (was FLAG_RECEIVED_QUICK_CLAW)
#define FLAG_MARLIN_UNIT4_DOOR       0x114 // Orchid W7: code 1 keyed in: Unit 2's door to Unit 4 is open (was FLAG_RECEIVED_KINGS_ROCK)
#define FLAG_MARLIN_CODE_2           0x115 // Orchid W7: the crate in Unit 4 has been read: code 2, for the door to Unit 3 (was FLAG_RECEIVED_MACHO_BRACE)
#define FLAG_MARLIN_UNIT3_DOOR       0x116 // Orchid W7: code 2 keyed in: Unit 4's door to Unit 3 is open (was FLAG_RECEIVED_SOOTHE_BELL)
#define FLAG_MARLIN_CODE_3           0x117 // Orchid W7: Unit 3's whiteboard has been read: code 3, for the fire door to Unit 1 (was FLAG_RECEIVED_WHITE_HERB)
#define FLAG_RECEIVED_CHEF_OLD_GATEAU        0x118 // Orchid: Tosa Port chef's free Old Gateau (A Taste of Home); was FLAG_RECEIVED_SOFT_SAND
#define FLAG_ENABLE_PROF_BIRCH_MATCH_CALL    0x119
#define FLAG_ENABLE_PROF_PALM_MATCH_CALL     FLAG_ENABLE_PROF_BIRCH_MATCH_CALL // Orchid: Birch's phone contact is Prof. Palm
#define FLAG_MARLIN_UNIT1_DOOR       0x11A // Orchid W7: code 3 keyed in: Unit 3's fire door to Unit 1 is open (was FLAG_RECEIVED_CLEANSE_TAG)
#define FLAG_MARLIN_SHIP_PAPERS      0x11B // Orchid W7: the foreman in Unit 1's office is beaten and the ship's papers are found (was FLAG_RECEIVED_FOCUS_BAND)
#define FLAG_MARLIN_FRONT_OPEN       0x11C // Orchid W7: Unit 1's front shutter has been raised from inside, onto the Industrial Park (was FLAG_DECLINED_WALLY_BATTLE_MAUVILLE)
#define FLAG_CAUGHT_DEOXYS                   0x11D // Orchid G17: Normal Form caught. Until then it comes back to the crater (was FLAG_RECEIVED_DEVON_SCOPE)
#define FLAG_DEOXYS_BEAT_SPEED               0x11E // Orchid G17: Speed Form beaten: Normal Form next, which can be caught (was FLAG_DECLINED_RIVAL_BATTLE_LILYCOVE)
#define FLAG_MET_DEVON_EMPLOYEE              0x11F // FREE
#define FLAG_MET_RIVAL_RUSTBORO              0x120 // FREE
#define FLAG_RECEIVED_SILK_SCARF             0x121 // FREE
#define FLAG_NOT_READY_FOR_BATTLE_ROUTE_120  0x122 // FREE
#define FLAG_RECEIVED_SS_TICKET              0x123
#define FLAG_MET_RIVAL_LILYCOVE              0x124 // FREE
#define FLAG_MET_RIVAL_IN_HOUSE_AFTER_LILYCOVE 0x125 // FREE
#define FLAG_EXCHANGED_SCANNER               0x126 // FREE
#define FLAG_KECLEON_FLED_FORTREE            0x127 // FREE
#define FLAG_PETALBURG_MART_EXPANDED_ITEMS   0x128
#define FLAG_RECEIVED_MIRACLE_SEED           0x129 // FREE
#define FLAG_RECEIVED_BELDUM                 0x12A
#define FLAG_RECEIVED_FANCLUB_TM_THIS_WEEK   0x12B // FREE
#define FLAG_MET_FANCLUB_YOUNGER_BROTHER     0x12C // FREE
#define FLAG_RIVAL_LEFT_FOR_ROUTE103         0x12D // FREE
#define FLAG_OMIT_DIVE_FROM_STEVEN_LETTER    0x12E // FREE
#define FLAG_HAS_MATCH_CALL                  0x12F
#define FLAG_ADDED_MATCH_CALL_TO_POKENAV     0x130
#define FLAG_REGISTERED_STEVEN_POKENAV       0x131
#define FLAG_ENABLE_NORMAN_MATCH_CALL        0x132
#define FLAG_UNOWN_VIAPOIS_AWAKE             0x133 // Orchid G13: Viapois Chamber has woken (Z and !) (was FLAG_STEVEN_GUIDES_TO_CAVE_OF_ORIGIN)
#define FLAG_RECEIVED_ALPH_KEY               0x134 // Orchid G13: the ring of Unown in the Heart left the Alph Key (was FLAG_MET_ARCHIE_SOOTOPOLIS)
#define FLAG_TANOBY_DELTA_UNSEALED           0x135 // Orchid G13: the Alph Key has sunk the five slabs at Tanoby Delta (was FLAG_MET_MAXIE_SOOTOPOLIS)
#define FLAG_DEOXYS_BEAT_DEFENSE 0x136 // Orchid G17: Defense Form beaten: Speed next (was FLAG_MET_SCOTT_RUSTBORO)
#define FLAG_DEOXYS_BEAT_ATTACK 0x137 // Orchid G17: Deoxys's Attack Form beaten in the crater: it comes back as Defense (was FLAG_WALLACE_GOES_TO_SKY_PILLAR)
#define FLAG_RECEIVED_HM_WATERFALL           0x138
#define FLAG_METEORITE_FELL 0x139 // Orchid G17: the meteorite has come down off Ruin Valley (after the Sevii arc): opens the crater (was FLAG_BEAT_MAGMA_GRUNT_JAGGED_PASS)
#define FLAG_RECEIVED_AURORA_TICKET          0x13A
#define FLAG_RECEIVED_MYSTIC_TICKET          0x13B
#define FLAG_RECEIVED_OLD_SEA_MAP            0x13C
#define FLAG_WONDER_CARD_UNUSED_1            0x13D // These Wonder Card flags are referenced but never set
#define FLAG_WONDER_CARD_UNUSED_2            0x13E
#define FLAG_WONDER_CARD_UNUSED_3            0x13F
#define FLAG_WONDER_CARD_UNUSED_4            0x140
#define FLAG_WONDER_CARD_UNUSED_5            0x141
#define FLAG_WONDER_CARD_UNUSED_6            0x142
#define FLAG_WONDER_CARD_UNUSED_7            0x143
#define FLAG_WONDER_CARD_UNUSED_8            0x144
#define FLAG_WONDER_CARD_UNUSED_9            0x145
#define FLAG_WONDER_CARD_UNUSED_10           0x146
#define FLAG_WONDER_CARD_UNUSED_11           0x147
#define FLAG_WONDER_CARD_UNUSED_12           0x148
#define FLAG_WONDER_CARD_UNUSED_13           0x149
#define FLAG_WONDER_CARD_UNUSED_14           0x14A
#define FLAG_WONDER_CARD_UNUSED_15           0x14B
#define FLAG_WONDER_CARD_UNUSED_16           0x14C
#define FLAG_WONDER_CARD_UNUSED_17           0x14D
#define NUM_WONDER_CARD_FLAGS                (1 + FLAG_WONDER_CARD_UNUSED_17 - FLAG_RECEIVED_AURORA_TICKET)

#define FLAG_MIRAGE_TOWER_VISIBLE            0x14E
#define FLAG_RECEIVED_WISH_TAG 0x14F // Orchid G17: the old woman on the Boardwalk has given the Wish Tag (was FLAG_CHOSE_ROOT_FOSSIL)
#define FLAG_CAUGHT_JIRACHI 0x150 // Orchid G17: caught at the White Rock. Until then it comes back whenever the Tag is shown (was FLAG_CHOSE_CLAW_FOSSIL)
#define FLAG_WILD_NO_CATCHING 0x151 // Orchid G17: WE_FLAG_NO_CATCHING: Poke Balls refused, for Deoxys's first three Forms. Cleared after a whiteout too (was FLAG_RECEIVED_POWDER_JAR)

#define FLAG_CHOSEN_MULTI_BATTLE_NPC_PARTNER 0x152

#define FLAG_MET_BATTLE_FRONTIER_BREEDER     0x153
#define FLAG_MET_BATTLE_FRONTIER_MANIAC      0x154
#define FLAG_ENTERED_CONTEST                 0x155
#define FLAG_BATOK_G19_SEEN                  0x156 // not free: old saves have it set (it was FLAG_BATOK_RELAID_SEEN until 28 December 2026)
#define FLAG_MET_BATTLE_FRONTIER_GAMBLER     0x157
#define FLAG_ENABLE_MR_STONE_POKENAV         0x158
#define FLAG_NURSE_MENTIONS_GOLD_CARD        0x159
#define FLAG_MET_FRONTIER_BEAUTY_MOVE_TUTOR  0x15A
#define FLAG_MET_FRONTIER_SWIMMER_MOVE_TUTOR 0x15B

// Flags for whether a rematchable trainer has been registered in the player's Match Call.
// Most are used implicitly by adding their REMATCH_* id to TRAINER_REGISTERED_FLAGS_START.
// Some Match Call entries (like those for gym leaders, Wally, and all non-trainer NPCs like Prof. Birch)
// have their own separate flag that needs to be set to be enabled; see src/pokenav_match_call_data.c
#define TRAINER_REGISTERED_FLAGS_START       0x15C
#define FLAG_REGISTERED_ROSE                 (TRAINER_REGISTERED_FLAGS_START + REMATCH_ROSE)
#define FLAG_REGISTERED_ANDRES               (TRAINER_REGISTERED_FLAGS_START + REMATCH_ANDRES)
#define FLAG_REGISTERED_DUSTY                (TRAINER_REGISTERED_FLAGS_START + REMATCH_DUSTY)
#define FLAG_REGISTERED_LOLA                 (TRAINER_REGISTERED_FLAGS_START + REMATCH_LOLA)
#define FLAG_REGISTERED_RICKY                (TRAINER_REGISTERED_FLAGS_START + REMATCH_RICKY)
#define FLAG_REGISTERED_LILA_AND_ROY         (TRAINER_REGISTERED_FLAGS_START + REMATCH_LILA_AND_ROY)
#define FLAG_REGISTERED_CRISTIN              (TRAINER_REGISTERED_FLAGS_START + REMATCH_CRISTIN)
#define FLAG_REGISTERED_BROOKE               (TRAINER_REGISTERED_FLAGS_START + REMATCH_BROOKE)
#define FLAG_REGISTERED_WILTON               (TRAINER_REGISTERED_FLAGS_START + REMATCH_WILTON)
#define FLAG_REGISTERED_VALERIE              (TRAINER_REGISTERED_FLAGS_START + REMATCH_VALERIE)
#define FLAG_REGISTERED_CINDY                (TRAINER_REGISTERED_FLAGS_START + REMATCH_CINDY)
#define FLAG_REGISTERED_THALIA               (TRAINER_REGISTERED_FLAGS_START + REMATCH_THALIA)
#define FLAG_REGISTERED_JESSICA              (TRAINER_REGISTERED_FLAGS_START + REMATCH_JESSICA)
#define FLAG_REGISTERED_WINSTON              (TRAINER_REGISTERED_FLAGS_START + REMATCH_WINSTON)
#define FLAG_REGISTERED_STEVE                (TRAINER_REGISTERED_FLAGS_START + REMATCH_STEVE)
#define FLAG_REGISTERED_TONY                 (TRAINER_REGISTERED_FLAGS_START + REMATCH_TONY)
#define FLAG_REGISTERED_NOB                  (TRAINER_REGISTERED_FLAGS_START + REMATCH_NOB)
#define FLAG_REGISTERED_KOJI                 (TRAINER_REGISTERED_FLAGS_START + REMATCH_KOJI)
#define FLAG_REGISTERED_FERNANDO             (TRAINER_REGISTERED_FLAGS_START + REMATCH_FERNANDO)
#define FLAG_REGISTERED_DALTON               (TRAINER_REGISTERED_FLAGS_START + REMATCH_DALTON)
#define FLAG_REGISTERED_BERNIE               (TRAINER_REGISTERED_FLAGS_START + REMATCH_BERNIE)
#define FLAG_REGISTERED_ETHAN                (TRAINER_REGISTERED_FLAGS_START + REMATCH_ETHAN)
#define FLAG_REGISTERED_JOHN_AND_JAY         (TRAINER_REGISTERED_FLAGS_START + REMATCH_JOHN_AND_JAY)
#define FLAG_REGISTERED_JEFFREY              (TRAINER_REGISTERED_FLAGS_START + REMATCH_JEFFREY)
#define FLAG_REGISTERED_CAMERON              (TRAINER_REGISTERED_FLAGS_START + REMATCH_CAMERON)
#define FLAG_REGISTERED_JACKI                (TRAINER_REGISTERED_FLAGS_START + REMATCH_JACKI)
#define FLAG_REGISTERED_WALTER               (TRAINER_REGISTERED_FLAGS_START + REMATCH_WALTER)
#define FLAG_REGISTERED_KAREN                (TRAINER_REGISTERED_FLAGS_START + REMATCH_KAREN)
#define FLAG_REGISTERED_JERRY                (TRAINER_REGISTERED_FLAGS_START + REMATCH_JERRY)
#define FLAG_REGISTERED_ANNA_AND_MEG         (TRAINER_REGISTERED_FLAGS_START + REMATCH_ANNA_AND_MEG)
#define FLAG_REGISTERED_ISABEL               (TRAINER_REGISTERED_FLAGS_START + REMATCH_ISABEL)
#define FLAG_REGISTERED_MIGUEL               (TRAINER_REGISTERED_FLAGS_START + REMATCH_MIGUEL)
#define FLAG_REGISTERED_TIMOTHY              (TRAINER_REGISTERED_FLAGS_START + REMATCH_TIMOTHY)
#define FLAG_REGISTERED_SHELBY               (TRAINER_REGISTERED_FLAGS_START + REMATCH_SHELBY)
#define FLAG_REGISTERED_CALVIN               (TRAINER_REGISTERED_FLAGS_START + REMATCH_CALVIN)
#define FLAG_REGISTERED_ELLIOT               (TRAINER_REGISTERED_FLAGS_START + REMATCH_ELLIOT)
#define FLAG_REGISTERED_ISAIAH               (TRAINER_REGISTERED_FLAGS_START + REMATCH_ISAIAH)
#define FLAG_REGISTERED_MARIA                (TRAINER_REGISTERED_FLAGS_START + REMATCH_MARIA)
#define FLAG_REGISTERED_ABIGAIL              (TRAINER_REGISTERED_FLAGS_START + REMATCH_ABIGAIL)
#define FLAG_REGISTERED_DYLAN                (TRAINER_REGISTERED_FLAGS_START + REMATCH_DYLAN)
#define FLAG_REGISTERED_KATELYN              (TRAINER_REGISTERED_FLAGS_START + REMATCH_KATELYN)
#define FLAG_REGISTERED_BENJAMIN             (TRAINER_REGISTERED_FLAGS_START + REMATCH_BENJAMIN)
#define FLAG_REGISTERED_PABLO                (TRAINER_REGISTERED_FLAGS_START + REMATCH_PABLO)
#define FLAG_REGISTERED_NICOLAS              (TRAINER_REGISTERED_FLAGS_START + REMATCH_NICOLAS)
#define FLAG_REGISTERED_ROBERT               (TRAINER_REGISTERED_FLAGS_START + REMATCH_ROBERT)
#define FLAG_REGISTERED_LAO                  (TRAINER_REGISTERED_FLAGS_START + REMATCH_LAO)
#define FLAG_REGISTERED_CYNDY                (TRAINER_REGISTERED_FLAGS_START + REMATCH_CYNDY)
#define FLAG_REGISTERED_MADELINE             (TRAINER_REGISTERED_FLAGS_START + REMATCH_MADELINE)
#define FLAG_REGISTERED_JENNY                (TRAINER_REGISTERED_FLAGS_START + REMATCH_JENNY)
#define FLAG_REGISTERED_DIANA                (TRAINER_REGISTERED_FLAGS_START + REMATCH_DIANA)
#define FLAG_REGISTERED_AMY_AND_LIV          (TRAINER_REGISTERED_FLAGS_START + REMATCH_AMY_AND_LIV)
#define FLAG_REGISTERED_ERNEST               (TRAINER_REGISTERED_FLAGS_START + REMATCH_ERNEST)
#define FLAG_REGISTERED_CORY                 (TRAINER_REGISTERED_FLAGS_START + REMATCH_CORY)
#define FLAG_REGISTERED_EDWIN                (TRAINER_REGISTERED_FLAGS_START + REMATCH_EDWIN)
#define FLAG_REGISTERED_LYDIA                (TRAINER_REGISTERED_FLAGS_START + REMATCH_LYDIA)
#define FLAG_REGISTERED_ISAAC                (TRAINER_REGISTERED_FLAGS_START + REMATCH_ISAAC)
#define FLAG_REGISTERED_GABRIELLE            (TRAINER_REGISTERED_FLAGS_START + REMATCH_GABRIELLE)
#define FLAG_REGISTERED_CATHERINE            (TRAINER_REGISTERED_FLAGS_START + REMATCH_CATHERINE)
#define FLAG_REGISTERED_JACKSON              (TRAINER_REGISTERED_FLAGS_START + REMATCH_JACKSON)
#define FLAG_REGISTERED_HALEY                (TRAINER_REGISTERED_FLAGS_START + REMATCH_HALEY)
#define FLAG_REGISTERED_JAMES                (TRAINER_REGISTERED_FLAGS_START + REMATCH_JAMES)
#define FLAG_REGISTERED_TRENT                (TRAINER_REGISTERED_FLAGS_START + REMATCH_TRENT)
#define FLAG_REGISTERED_SAWYER               (TRAINER_REGISTERED_FLAGS_START + REMATCH_SAWYER)
#define FLAG_REGISTERED_KIRA_AND_DAN         (TRAINER_REGISTERED_FLAGS_START + REMATCH_KIRA_AND_DAN)
#define FLAG_REGISTERED_WALLY                (TRAINER_REGISTERED_FLAGS_START + REMATCH_WALLY_VR)
#define FLAG_REGISTERED_ROXANNE              (TRAINER_REGISTERED_FLAGS_START + REMATCH_ROXANNE)
#define FLAG_REGISTERED_BRAWLY               (TRAINER_REGISTERED_FLAGS_START + REMATCH_BRAWLY)
#define FLAG_REGISTERED_WATTSON              (TRAINER_REGISTERED_FLAGS_START + REMATCH_WATTSON)
#define FLAG_REGISTERED_FLANNERY             (TRAINER_REGISTERED_FLAGS_START + REMATCH_FLANNERY)
#define FLAG_REGISTERED_NORMAN               (TRAINER_REGISTERED_FLAGS_START + REMATCH_NORMAN)
#define FLAG_REGISTERED_WINONA               (TRAINER_REGISTERED_FLAGS_START + REMATCH_WINONA)
#define FLAG_REGISTERED_TATE_AND_LIZA        (TRAINER_REGISTERED_FLAGS_START + REMATCH_TATE_AND_LIZA)
#define FLAG_REGISTERED_JUAN                 (TRAINER_REGISTERED_FLAGS_START + REMATCH_JUAN)
#define FLAG_REGISTERED_SIDNEY               (TRAINER_REGISTERED_FLAGS_START + REMATCH_SIDNEY)
#define FLAG_REGISTERED_PHOEBE               (TRAINER_REGISTERED_FLAGS_START + REMATCH_PHOEBE)
#define FLAG_REGISTERED_GLACIA               (TRAINER_REGISTERED_FLAGS_START + REMATCH_GLACIA)
#define FLAG_REGISTERED_DRAKE                (TRAINER_REGISTERED_FLAGS_START + REMATCH_DRAKE)
#define FLAG_REGISTERED_WALLACE              (TRAINER_REGISTERED_FLAGS_START + REMATCH_WALLACE)

#define FLAG_CYNTHIA_BEATEN_AT_LAKE          0x1AA // Wavebreak Voyages: Cynthia beaten at Holon Lake (also hides her there)
#define FLAG_HIDE_CHANGU_CAFE_CYNTHIA        0x1AB // Wavebreak Voyages: set/cleared by MAP_CHANGU_CITY_CAFE on load

#define FLAG_DEFEATED_DEOXYS                 0x1AC
#define FLAG_BATTLED_DEOXYS                  0x1AD
#define FLAG_SHOWN_EON_TICKET                0x1AE
#define FLAG_SHOWN_AURORA_TICKET             0x1AF
#define FLAG_SHOWN_OLD_SEA_MAP               0x1B0
#define FLAG_MOVE_TUTOR_TAUGHT_SWAGGER       0x1B1
#define FLAG_MOVE_TUTOR_TAUGHT_ROLLOUT       0x1B2
#define FLAG_MOVE_TUTOR_TAUGHT_FURY_CUTTER   0x1B3
#define FLAG_MOVE_TUTOR_TAUGHT_MIMIC         0x1B4
#define FLAG_MOVE_TUTOR_TAUGHT_METRONOME     0x1B5
#define FLAG_MOVE_TUTOR_TAUGHT_SLEEP_TALK    0x1B6
#define FLAG_MOVE_TUTOR_TAUGHT_SUBSTITUTE    0x1B7
#define FLAG_MOVE_TUTOR_TAUGHT_DYNAMICPUNCH  0x1B8
#define FLAG_MOVE_TUTOR_TAUGHT_DOUBLE_EDGE   0x1B9
#define FLAG_MOVE_TUTOR_TAUGHT_EXPLOSION     0x1BA
#define FLAG_DEFEATED_REGIROCK               0x1BB
#define FLAG_DEFEATED_REGICE                 0x1BC
#define FLAG_DEFEATED_REGISTEEL              0x1BD
#define FLAG_DEFEATED_KYOGRE                 0x1BE
#define FLAG_DEFEATED_GROUDON                0x1BF
#define FLAG_CHOI_BAKRI_TALKED               0x1C0 // Orchid G8: the deckhand who lost Choi's crate has told the player what became of him (was FLAG_DEFEATED_RAYQUAZA)
#define FLAG_TOSA_PORT_CHOI_CRATES           0x1C1 // Orchid G8: the crate that moved, on the quay at Tosa Port (was FLAG_DEFEATED_VOLTORB_1_NEW_MAUVILLE)
#define FLAG_BURA_LEE_HAWKER_SCENE           0x1C2 // Orchid G8: Tycoon Lee has tried to buy Bura's hawker centre from his mother (was FLAG_DEFEATED_VOLTORB_2_NEW_MAUVILLE)
#define FLAG_TIMAH_BANK_UMBRELLA             0x1C3 // Orchid G8: the man from the bank has lent the player his umbrella in Timah City (was FLAG_DEFEATED_VOLTORB_3_NEW_MAUVILLE)
#define FLAG_TIMAH_BANK_UMBRELLA_BILL        0x1C4 // Orchid G8: and the bill for it has caught up with the player (was FLAG_DEFEATED_ELECTRODE_1_AQUA_HIDEOUT)
#define FLAG_DEFEATED_ELECTRODE_2_AQUA_HIDEOUT 0x1C5 // FREE
#define FLAG_DEFEATED_SUDOWOODO              0x1C6
#define FLAG_DEFEATED_MEW                    0x1C7
#define FLAG_DEFEATED_LATIAS_OR_LATIOS       0x1C8
#define FLAG_CAUGHT_LATIAS_OR_LATIOS         0x1C9 // FREE
#define FLAG_CAUGHT_MEW                      0x1CA
#define FLAG_MET_SCOTT_AFTER_OBTAINING_STONE_BADGE 0x1CB // FREE
#define FLAG_MET_SCOTT_IN_VERDANTURF         0x1CC // FREE
#define FLAG_MET_SCOTT_IN_FALLARBOR          0x1CD // FREE
#define FLAG_MET_SCOTT_IN_LILYCOVE           0x1CE // FREE
#define FLAG_MET_SCOTT_IN_EVERGRANDE         0x1CF
#define FLAG_MET_SCOTT_ON_SS_TIDAL           0x1D0
#define FLAG_SCOTT_GIVES_BATTLE_POINTS       0x1D1
#define FLAG_COLLECTED_ALL_GOLD_SYMBOLS      0x1D2
#define FLAG_ENABLE_ROXANNE_MATCH_CALL       0x1D3
#define FLAG_ENABLE_BRAWLY_MATCH_CALL        0x1D4
#define FLAG_ENABLE_WATTSON_MATCH_CALL       0x1D5
#define FLAG_ENABLE_FLANNERY_MATCH_CALL      0x1D6
#define FLAG_ENABLE_WINONA_MATCH_CALL        0x1D7
#define FLAG_ENABLE_TATE_AND_LIZA_MATCH_CALL 0x1D8
#define FLAG_ENABLE_JUAN_MATCH_CALL          0x1D9

#define FLAG_CYNTHIA_CAFE_REMATCHED          0x1DA // Wavebreak Voyages: the cafe rematch was won at least once

#define FLAG_SHOWN_MYSTIC_TICKET             0x1DB
#define FLAG_DEFEATED_HO_OH                  0x1DC
#define FLAG_DEFEATED_LUGIA                  0x1DD

#define FLAG_NIGHT_SAFARI_BUST_DONE          0x1DE // Orchid: Team Torrent cleared out of the Night Safari grove
#define FLAG_ITEM_RAILWAY_TUNNELS_B1F_ANTIDOTE     0x1DF // Railway Tunnels B1F item ball (north-east hall) (was FLAG_UNUSED_0x1DF)
#define FLAG_ITEM_RAILWAY_TUNNELS_B1F_POKE_BALL    0x1E0 // Railway Tunnels B1F item ball (south hall) (was FLAG_UNUSED_0x1E0)
#define FLAG_ITEM_RAILWAY_TUNNELS_B1F_SUPER_POTION 0x1E1 // Railway Tunnels B1F item ball (north-west pocket, needs Surf) (was FLAG_UNUSED_0x1E1)
#define FLAG_ITEM_RAILWAY_TUNNELS_B1F_ETHER        0x1E2 // Railway Tunnels B1F item ball (south pocket, needs Surf) (was FLAG_UNUSED_0x1E2)
#define FLAG_UNUSED_0x1E3                    0x1E3 // FREE - Orchid: was FLAG_PAK_STORY_RECEIVED_KRABBY, until G8 took the Delta Krabby out of Pak's part one

// Mystery Gift Flags (Unknown)
#define FLAG_MYSTERY_GIFT_DONE               0x1E4
#define FLAG_MYSTERY_GIFT_1                  0x1E5
#define FLAG_MYSTERY_GIFT_2                  0x1E6
#define FLAG_MYSTERY_GIFT_3                  0x1E7
#define FLAG_MYSTERY_GIFT_4                  0x1E8
#define FLAG_MYSTERY_GIFT_5                  0x1E9
#define FLAG_MYSTERY_GIFT_6                  0x1EA
#define FLAG_MYSTERY_GIFT_7                  0x1EB
#define FLAG_MYSTERY_GIFT_8                  0x1EC
#define FLAG_MYSTERY_GIFT_9                  0x1ED
#define FLAG_MYSTERY_GIFT_10                 0x1EE
#define FLAG_MYSTERY_GIFT_11                 0x1EF
#define FLAG_MYSTERY_GIFT_12                 0x1F0
#define FLAG_MYSTERY_GIFT_13                 0x1F1
#define FLAG_MYSTERY_GIFT_14                 0x1F2
#define FLAG_MYSTERY_GIFT_15                 0x1F3

// Hidden Items
#define FLAG_HIDDEN_ITEMS_START                                                         0x1F4
#define FLAG_HIDDEN_ITEM_SEVII_FIVE_ISLAND_MEMORIAL_PILLAR_RAZZ_BERRY (FLAG_HIDDEN_ITEMS_START + 0x00) // Sevii (was FLAG_HIDDEN_ITEM_LAVARIDGE_TOWN_ICE_HEAL)
#define FLAG_HIDDEN_ITEM_TRICK_HOUSE_NUGGET                  (FLAG_HIDDEN_ITEMS_START + 0x01)
#define FLAG_HIDDEN_ITEM_SEVII_FIVE_ISLAND_MEMORIAL_PILLAR_SITRUS_BERRY (FLAG_HIDDEN_ITEMS_START + 0x02) // Sevii (was FLAG_HIDDEN_ITEM_ROUTE_111_STARDUST)
#define FLAG_HIDDEN_ITEM_SEVII_FIVE_ISLAND_MEMORIAL_PILLAR_BLUK_BERRY (FLAG_HIDDEN_ITEMS_START + 0x03) // Sevii (was FLAG_HIDDEN_ITEM_ROUTE_113_ETHER)
#define FLAG_HIDDEN_ITEM_SEVII_FIVE_ISLAND_ROCKET_WAREHOUSE_NEST_BALL (FLAG_HIDDEN_ITEMS_START + 0x04) // Sevii (was FLAG_HIDDEN_ITEM_ROUTE_114_CARBOS)
#define FLAG_HIDDEN_ITEM_GAVANI_PATH_BLUE_SHARD              (FLAG_HIDDEN_ITEMS_START + 0x05) // Gavani Path (was FLAG_HIDDEN_ITEM_ROUTE_119_CALCIUM)
#define FLAG_HIDDEN_ITEM_GAVANI_PATH_RED_SHARD               (FLAG_HIDDEN_ITEMS_START + 0x06) // Gavani Path (was FLAG_HIDDEN_ITEM_ROUTE_119_ULTRA_BALL)
#define FLAG_HIDDEN_ITEM_ROUTE402_HARD_STONE         (FLAG_HIDDEN_ITEMS_START + 0x07) // Route402 (was FLAG_HIDDEN_ITEM_ROUTE_123_SUPER_REPEL)
#define FLAG_HIDDEN_ITEM_ROUTE402_FULL_HEAL          (FLAG_HIDDEN_ITEMS_START + 0x08) // Route402 (was FLAG_HIDDEN_ITEM_UNDERWATER_124_CARBOS)
#define FLAG_HIDDEN_ITEM_MT_DRAKE_SOUTH_FACE_STAR_PIECE (FLAG_HIDDEN_ITEMS_START + 0x09) // MtDrake_SouthFace (was FLAG_HIDDEN_ITEM_UNDERWATER_124_GREEN_SHARD)
#define FLAG_HIDDEN_ITEM_MT_DRAKE_WEST_FACE_RARE_CANDY (FLAG_HIDDEN_ITEMS_START + 0x0A) // MtDrake_WestFace (was FLAG_HIDDEN_ITEM_UNDERWATER_124_PEARL)
#define FLAG_HIDDEN_ITEM_MT_DRAKE_NORTH_FACE_BIG_NUGGET (FLAG_HIDDEN_ITEMS_START + 0x0B) // MtDrake_NorthFace (was FLAG_HIDDEN_ITEM_UNDERWATER_124_BIG_PEARL)
#define FLAG_HIDDEN_ITEM_MT_DRAKE_1F_RARE_CANDY     (FLAG_HIDDEN_ITEMS_START + 0x0C) // MtDrake_1F (was FLAG_HIDDEN_ITEM_UNDERWATER_126_BLUE_SHARD)
#define FLAG_HIDDEN_ITEM_FERRUM_SHRINE_ROOM1_NUGGET  (FLAG_HIDDEN_ITEMS_START + 0x0D) // FerrumShrine_Room1 (was FLAG_HIDDEN_ITEM_UNDERWATER_124_HEART_SCALE_1)
#define FLAG_HIDDEN_ITEM_FERRUM_SHRINE_ROOM2_PP_UP   (FLAG_HIDDEN_ITEMS_START + 0x0E) // FerrumShrine_Room2 (was FLAG_HIDDEN_ITEM_UNDERWATER_126_HEART_SCALE)
#define FLAG_HIDDEN_ITEM_FERRUM_SHRINE_ROOM3_RARE_CANDY (FLAG_HIDDEN_ITEMS_START + 0x0F) // FerrumShrine_Room3 (was FLAG_HIDDEN_ITEM_UNDERWATER_126_ULTRA_BALL)
#define FLAG_HIDDEN_ITEM_ROUTE403_RELIC_SILVER       (FLAG_HIDDEN_ITEMS_START + 0x10) // Route403 (was FLAG_HIDDEN_ITEM_UNDERWATER_126_STARDUST)
#define FLAG_HIDDEN_ITEM_ROUTE403_RELIC_GOLD         (FLAG_HIDDEN_ITEMS_START + 0x11) // Route403 (was FLAG_HIDDEN_ITEM_UNDERWATER_126_PEARL)
#define FLAG_HIDDEN_ITEM_ROUTE403_RELIC_COPPER       (FLAG_HIDDEN_ITEMS_START + 0x12) // Route403 (was FLAG_HIDDEN_ITEM_UNDERWATER_126_YELLOW_SHARD)
#define FLAG_HIDDEN_ITEM_ROUTE403_RARE_CANDY         (FLAG_HIDDEN_ITEMS_START + 0x13) // Route403 (was FLAG_HIDDEN_ITEM_UNDERWATER_126_IRON)
#define FLAG_HIDDEN_ITEM_REGOLIS_SHRINE_ROOM1_STAR_PIECE (FLAG_HIDDEN_ITEMS_START + 0x14) // RegolisShrine_Room1 (was FLAG_HIDDEN_ITEM_UNDERWATER_126_BIG_PEARL)
#define FLAG_HIDDEN_ITEM_REGOLIS_SHRINE_ROOM2_RARE_CANDY (FLAG_HIDDEN_ITEMS_START + 0x15) // RegolisShrine_Room2 (was FLAG_HIDDEN_ITEM_UNDERWATER_127_STAR_PIECE)
#define FLAG_HIDDEN_ITEM_REGOLIS_SHRINE_ROOM3_BIG_NUGGET (FLAG_HIDDEN_ITEMS_START + 0x16) // RegolisShrine_Room3 (was FLAG_HIDDEN_ITEM_UNDERWATER_127_HP_UP)
#define FLAG_HIDDEN_ITEM_ROUTE404_COMET_SHARD        (FLAG_HIDDEN_ITEMS_START + 0x17) // Route404 (was FLAG_HIDDEN_ITEM_UNDERWATER_127_HEART_SCALE)
#define FLAG_HIDDEN_ITEM_ROUTE405_HONEY              (FLAG_HIDDEN_ITEMS_START + 0x18) // Route405 (was FLAG_HIDDEN_ITEM_UNDERWATER_127_RED_SHARD)
#define FLAG_HIDDEN_ITEM_ROUTE405_RARE_CANDY         (FLAG_HIDDEN_ITEMS_START + 0x19) // Route405 (was FLAG_HIDDEN_ITEM_UNDERWATER_128_PROTEIN)
#define FLAG_HIDDEN_ITEM_ROUTE406_RELIC_VASE         (FLAG_HIDDEN_ITEMS_START + 0x1A) // Route406 (was FLAG_HIDDEN_ITEM_UNDERWATER_128_PEARL)
#define FLAG_HIDDEN_ITEM_SEVII_FIVE_ISLAND_ROCKET_WAREHOUSE_NET_BALL (FLAG_HIDDEN_ITEMS_START + 0x1B) // Sevii (was FLAG_HIDDEN_ITEM_LILYCOVE_CITY_HEART_SCALE)
#define FLAG_HIDDEN_ITEM_SEVII_FOUR_ISLAND_PEARL             (FLAG_HIDDEN_ITEMS_START + 0x1C) // Sevii (was FLAG_HIDDEN_ITEM_FALLARBOR_TOWN_NUGGET)
#define FLAG_HIDDEN_ITEM_ROUTE406_BIG_NUGGET         (FLAG_HIDDEN_ITEMS_START + 0x1D) // Route406 (was FLAG_HIDDEN_ITEM_MT_PYRE_EXTERIOR_ULTRA_BALL)
#define FLAG_HIDDEN_ITEM_SEVII_MT_EMBER_EXTERIOR_FIRE_STONE  (FLAG_HIDDEN_ITEMS_START + 0x1E) // Sevii (was FLAG_HIDDEN_ITEM_ROUTE_113_TM_DOUBLE_TEAM)
#define FLAG_HIDDEN_ITEM_ABANDONED_SHIP_RM_1_KEY             (FLAG_HIDDEN_ITEMS_START + 0x1F)
#define FLAG_HIDDEN_ITEM_ABANDONED_SHIP_RM_2_KEY             (FLAG_HIDDEN_ITEMS_START + 0x20)
#define FLAG_HIDDEN_ITEM_ABANDONED_SHIP_RM_4_KEY             (FLAG_HIDDEN_ITEMS_START + 0x21)
#define FLAG_HIDDEN_ITEM_ABANDONED_SHIP_RM_6_KEY             (FLAG_HIDDEN_ITEMS_START + 0x22)
#define FLAG_HIDDEN_ITEM_SS_TIDAL_LOWER_DECK_LEFTOVERS       (FLAG_HIDDEN_ITEMS_START + 0x23)
#define FLAG_HIDDEN_ITEM_ROUTE408_BIG_PEARL          (FLAG_HIDDEN_ITEMS_START + 0x24) // Tiksi (was FLAG_HIDDEN_ITEM_UNDERWATER_124_CALCIUM)
#define FLAG_HIDDEN_ITEM_SEVII_MT_EMBER_EXTERIOR_ULTRA_BALL  (FLAG_HIDDEN_ITEMS_START + 0x25) // Sevii (was FLAG_HIDDEN_ITEM_ROUTE_104_POTION)
#define FLAG_HIDDEN_ITEM_ROUTE408_PEARL_STRING       (FLAG_HIDDEN_ITEMS_START + 0x26) // Tiksi (was FLAG_HIDDEN_ITEM_UNDERWATER_124_HEART_SCALE_2)
#define FLAG_HIDDEN_ITEM_ROUTE409_STAR_PIECE         (FLAG_HIDDEN_ITEMS_START + 0x27) // Tiksi (was FLAG_HIDDEN_ITEM_ROUTE_121_HP_UP)
#define FLAG_HIDDEN_ITEM_ROUTE409_BIG_NUGGET         (FLAG_HIDDEN_ITEMS_START + 0x28) // Tiksi (was FLAG_HIDDEN_ITEM_ROUTE_121_NUGGET)
#define FLAG_HIDDEN_ITEM_ROUTE409_PP_UP              (FLAG_HIDDEN_ITEMS_START + 0x29) // Tiksi (was FLAG_HIDDEN_ITEM_ROUTE_123_REVIVE)
#define FLAG_HIDDEN_ITEM_SEVII_ONE_ISLAND_TREASURE_BEACH_STARDUST_2 (FLAG_HIDDEN_ITEMS_START + 0x2A) // Sevii (was FLAG_HIDDEN_ITEM_ROUTE_114_REVIVE)
#define FLAG_HIDDEN_ITEM_SEVII_ONE_ISLAND_TREASURE_BEACH_PEARL (FLAG_HIDDEN_ITEMS_START + 0x2B) // Sevii (was FLAG_HIDDEN_ITEM_LILYCOVE_CITY_PP_UP)
#define FLAG_HIDDEN_ITEM_SEVII_ONE_ISLAND_TREASURE_BEACH_PEARL_2 (FLAG_HIDDEN_ITEMS_START + 0x2C) // Sevii (was FLAG_HIDDEN_ITEM_ROUTE_104_SUPER_POTION)
#define FLAG_HIDDEN_ITEM_SEVII_ONE_ISLAND_TREASURE_BEACH_ULTRA_BALL (FLAG_HIDDEN_ITEMS_START + 0x2D) // Sevii (was FLAG_HIDDEN_ITEM_ROUTE_116_SUPER_POTION)
#define FLAG_HIDDEN_ITEM_SEVII_ONE_ISLAND_TREASURE_BEACH_STARDUST (FLAG_HIDDEN_ITEMS_START + 0x2E) // Sevii (was FLAG_HIDDEN_ITEM_ROUTE_106_STARDUST)
#define FLAG_HIDDEN_ITEM_SEVII_ONE_ISLAND_TREASURE_BEACH_ULTRA_BALL_2 (FLAG_HIDDEN_ITEMS_START + 0x2F) // Sevii (was FLAG_HIDDEN_ITEM_ROUTE_106_HEART_SCALE)
#define FLAG_HIDDEN_ITEM_SEVII_ONE_ISLAND_TREASURE_BEACH_STAR_PIECE (FLAG_HIDDEN_ITEMS_START + 0x30) // Sevii (was FLAG_HIDDEN_ITEM_GRANITE_CAVE_B2F_EVERSTONE_1)
#define FLAG_HIDDEN_ITEM_SEVII_ONE_ISLAND_TREASURE_BEACH_BIG_PEARL (FLAG_HIDDEN_ITEMS_START + 0x31) // Sevii (was FLAG_HIDDEN_ITEM_GRANITE_CAVE_B2F_EVERSTONE_2)
#define FLAG_HIDDEN_ITEM_SEVII_SEVEN_ISLAND_SEVAULT_CANYON_CHERI_BERRY (FLAG_HIDDEN_ITEMS_START + 0x32) // Sevii (was FLAG_HIDDEN_ITEM_ROUTE_109_REVIVE)
#define FLAG_HIDDEN_ITEM_SEVII_SEVEN_ISLAND_SEVAULT_CANYON_ENTRANCE_RAWST_BERRY (FLAG_HIDDEN_ITEMS_START + 0x33) // Sevii (was FLAG_HIDDEN_ITEM_ROUTE_109_GREAT_BALL)
#define FLAG_HIDDEN_ITEM_SEVII_SEVEN_ISLAND_TANOBY_RUINS_HEART_SCALE_4 (FLAG_HIDDEN_ITEMS_START + 0x34) // Sevii (was FLAG_HIDDEN_ITEM_ROUTE_109_HEART_SCALE_1)
#define FLAG_HIDDEN_ITEM_SEVII_SIX_ISLAND_LEPPA_BERRY        (FLAG_HIDDEN_ITEMS_START + 0x35) // Sevii (was FLAG_HIDDEN_ITEM_ROUTE_110_GREAT_BALL)
#define FLAG_HIDDEN_ITEM_SEVII_SIX_ISLAND_WATER_PATH_ASPEAR_BERRY (FLAG_HIDDEN_ITEMS_START + 0x36) // Sevii (was FLAG_HIDDEN_ITEM_ROUTE_110_REVIVE)
#define FLAG_HIDDEN_ITEM_SEVII_SIX_ISLAND_WATER_PATH_ORAN_BERRY (FLAG_HIDDEN_ITEMS_START + 0x37) // Sevii (was FLAG_HIDDEN_ITEM_ROUTE_110_FULL_HEAL)
#define FLAG_HIDDEN_ITEM_SEVII_SIX_ISLAND_WATER_PATH_PINAP_BERRY (FLAG_HIDDEN_ITEMS_START + 0x38) // Sevii (was FLAG_HIDDEN_ITEM_ROUTE_111_PROTEIN)
#define FLAG_HIDDEN_ITEM_SEVII_THREE_ISLAND_PP_UP            (FLAG_HIDDEN_ITEMS_START + 0x39) // Sevii (was FLAG_HIDDEN_ITEM_ROUTE_111_RARE_CANDY)
#define FLAG_HIDDEN_ITEM_SEVII_THREE_ISLAND_BERRY_FOREST_RAZZ_BERRY (FLAG_HIDDEN_ITEMS_START + 0x3A) // Sevii (was FLAG_HIDDEN_ITEM_PETALBURG_WOODS_POTION)
#define FLAG_HIDDEN_ITEM_SEVII_THREE_ISLAND_BERRY_FOREST_BLUK_BERRY (FLAG_HIDDEN_ITEMS_START + 0x3B) // Sevii (was FLAG_HIDDEN_ITEM_PETALBURG_WOODS_TINY_MUSHROOM_1)
#define FLAG_HIDDEN_ITEM_SEVII_THREE_ISLAND_BERRY_FOREST_NANAB_BERRY (FLAG_HIDDEN_ITEMS_START + 0x3C) // Sevii (was FLAG_HIDDEN_ITEM_PETALBURG_WOODS_TINY_MUSHROOM_2)
#define FLAG_HIDDEN_ITEM_SEVII_THREE_ISLAND_BERRY_FOREST_WEPEAR_BERRY (FLAG_HIDDEN_ITEMS_START + 0x3D) // Sevii (was FLAG_HIDDEN_ITEM_PETALBURG_WOODS_POKE_BALL)
#define FLAG_HIDDEN_ITEM_SEVII_THREE_ISLAND_BERRY_FOREST_ORAN_BERRY (FLAG_HIDDEN_ITEMS_START + 0x3E) // Sevii (was FLAG_HIDDEN_ITEM_ROUTE_104_POKE_BALL)
#define FLAG_HIDDEN_ITEM_SEVII_THREE_ISLAND_BERRY_FOREST_CHERI_BERRY (FLAG_HIDDEN_ITEMS_START + 0x3F) // Sevii (was FLAG_HIDDEN_ITEM_ROUTE_106_POKE_BALL)
#define FLAG_HIDDEN_ITEM_SEVII_THREE_ISLAND_BERRY_FOREST_CHESTO_BERRY (FLAG_HIDDEN_ITEMS_START + 0x40) // Sevii (was FLAG_HIDDEN_ITEM_ROUTE_109_ETHER)
#define FLAG_HIDDEN_ITEM_SEVII_THREE_ISLAND_BERRY_FOREST_PECHA_BERRY (FLAG_HIDDEN_ITEMS_START + 0x41) // Sevii (was FLAG_HIDDEN_ITEM_ROUTE_110_POKE_BALL)
#define FLAG_HIDDEN_ITEM_SOUTH_TOSA_RESERVE_HEART_SCALE      (FLAG_HIDDEN_ITEMS_START + 0x42) // Orchid: Heart Scale quest (was FLAG_HIDDEN_ITEM_ROUTE_118_HEART_SCALE)
#define FLAG_HIDDEN_ITEM_MT_DRAKE_2F_STAR_PIECE      (FLAG_HIDDEN_ITEMS_START + 0x43) // Tiksi (was FLAG_HIDDEN_ITEM_ROUTE_118_IRON)
#define FLAG_HIDDEN_ITEM_MT_DRAKE_3F_BIG_NUGGET      (FLAG_HIDDEN_ITEMS_START + 0x44) // Tiksi (was FLAG_HIDDEN_ITEM_ROUTE_119_FULL_HEAL)
#define FLAG_HIDDEN_ITEM_MT_DRAKE_4F_PP_UP           (FLAG_HIDDEN_ITEMS_START + 0x45) // Tiksi (was FLAG_HIDDEN_ITEM_ROUTE_120_RARE_CANDY_2)
#define FLAG_HIDDEN_ITEM_ROUTE410_BIG_MUSHROOM       (FLAG_HIDDEN_ITEMS_START + 0x46) // Tiksi (was FLAG_HIDDEN_ITEM_ROUTE_120_ZINC)
#define FLAG_HIDDEN_ITEM_ROUTE410_RARE_BONE          (FLAG_HIDDEN_ITEMS_START + 0x47) // Tiksi (was FLAG_HIDDEN_ITEM_ROUTE_120_RARE_CANDY_1)
#define FLAG_HIDDEN_ITEM_SEVII_THREE_ISLAND_BERRY_FOREST_RAWST_BERRY (FLAG_HIDDEN_ITEMS_START + 0x48) // Sevii (was FLAG_HIDDEN_ITEM_ROUTE_117_REPEL)
#define FLAG_HIDDEN_ITEM_MT_DRAKE_B1F_HEAT_ROCK      (FLAG_HIDDEN_ITEMS_START + 0x49) // Tiksi (was FLAG_HIDDEN_ITEM_ROUTE_121_FULL_HEAL)
#define FLAG_HIDDEN_ITEM_LAKE_RASA_HEART_SCALE       (FLAG_HIDDEN_ITEMS_START + 0x4A) // Tiksi (was FLAG_HIDDEN_ITEM_ROUTE_123_HYPER_POTION)
#define FLAG_HIDDEN_ITEM_SEVII_THREE_ISLAND_BERRY_FOREST_ASPEAR_BERRY (FLAG_HIDDEN_ITEMS_START + 0x4B) // Sevii (was FLAG_HIDDEN_ITEM_LILYCOVE_CITY_POKE_BALL)
#define FLAG_HIDDEN_ITEM_SEVII_THREE_ISLAND_BERRY_FOREST_PERSIM_BERRY (FLAG_HIDDEN_ITEMS_START + 0x4C) // Sevii (was FLAG_HIDDEN_ITEM_JAGGED_PASS_GREAT_BALL)
#define FLAG_HIDDEN_ITEM_SEVII_THREE_ISLAND_BERRY_FOREST_PINAP_BERRY (FLAG_HIDDEN_ITEMS_START + 0x4D) // Sevii (was FLAG_HIDDEN_ITEM_JAGGED_PASS_FULL_HEAL)
#define FLAG_HIDDEN_ITEM_LAKE_INGAT_BIG_PEARL        (FLAG_HIDDEN_ITEMS_START + 0x4E) // Tiksi (was FLAG_HIDDEN_ITEM_MT_PYRE_EXTERIOR_MAX_ETHER)
#define FLAG_HIDDEN_ITEM_LAKE_TEKAD_STAR_PIECE       (FLAG_HIDDEN_ITEMS_START + 0x4F) // Tiksi (was FLAG_HIDDEN_ITEM_MT_PYRE_SUMMIT_ZINC)
#define FLAG_HIDDEN_ITEM_TUNNELS_COMET_SHARD         (FLAG_HIDDEN_ITEMS_START + 0x50) // Tiksi (was FLAG_HIDDEN_ITEM_MT_PYRE_SUMMIT_RARE_CANDY)
#define FLAG_HIDDEN_ITEM_SEVII_FOUR_ISLAND_ULTRA_BALL        (FLAG_HIDDEN_ITEMS_START + 0x51) // Sevii (was FLAG_HIDDEN_ITEM_VICTORY_ROAD_1F_ULTRA_BALL)
#define FLAG_HIDDEN_ITEM_SEVII_THREE_ISLAND_BERRY_FOREST_LUM_BERRY (FLAG_HIDDEN_ITEMS_START + 0x52) // Sevii (was FLAG_HIDDEN_ITEM_VICTORY_ROAD_B2F_ELIXIR)
#define FLAG_HIDDEN_ITEM_SEVII_THREE_ISLAND_BOND_BRIDGE_MAX_REPEL (FLAG_HIDDEN_ITEMS_START + 0x53) // Sevii (was FLAG_HIDDEN_ITEM_VICTORY_ROAD_B2F_MAX_REPEL)
#define FLAG_HIDDEN_ITEM_TUNNELS_RARE_BONE           (FLAG_HIDDEN_ITEMS_START + 0x54) // Tiksi (was FLAG_HIDDEN_ITEM_ROUTE_120_REVIVE)
#define FLAG_HIDDEN_ITEM_SEVII_THREE_ISLAND_BOND_BRIDGE_PEARL (FLAG_HIDDEN_ITEMS_START + 0x55) // Sevii (was FLAG_HIDDEN_ITEM_ROUTE_104_ANTIDOTE)
#define FLAG_HIDDEN_ITEM_SEVII_THREE_ISLAND_BOND_BRIDGE_STARDUST (FLAG_HIDDEN_ITEMS_START + 0x56) // Sevii (was FLAG_HIDDEN_ITEM_ROUTE_108_RARE_CANDY)
#define FLAG_HIDDEN_ITEM_TUNNELS_STAR_PIECE          (FLAG_HIDDEN_ITEMS_START + 0x57) // Tiksi (was FLAG_HIDDEN_ITEM_ROUTE_119_MAX_ETHER)
#define FLAG_HIDDEN_ITEM_SEVII_SEVEN_ISLAND_TANOBY_RUINS_HEART_SCALE (FLAG_HIDDEN_ITEMS_START + 0x58) // Sevii (was FLAG_HIDDEN_ITEM_ROUTE_104_HEART_SCALE)
#define FLAG_HIDDEN_ITEM_SEVII_SEVEN_ISLAND_TANOBY_RUINS_HEART_SCALE_2 (FLAG_HIDDEN_ITEMS_START + 0x59) // Sevii (was FLAG_HIDDEN_ITEM_ROUTE_105_HEART_SCALE)
#define FLAG_HIDDEN_ITEM_SEVII_TWO_ISLAND_CAPE_BRINK_PP_MAX  (FLAG_HIDDEN_ITEMS_START + 0x5A) // Sevii (was FLAG_HIDDEN_ITEM_ROUTE_109_HEART_SCALE_2)
#define FLAG_HIDDEN_ITEM_ROUTE_401_COMET_SHARD               (FLAG_HIDDEN_ITEMS_START + 0x5B) // Route 401 (was FLAG_HIDDEN_ITEM_ROUTE_109_HEART_SCALE_3)
#define FLAG_HIDDEN_ITEM_ROUTE_407_BIG_PEARL                 (FLAG_HIDDEN_ITEMS_START + 0x5C) // Route 407 (was FLAG_HIDDEN_ITEM_ROUTE_128_HEART_SCALE_1)
#define FLAG_HIDDEN_ITEM_ROUTE_407_STAR_PIECE                (FLAG_HIDDEN_ITEMS_START + 0x5D) // Route 407 (was FLAG_HIDDEN_ITEM_ROUTE_128_HEART_SCALE_2)
#define FLAG_HIDDEN_ITEM_ROUTE_401_PEARL_STRING              (FLAG_HIDDEN_ITEMS_START + 0x5E) // Route 401 (was FLAG_HIDDEN_ITEM_ROUTE_128_HEART_SCALE_3)
#define FLAG_HIDDEN_ITEM_SEVII_TWO_ISLAND_CAPE_BRINK_RARE_CANDY (FLAG_HIDDEN_ITEMS_START + 0x5F) // Sevii (was FLAG_HIDDEN_ITEM_PETALBURG_CITY_RARE_CANDY)
#define FLAG_HIDDEN_ITEM_ROUTE_116_BLACK_GLASSES             (FLAG_HIDDEN_ITEMS_START + 0x60)
#define FLAG_HIDDEN_ITEM_SEVII_SEVEN_ISLAND_TANOBY_RUINS_HEART_SCALE_3 (FLAG_HIDDEN_ITEMS_START + 0x61) // Sevii (was FLAG_HIDDEN_ITEM_ROUTE_115_HEART_SCALE)
#define FLAG_HIDDEN_ITEM_SEVII_THREE_ISLAND_DUNSPARCE_TUNNEL_NUGGET (FLAG_HIDDEN_ITEMS_START + 0x62) // Sevii (was FLAG_HIDDEN_ITEM_ROUTE_113_NUGGET)
#define FLAG_HIDDEN_ITEM_QUIET_COVE_PEARL_STRING     (FLAG_HIDDEN_ITEMS_START + 0x63) // Tiksi (was FLAG_HIDDEN_ITEM_ROUTE_123_PP_UP)
#define FLAG_HIDDEN_ITEM_QUIET_COVE_DUSK_STONE       (FLAG_HIDDEN_ITEMS_START + 0x64) // Tiksi (was FLAG_HIDDEN_ITEM_ROUTE_121_MAX_REVIVE)
#define FLAG_HIDDEN_ITEM_QUIET_COVE_COMET_SHARD      (FLAG_HIDDEN_ITEMS_START + 0x65) // Tiksi (was FLAG_HIDDEN_ITEM_ARTISAN_CAVE_B1F_CALCIUM)
#define FLAG_HIDDEN_ITEM_ARTISAN_CAVE_B1F_ZINC               (FLAG_HIDDEN_ITEMS_START + 0x66)
#define FLAG_HIDDEN_ITEM_ARTISAN_CAVE_B1F_PROTEIN            (FLAG_HIDDEN_ITEMS_START + 0x67)
#define FLAG_HIDDEN_ITEM_ARTISAN_CAVE_B1F_IRON               (FLAG_HIDDEN_ITEMS_START + 0x68)
#define FLAG_HIDDEN_ITEM_NIGHT_SAFARI_STARDUST               (FLAG_HIDDEN_ITEMS_START + 0x69)
#define FLAG_HIDDEN_ITEM_NIGHT_SAFARI_TINY_MUSHROOM          (FLAG_HIDDEN_ITEMS_START + 0x6A)
#define FLAG_HIDDEN_ITEM_NIGHT_SAFARI_HONEY                  (FLAG_HIDDEN_ITEMS_START + 0x6B)
#define FLAG_HIDDEN_ITEM_NIGHT_SAFARI_STAR_PIECE             (FLAG_HIDDEN_ITEMS_START + 0x6C)
#define FLAG_HIDDEN_ITEM_NAVEL_ROCK_TOP_SACRED_ASH           (FLAG_HIDDEN_ITEMS_START + 0x6D)
#define FLAG_HIDDEN_ITEM_ROUTE_123_RARE_CANDY                (FLAG_HIDDEN_ITEMS_START + 0x6E)
#define FLAG_HIDDEN_ITEM_SEVII_FIVE_ISLAND_MEMORIAL_PILLAR_BIG_PEARL (FLAG_HIDDEN_ITEMS_START + 0x6F) // Sevii (was FLAG_HIDDEN_ITEM_ROUTE_105_BIG_PEARL)

#define FLAG_VISITED_ONE_ISLAND  0x264 // Sevii: set on entering the island (fly / region map)
#define FLAG_VISITED_TWO_ISLAND  0x265 // Sevii: set on entering the island (fly / region map)
#define FLAG_VISITED_THREE_ISLAND  0x266 // Sevii: set on entering the island (fly / region map)
#define FLAG_VISITED_FOUR_ISLAND  0x267 // Sevii: set on entering the island (fly / region map)
#define FLAG_VISITED_FIVE_ISLAND  0x268 // Sevii: set on entering the island (fly / region map)
#define FLAG_VISITED_SIX_ISLAND  0x269 // Sevii: set on entering the island (fly / region map)
#define FLAG_VISITED_SEVEN_ISLAND  0x26A // Sevii: set on entering the island (fly / region map)
#define FLAG_SEVII_DOTTED_HOLE_OPEN  0x26B // Sevii (was FLAG_UNUSED_0x26B): Ruin Valley's dotted door opens (default sealed)
#define FLAG_SEVII_TANOBY_OPEN  0x26C // Sevii (was FLAG_UNUSED_0x26C): the seven Tanoby chamber doors open (default sealed)
#define FLAG_ITEM_CHANGU_AIRPORT_TM_AERIAL_ACE  0x26D // Changu Airport item ball: TM Aerial Ace (was FLAG_UNUSED_0x26D)
#define FLAG_ITEM_CHANGU_AIRPORT_AWAKENING  0x26E // Changu Airport item ball: Awakening (was FLAG_UNUSED_0x26E)
#define FLAG_CHANGU_AIRPORT_ATC_CLEARED  0x26F // Changu Airport: the control tower guard has checked the player's permit and stands aside for good (was FLAG_UNUSED_0x26F)
#define FLAG_CHANGU_TOWER_MATT_DEFEATED  0x270 // Changu Airport: Matt beaten in the control room. Hides Team Torrent in the tower and the worker at the cargo door (was FLAG_UNUSED_0x270)
#define FLAG_CHANGU_CARGO_DOOR_OPEN  0x271 // Changu Airport: cargo grunt beaten, the secret door to the hidden base stays open and he is gone (was FLAG_UNUSED_0x271)
#define FLAG_CHANGU_BASE_ENTRANCE_DONE  0x272 // Changu Airport hidden base: entrance scene done, the male grunt is gone and the female grunt stands aside (was FLAG_UNUSED_0x272)
#define FLAG_NO_WHITEOUT  0x273 // Orchid: B_FLAG_NO_WHITEOUT, losing to a Trainer carries on the script (Maria's borrowed cats); whiting out clears it (was FLAG_UNUSED_0x273)
#define FLAG_ITEM_CORRAL_GYM_BIG_PEARL  0x274 // Corral Gym item ball: the Big Pearl in the closed room (was FLAG_UNUSED_0x274)
#define FLAG_PINESTAMP_SENG_PHONE  0x275 // Pinestamp allotments: Uncle Seng is in the Rotom Phone's contacts (was FLAG_UNUSED_0x275)
#define FLAG_JURAN_CASINO_FREED_GLIMMET  0x276 // Juran casino stores: let out of its cage (was FLAG_UNUSED_0x276)
#define FLAG_JURAN_CASINO_FREED_KOMALA  0x277 // The same (was FLAG_UNUSED_0x277)
#define FLAG_JURAN_CASINO_FREED_SINISTEA  0x278 // The same (was FLAG_UNUSED_0x278)
#define FLAG_JURAN_CASINO_FREED_TADBULB  0x279 // The same (was FLAG_UNUSED_0x279)
#define FLAG_PINESTAMP_DENG_PHONE  0x27A // Pinestamp ranch: Deng is in the Rotom Phone's contacts (was FLAG_UNUSED_0x27A)
#define FLAG_TIKSI_LENT_SNEASLER                                    0x27B // Orchid: Bram has lent the player a Sneasler, so handholds can be climbed (was FLAG_UNUSED_0x27B)
#define FLAG_HIDE_MT_DRAKE_1F_GRUNTS                                0x27C // Orchid: Torrent has left Mt. Drake 1F and the ladder is back (was FLAG_UNUSED_0x27C)
#define FLAG_HIDE_FERRUM_SHRINE_PAIR                                0x27D // Orchid: Oda and Varg have left Ferrum Shrine (was FLAG_UNUSED_0x27D)
#define FLAG_HIDE_WEST_FACE_BRAM                                    0x27E // Orchid: Bram has gone into Ferrum Shrine (was FLAG_UNUSED_0x27E)
#define FLAG_HIDE_DRAKE_NORTH_GUARD                                 0x27F // The grunt in front of the North Face's cave. Set when the player has come up through 1F (was FLAG_UNUSED_0x27F)
#define FLAG_VISITED_HOLON_VILLAGE 0x280 // Orchid Holon: set on entering Holon Village
#define FLAG_VISITED_HOLON_LAKE    0x281 // Orchid Holon: set on entering Holon Lake
#define FLAG_HOLON_BERRIES_PLANTED 0x282 // Orchid Holon: village berry trees planted once
#define FLAG_HOLON_RECEIVED_EEVEE  0x283 // Orchid Holon: Eevee-delta gift (Research Tower 2F)
#define FLAG_HOLON_HIDE_GYARADOS   0x284 // Orchid Holon: shiny Gyarados-delta static (Holon Lake) gone
#define FLAG_HOLON_SPHERE_GLOW     0x285 // Orchid Holon: lake sphere glows (set after Cynthia)
#define FLAG_HOLON_FABA_DEFEATED      0x286 // Wavebreak Voyages: Holon Leader Faba beaten (hides him on Tower 2F, unlocks the Eevee-delta gift)
#define FLAG_HOLON_POWER_SPOTS_HEALED 0x287 // Wavebreak Voyages: drained rings round the Power Spots heal (palette 07 swap, src/holon.c)
#define FLAG_JURAN_CITY_STALLHOLDER_GIFT  0x288 // Juran City: the stallholder has thanked the player for seeing off Tycoon Lee (was FLAG_UNUSED_0x288)
#define FLAG_TEAM_TORRENT_FINISHED  0x289 // Matt is beaten (TiksiTemple_Hall sets it). Opens the Battle Park's gatehouse; the grunts in the Juran casino stayed for the pay, and Shelly has another scene (was FLAG_UNUSED_0x289)
#define FLAG_JURAN_CASINO_CHOI_LEFT  0x28A // Juran casino: Tycoon Choi has been seen leaving the office (was FLAG_UNUSED_0x28A)
#define FLAG_RIMBA_WOOD_MET_MELATI                                  0x28B // Orchid: Melati walks through Rimba Wood with the player (was FLAG_UNUSED_0x28B)
#define FLAG_HIDE_RIMBA_WOOD_FIRST_PAIR                             0x28C // Orchid: Sunniva and Ebbe are beaten (was FLAG_UNUSED_0x28C)
#define FLAG_HIDE_RIMBA_WOOD_SECOND_PAIR                            0x28D // Orchid: Elka and Joren are beaten (was FLAG_UNUSED_0x28D)
#define FLAG_TIKSI_SAW_MURALS                                       0x28E // Orchid: all of Tanglyn's murals looked at, so the dust on Route 406 has settled (was FLAG_UNUSED_0x28E)
#define FLAG_HIDE_DRAKE_3F_BOULDERS                                 0x28F // Mt. Drake 3F's boulders stay out of the way once the player has been up to 4F (was FLAG_UNUSED_0x28F)
#define FLAG_VISITED_BATTLE_RESORT  0x290 // Battle Resort: fly point, set by the map script (was FLAG_UNUSED_0x290)
#define FLAG_ITEM_RESORT_BOARDWALK_STAR_PIECE  0x291 // Resort boardwalk item ball: on the sandbar (was FLAG_UNUSED_0x291)
#define FLAG_ITEM_RESORT_BOARDWALK_PP_MAX  0x292 // Resort boardwalk item ball: at the north moorings (was FLAG_UNUSED_0x292)
#define FLAG_VILLA_KEYS  0x293 // Villa de Pula's keys. Hides the two guards too (was FLAG_UNUSED_0x293)
#define FLAG_VILLA_SHEETS_OFF_HALL  0x294 // Villa de Pula: the hall's dust sheets are off (was FLAG_UNUSED_0x294)
#define FLAG_VILLA_SHEETS_OFF_LOUNGE  0x295 // Villa de Pula: the lounge's (was FLAG_UNUSED_0x295)
#define FLAG_VILLA_SHEETS_OFF_BEDROOM  0x296 // Villa de Pula: the bedroom's (was FLAG_UNUSED_0x296)
#define FLAG_VILLA_SHEETS_OFF_TROPHY_ROOM  0x297 // Villa de Pula: the trophy room's (was FLAG_UNUSED_0x297)
#define FLAG_VILLA_HAS_VISITORS  0x298 // Battle Resort: one room's furnished, so people come to see it and the furniture dealer opens (was FLAG_UNUSED_0x298)
#define FLAG_HIDE_VILLA_VISITORS  0x299 // Battle Resort: set by the map script until they come (was FLAG_UNUSED_0x299)
#define FLAG_VILLA_PARTY  0x29A // Villa de Pula: the housewarming's on, until the player leaves Battle Resort (was FLAG_UNUSED_0x29A)
#define FLAG_RESORT_HAS_SYNDICATE  0x29B // Battle Resort: the party's been, so the Ribbon Syndicate has the old palace (was FLAG_UNUSED_0x29B)
#define FLAG_SYNDICATE_MEMBER  0x29C // Battle Resort: the player's shown the Ribbon Syndicate a ribbon (was FLAG_UNUSED_0x29C)
#define FLAG_RESORT_HAS_CONTESTS  0x29D // Battle Resort: the whole villa's furnished, so the contest hall's open (was FLAG_UNUSED_0x29D)
#define FLAG_PAK_LAST_PAPERS             0x29E // Orchid: Tycoon Pak, part two (docs/orchid/tycoon_pak_last_battle.md): Stern has shown the player Faba's papers (was FLAG_UNUSED_0x29E)
#define FLAG_PAK_LAST_PARK               0x29F // Orchid: the Spire's guide has said where the Battle Park's bills go (was FLAG_UNUSED_0x29F)
#define FLAG_PAK_LAST_BILLS              0x2A0 // Orchid: the man at the Cove Inn has given Pak away, so the villa's guards will battle (was FLAG_UNUSED_0x2A0)
#define FLAG_POWER_PLANT_SAVED  0x2A1 // Orchid: Shelly is beaten at the Power Plant and every town but Inka City has its lights back. Set by the Power Plant half; opens the way east of Inka City (was FLAG_UNUSED_0x2A1)
#define FLAG_DESALINATION_PLANT_DESTROYED  0x2A2 // Orchid: the Desalination Plant has blown up for good (docs/orchid/desalination_plant.md) (was FLAG_UNUSED_0x2A2)
#define FLAG_ITEM_ROUTE_315_PP_UP  0x2A3 // Route 315 item ball: past the pipes, by Surf (was FLAG_UNUSED_0x2A3)
#define FLAG_ITEM_ROUTE_315_MAX_ETHER  0x2A4 // Route 315 item ball: in the clearing in the wood (was FLAG_UNUSED_0x2A4)
#define FLAG_INKA_CITY_LIGHTS_BACK  0x2A5 // Orchid: Inka City has its power back, after the Desalination Plant; set by the scene in the street. See InkaCity_IsDark (was FLAG_UNUSED_0x2A5)
#define FLAG_INKA_CITY_MET_FREA  0x2A6 // Orchid: Frea has explained the blackout, in Inka City's cold store (was FLAG_UNUSED_0x2A6)
#define FLAG_ITEM_DESALINATION_FILTER_HALL_HYPER_POTION  0x2A7 // Desalination Plant, filter hall item ball (was FLAG_UNUSED_0x2A7)
#define FLAG_ITEM_DESALINATION_VALVE_HALL_WATER_STONE  0x2A8 // Desalination Plant, valve hall item ball: top left (was FLAG_UNUSED_0x2A8)
#define FLAG_ITEM_DESALINATION_VALVE_HALL_RARE_CANDY  0x2A9 // Desalination Plant, valve hall item ball: bottom left (was FLAG_UNUSED_0x2A9)
#define FLAG_INKA_CITY_RECEIVED_MYSTIC_WATER  0x2AA // Orchid: the Desalination Plant's scientist, staying at Inka City's Pokémon Centre, has said thank you (was FLAG_UNUSED_0x2AA)
#define FLAG_ITEM_POWER_PLANT_CELLAR_THUNDER_STONE  0x2AB // Orchid: Power Plant item ball, the Switching Station's cellar (was FLAG_UNUSED_0x2AB)
#define FLAG_ITEM_POWER_PLANT_HALL_MAGNET  0x2AC // Orchid: Power Plant item ball, the Generating Hall, 2F (was FLAG_UNUSED_0x2AC)
#define FLAG_ITEM_POWER_PLANT_STASH_ELECTIRIZER  0x2AD // Orchid: Power Plant item ball, the basement, Torrent's stash (was FLAG_UNUSED_0x2AD)
#define FLAG_ITEM_POWER_PLANT_STORES_MAX_REVIVE  0x2AE // Orchid: Power Plant item ball, the basement's stores (was FLAG_UNUSED_0x2AE)
#define FLAG_DESALINATION_RECEIVED_BIG_PEARL  0x2AF // Orchid: the membrane hall's engineer has given away what was stuck in the intake (was FLAG_UNUSED_0x2AF)
#define FLAG_TYCOON_CHOI_FINISHED                                   0x2B0 // Orchid: Tycoon Choi has been beaten for good, in the sea cave by Furong Village. Pak's last battle waits for this (docs/orchid/tycoon_choi_part_two.md) (was FLAG_UNUSED_0x2B0)
#define FLAG_PALM_CORRAL_CALL  0x2B1 // Orchid: Professor Palm has rung about the train to Corral City (data/scripts/palm_train.pory) (was FLAG_UNUSED_0x2B1)
#define FLAG_PALM_CORRAL_BOARDED  0x2B2 // Orchid: the player and Palm are on that train, or have been (was FLAG_UNUSED_0x2B2)
#define FLAG_PALM_CORRAL_DONE  0x2B3 // Orchid: Palm has said goodbye at Corral City, and its station and Pokétopia Gate's are open (was FLAG_UNUSED_0x2B3)
#define FLAG_KANTU_FALLS_MERU_CALLED  0x2B4 // Meru has rung about the warm river (was FLAG_UNUSED_0x2B4)
#define FLAG_KANTU_FALLS_HARU_SEEN    0x2B5 // Kantu Falls: Haru has asked the player to go up the Peak (was FLAG_UNUSED_0x2B5)
#define FLAG_ITEM_KANTU_CAVE_NEVER_MELT_ICE  0x2B6 // Orchid: Kantu Cave item ball, W5 (was FLAG_UNUSED_0x2B6)
#define FLAG_ITEM_KANTU_CAVE_MAX_REPEL  0x2B7 // Orchid: Kantu Cave item ball, W5 (was FLAG_UNUSED_0x2B7)
#define FLAG_ITEM_KANTU_CAVE_FULL_RESTORE  0x2B8 // Orchid: Kantu Cave item ball, W5 (was FLAG_UNUSED_0x2B8)
#define FLAG_WATER_PETITION_LAUNCHED  0x2B9 // Changu City: the petition's launch has been seen (was FLAG_UNUSED_0x2B9)
#define FLAG_WATER_PETITION_RESULT    0x2BA // Changu City: Quek has told the player the result (was FLAG_UNUSED_0x2BA)
#define FLAG_WATER_PETITION_PRESENT   0x2BB // The present from Quek or from the Rangers, whichever side was signed (was FLAG_UNUSED_0x2BB)

// Event Flags
#define FLAG_HIDE_SOUTH_TOSA_RESERVE_BIRCH_STARTERS_BAG                      0x2BC
#define FLAG_HIDE_APPRENTICE                                        0x2BD
#define FLAG_HIDE_POKEMON_CENTER_2F_MYSTERY_GIFT_MAN                0x2BE
#define FLAG_HIDE_BATTLE_TOWER_MULTI_BATTLE_PARTNER_1               0x2C7
#define FLAG_HIDE_BATTLE_TOWER_MULTI_BATTLE_PARTNER_2               0x2C8
#define FLAG_HIDE_BATTLE_TOWER_MULTI_BATTLE_PARTNER_3               0x2C9
#define FLAG_HIDE_BATTLE_TOWER_MULTI_BATTLE_PARTNER_4               0x2CA
#define FLAG_HIDE_BATTLE_TOWER_MULTI_BATTLE_PARTNER_5               0x2CB
#define FLAG_HIDE_BATTLE_TOWER_MULTI_BATTLE_PARTNER_6               0x2CC
#define FLAG_HIDE_SAFARI_ZONE_SOUTH_CONSTRUCTION_WORKERS            0x2CD
#define FLAG_HIDE_MEW                                               0x2CE
#define FLAG_HIDE_ROUTE_104_RIVAL                                   0x2CF
#define FLAG_HIDE_SOUTH_TOSA_RESERVE_BIRCH_ZIGZAGOON_BATTLE                  0x2D0
#define FLAG_HIDE_TOSA_PORT_BIRCHS_LAB_BIRCH                  0x2D1
#define FLAG_HIDE_TOSA_PORT_MAYS_HOUSE_RIVAL_BEDROOM          0x2D2
#define FLAG_HIDE_MATT_SHIP_MATT                                   0x2D3 // Orchid W7: Matt on the ship's bridge, gone once beaten (was FLAG_HIDE_ROUTE_103_RIVAL)
#define FLAG_HIDE_INKA_GYM_GUIDE                                    0x2D4 // Orchid W7: the Guide steps aside from Frea's door once Matt is beaten (was FLAG_HIDE_PETALBURG_WOODS_DEVON_EMPLOYEE)
#define FLAG_HIDE_ROUTE401_CRATE_GRUNTS                             0x2D5 // G10: the two grunts at the crates on Route 401 have gone north (was FLAG_HIDE_PETALBURG_WOODS_AQUA_GRUNT)
#define FLAG_HIDE_PETALBURG_CITY_WALLY                              0x2D6
#define FLAG_HIDE_MOSSDEEP_CITY_STEVENS_HOUSE_INVISIBLE_NINJA_BOY   0x2D7
#define FLAG_KANTU_COURTNEY_GOODBYE                                 0x2D8 // Orchid: Courtney has said goodbye at the visitor centre and walked out, W6c (was FLAG_HIDE_PETALBURG_CITY_WALLYS_MOM)

#define FLAG_KANTU_COURTNEY_DEFEATED                                0x2D9 // Orchid: Courtney is beaten in Kantu Cave's Spring and arrested, W6. Moves the water plant to WATER_PLANT_COURTNEY_BEATEN (was FLAG_UNUSED_0x2D9)

#define FLAG_HIDE_LILYCOVE_FAN_CLUB_INTERVIEWER                     0x2DA
#define FLAG_HIDE_RUSTBORO_CITY_AQUA_GRUNT                          0x2DB
#define FLAG_HIDE_RUSTBORO_CITY_DEVON_EMPLOYEE_1                    0x2DC
#define FLAG_TIKSI_INES_TOLD                                        0x2DD // G10: Ines has told the player what her family was told about the giants (was FLAG_HIDE_SEAFLOOR_CAVERN_ROOM_9_KYOGRE_ASLEEP)
#define FLAG_HIDE_PLAYERS_HOUSE_DAD                                 0x2DE
#define FLAG_HIDE_TOSA_PORT_BRENDANS_HOUSE_RIVAL_SIBLING      0x2DF
#define FLAG_HIDE_TOSA_PORT_MAYS_HOUSE_RIVAL_SIBLING          0x2E0
#define FLAG_TIKSI_HARU_CALLED                                      0x2E1 // G10: Haru rang after Ube, and is coming to Drake Base Camp (was FLAG_HIDE_MOSSDEEP_CITY_SPACE_CENTER_MAGMA_NOTE)
#define FLAG_HIDE_ROUTE_104_MR_BRINEY                               0x2E2
#define FLAG_HIDE_BRINEYS_HOUSE_MR_BRINEY                           0x2E3
#define FLAG_HIDE_MR_BRINEY_DEWFORD_TOWN                            0x2E4
#define FLAG_HIDE_ROUTE_109_MR_BRINEY                               0x2E5
#define FLAG_HIDE_ROUTE_104_MR_BRINEY_BOAT                          0x2E6
#define FLAG_HIDE_MR_BRINEY_BOAT_DEWFORD_TOWN                       0x2E7
#define FLAG_HIDE_ROUTE_109_MR_BRINEY_BOAT                          0x2E8
#define FLAG_HIDE_TOSA_PORT_BRENDANS_HOUSE_BRENDAN            0x2E9
#define FLAG_HIDE_TOSA_PORT_MAYS_HOUSE_MAY                    0x2EA
#define FLAG_HIDE_SAFARI_ZONE_SOUTH_EAST_EXPANSION                  0x2EB
#define FLAG_HIDE_LILYCOVE_HARBOR_EVENT_TICKET_TAKER                0x2EC
#define FLAG_HIDE_SLATEPORT_CITY_SCOTT                              0x2ED
#define FLAG_HIDDEN_ITEM_GALANGAL_FOREST_HEAL_POWDER 0x2EE // Galangal Forest (was FLAG_HIDE_SOUTH_TOSA_RESERVE_ZIGZAGOON)
#define FLAG_HIDE_VICTORY_ROAD_EXIT_WALLY                           0x2EF
#define FLAG_HIDE_TOSA_PORT_MOM_OUTSIDE                       0x2F0
#define FLAG_TIKSI_TORRENT_PASS                                     0x2F1 // G10: the impostor dropped his Torrent pass at the Snowbound Lodge (was FLAG_HIDE_MOSSDEEP_CITY_SPACE_CENTER_1F_STEVEN)
#define FLAG_HIDE_TOSA_PORT_PLAYERS_HOUSE_VIGOROTH_1          0x2F2
#define FLAG_HIDE_TOSA_PORT_PLAYERS_HOUSE_VIGOROTH_2          0x2F3
#define FLAG_HIDE_MOSSDEEP_CITY_SPACE_CENTER_1F_TEAM_MAGMA          0x2F4
#define FLAG_HIDE_TOSA_PORT_PLAYERS_BEDROOM_MOM               0x2F5
#define FLAG_HIDE_TOSA_PORT_BRENDANS_HOUSE_MOM                0x2F6
#define FLAG_HIDE_TOSA_PORT_MAYS_HOUSE_MOM                    0x2F7
#define FLAG_HIDE_TOSA_PORT_BRENDANS_HOUSE_RIVAL_BEDROOM      0x2F8
#define FLAG_HIDE_TOSA_PORT_BRENDANS_HOUSE_TRUCK              0x2F9
#define FLAG_HIDE_TOSA_PORT_MAYS_HOUSE_TRUCK                  0x2FA
#define FLAG_HIDE_DEOXYS                                            0x2FB
#define FLAG_HIDDEN_ITEM_GALANGAL_FOREST_BIG_ROOT 0x2FC // Galangal Forest (was FLAG_HIDE_BIRTH_ISLAND_DEOXYS_TRIANGLE)
#define FLAG_HIDE_MAUVILLE_CITY_SCOTT                               0x2FD
#define FLAG_HIDE_VERDANTURF_TOWN_SCOTT                             0x2FE
#define FLAG_HIDE_FALLARBOR_TOWN_BATTLE_TENT_SCOTT                  0x2FF
#define FLAG_TIKSI_SHELLY_FERRUM                                    0x300 // G10: Shelly has talked to the player above Ferrum Shrine (was FLAG_HIDE_ROUTE_111_VICTOR_WINSTRATE)
#define FLAG_HIDE_ROUTE_111_VICTORIA_WINSTRATE                      0x301
#define FLAG_HIDE_ROUTE_111_VIVI_WINSTRATE                          0x302
#define FLAG_HIDE_ROUTE_111_VICKY_WINSTRATE                         0x303
#define FLAG_TIKSI_SHELLY_RIMBA                                     0x304 // G10: Shelly and the grunts who walked out have let Rimba Wood's Pokemon go (was FLAG_HIDE_PETALBURG_GYM_NORMAN)
#define FLAG_HIDDEN_ITEM_GALANGAL_FOREST_ENERGY_ROOT 0x305 // Galangal Forest (was FLAG_HIDE_SKY_PILLAR_TOP_RAYQUAZA)
#define FLAG_HIDE_LILYCOVE_CONTEST_HALL_CONTEST_ATTENDANT_1         0x306
#define FLAG_TIKSI_SHELLY_PEAK                                      0x307 // G10: Shelly has told the player on the Peak how the signal machine works (was FLAG_HIDE_LILYCOVE_MUSEUM_CURATOR)
#define FLAG_HIDE_LILYCOVE_MUSEUM_PATRON_1                          0x308
#define FLAG_HIDE_LILYCOVE_MUSEUM_PATRON_2                          0x309
#define FLAG_HIDE_LILYCOVE_MUSEUM_PATRON_3                          0x30A
#define FLAG_HIDE_LILYCOVE_MUSEUM_PATRON_4                          0x30B
#define FLAG_HIDE_LILYCOVE_MUSEUM_TOURISTS                          0x30C
#define FLAG_HIDE_PETALBURG_GYM_GREETER                             0x30D
#define FLAG_HIDDEN_ITEM_CHALLENGERS_TRAIL_CLIFFS_MAX_ETHER 0x30E // Challenger's Trail cliff (was FLAG_HIDE_MARINE_CAVE_KYOGRE)
#define FLAG_HIDDEN_ITEM_CHALLENGERS_TRAIL_CLIFFS_REVIVE 0x30F // Challenger's Trail cliff (was FLAG_HIDE_TERRA_CAVE_GROUDON)
#define FLAG_HIDE_TOSA_PORT_BRENDANS_HOUSE_RIVAL_MOM          0x310
#define FLAG_HIDE_TOSA_PORT_MAYS_HOUSE_RIVAL_MOM              0x311
#define FLAG_HIDE_ROUTE_119_SCOTT                                   0x312
#define FLAG_HIDDEN_ITEM_CHALLENGERS_TRAIL_1F_ULTRA_BALL 0x313 // Challenger's Trail 1F (was FLAG_HIDE_LILYCOVE_MOTEL_SCOTT)
#define FLAG_HIDDEN_ITEM_CHALLENGERS_TRAIL_2F_MAX_ELIXIR 0x314 // Challenger's Trail 2F (was FLAG_HIDE_MOSSDEEP_CITY_SCOTT)
#define FLAG_HIDE_FANCLUB_OLD_LADY                                  0x315
#define FLAG_HIDE_FANCLUB_BOY                                       0x316
#define FLAG_HIDE_FANCLUB_LITTLE_BOY                                0x317
#define FLAG_HIDE_FANCLUB_LADY                                      0x318
#define FLAG_HIDE_EVER_GRANDE_POKEMON_CENTER_1F_SCOTT               0x319
#define FLAG_HIDE_TOSA_PORT_RIVAL                             0x31A
#define FLAG_HIDE_TOSA_PORT_BIRCH                             0x31B
#define FLAG_HIDE_ROUTE_111_GABBY_AND_TY_1                          0x31C
#define FLAG_HIDE_ROUTE_118_GABBY_AND_TY_1                          0x31D
#define FLAG_HIDE_ROUTE_120_GABBY_AND_TY_1                          0x31E
#define FLAG_HIDE_ROUTE_111_GABBY_AND_TY_2                          0x31F
#define FLAG_HIDDEN_ITEM_CHALLENGERS_TRAIL_3F_FULL_RESTORE 0x320 // Challenger's Trail 3F (was FLAG_HIDE_LUGIA)
#define FLAG_ITEM_KANTU_FALLS_MYSTIC_WATER                          0x321 // Orchid: item ball (was FLAG_HIDE_HO_OH)
#define FLAG_HIDE_LILYCOVE_CONTEST_HALL_REPORTER                    0x322
#define FLAG_HIDE_SLATEPORT_CITY_CONTEST_REPORTER                   0x323
#define FLAG_HIDE_MAUVILLE_CITY_WALLY                               0x324
#define FLAG_ITEM_KANTU_FALLS_SUPER_POTION                          0x325 // Orchid: item ball (was FLAG_HIDE_MAUVILLE_CITY_WALLYS_UNCLE)
#define FLAG_HIDE_VERDANTURF_TOWN_WANDAS_HOUSE_WALLY                0x326
#define FLAG_HIDE_RUSTURF_TUNNEL_WANDAS_BOYFRIEND                   0x327
#define FLAG_HIDE_VERDANTURF_TOWN_WANDAS_HOUSE_WANDAS_BOYFRIEND     0x328
#define FLAG_HIDE_VERDANTURF_TOWN_WANDAS_HOUSE_WALLYS_UNCLE         0x329
#define FLAG_ITEM_KANTU_FALLS_NET_BALL                              0x32A // Orchid: item ball (was FLAG_HIDE_SS_TIDAL_CORRIDOR_SCOTT)
#define FLAG_HIDE_TOSA_PORT_BIRCHS_LAB_POKEBALL_CYNDAQUIL     0x32B
#define FLAG_HIDE_TOSA_PORT_BIRCHS_LAB_POKEBALL_TOTODILE      0x32C
#define FLAG_ITEM_KANTU_FALLS_PEARL_STRING                          0x32D // Orchid: item ball (was FLAG_HIDE_ROUTE_116_DROPPED_GLASSES_MAN)
#define FLAG_HIDE_RUSTBORO_CITY_RIVAL                               0x32E
#define FLAG_HIDE_TOSA_PORT_BRENDANS_HOUSE_2F_SWABLU_DOLL     0x32F
#define FLAG_HIDE_SOOTOPOLIS_CITY_WALLACE                           0x330
#define FLAG_HIDE_TOSA_PORT_BRENDANS_HOUSE_2F_POKE_BALL       0x331
#define FLAG_HIDE_TOSA_PORT_MAYS_HOUSE_2F_POKE_BALL           0x332
#define FLAG_ITEM_ROUTE304_MIRACLE_SEED                             0x333 // Orchid: item ball (was FLAG_HIDE_ROUTE_112_TEAM_MAGMA)
#define FLAG_ITEM_ROUTE304_HYPER_POTION                             0x334 // Orchid: item ball (was FLAG_HIDE_CAVE_OF_ORIGIN_B1F_WALLACE)
#define FLAG_ITEM_ROUTE304_REVIVE                                   0x335 // Orchid: item ball (was FLAG_HIDE_AQUA_HIDEOUT_1F_GRUNT_1_BLOCKING_ENTRANCE)
#define FLAG_ITEM_ROUTE304_SUPER_REPEL                              0x336 // Orchid: item ball (was FLAG_HIDE_AQUA_HIDEOUT_1F_GRUNT_2_BLOCKING_ENTRANCE)
#define FLAG_HIDE_MOSSDEEP_CITY_TEAM_MAGMA                          0x337
#define FLAG_HIDE_PETALBURG_GYM_WALLYS_DAD                          0x338
#define FLAG_ITEM_ROUTE303_SUPER_POTION                             0x339 // Orchid: item ball (was FLAG_HIDE_LEGEND_MON_CAVE_OF_ORIGIN)
#define FLAG_HIDE_SOOTOPOLIS_CITY_ARCHIE                            0x33A
#define FLAG_HIDE_SOOTOPOLIS_CITY_MAXIE                             0x33B
#define FLAG_HIDE_SEAFLOOR_CAVERN_ROOM_9_ARCHIE                     0x33C
#define FLAG_HIDE_SEAFLOOR_CAVERN_ROOM_9_MAXIE                      0x33D
#define FLAG_HIDE_PETALBURG_CITY_WALLYS_DAD                         0x33E
#define FLAG_HIDE_SEAFLOOR_CAVERN_ROOM_9_MAGMA_GRUNTS               0x33F
#define FLAG_HIDE_LILYCOVE_CONTEST_HALL_BLEND_MASTER                0x340
#define FLAG_ITEM_ROUTE303_PP_UP                                    0x341 // Orchid: item ball (was FLAG_HIDE_GRANITE_CAVE_STEVEN)
#define FLAG_HIDE_ROUTE_128_STEVEN                                  0x342
#define FLAG_HIDE_SLATEPORT_CITY_GABBY_AND_TY                       0x343
#define FLAG_ITEM_ROUTE303_BIG_MUSHROOM                             0x344 // Orchid: item ball (was FLAG_HIDE_BATTLE_FRONTIER_RECEPTION_GATE_SCOTT)
#define FLAG_HIDE_ROUTE_110_BIRCH                                   0x345
#define FLAG_HIDE_TOSA_PORT_BIRCHS_LAB_POKEBALL_CHIKORITA     0x346
#define FLAG_ITEM_ROUTE303_GREAT_BALL                               0x347 // Orchid: item ball (was FLAG_HIDE_SOOTOPOLIS_CITY_MAN_1)
#define FLAG_HIDE_SLATEPORT_CITY_CAPTAIN_STERN                      0x348
#define FLAG_HIDE_SLATEPORT_CITY_HARBOR_CAPTAIN_STERN               0x349
#define FLAG_HIDE_BATTLE_FRONTIER_SUDOWOODO                         0x34A
#define FLAG_ITEM_ROUTE303_DUSK_BALL                                0x34B // Orchid: item ball (was FLAG_HIDE_ROUTE_111_ROCK_SMASH_TIP_GUY)
#define FLAG_HIDE_RUSTBORO_CITY_SCIENTIST                           0x34C
#define FLAG_HIDE_SLATEPORT_CITY_HARBOR_AQUA_GRUNT                  0x34D
#define FLAG_HIDE_SLATEPORT_CITY_HARBOR_ARCHIE                      0x34E
#define FLAG_ITEM_ROUTE316_SUPER_POTION                             0x34F // Orchid: item ball (was FLAG_HIDE_JAGGED_PASS_MAGMA_GUARD)
#define FLAG_HIDE_SLATEPORT_CITY_HARBOR_SUBMARINE_SHADOW            0x350
#define FLAG_HIDE_TOSA_PORT_MAYS_HOUSE_2F_PICHU_DOLL          0x351
#define FLAG_ITEM_ROUTE316_EXP_CANDY_S                              0x352 // Orchid: item ball (was FLAG_HIDE_MAGMA_HIDEOUT_4F_GROUDON_ASLEEP)
#define FLAG_HIDE_ROUTE_119_RIVAL                                   0x353
#define FLAG_ITEM_ROUTE316_MUSCLE_BAND                              0x354 // Orchid: item ball (was FLAG_HIDE_LILYCOVE_CITY_AQUA_GRUNTS)
#define FLAG_HIDE_MAGMA_HIDEOUT_4F_GROUDON                          0x355
#define FLAG_HIDE_SOOTOPOLIS_CITY_RESIDENTS                         0x356
#define FLAG_HIDE_SKY_PILLAR_WALLACE                                0x357
#define FLAG_HIDE_MT_PYRE_SUMMIT_MAXIE                              0x358
#define FLAG_ITEM_ROUTE316_TM_BULK_UP                               0x359 // Orchid: item ball (was FLAG_HIDE_MAGMA_HIDEOUT_GRUNTS)
#define FLAG_HIDE_VICTORY_ROAD_ENTRANCE_WALLY                       0x35A
#define FLAG_HIDE_SEAFLOOR_CAVERN_ROOM_9_KYOGRE                     0x35B
#define FLAG_HIDE_SLATEPORT_CITY_HARBOR_SS_TIDAL                    0x35C
#define FLAG_HIDE_LILYCOVE_HARBOR_SSTIDAL                           0x35D
#define FLAG_HIDE_MOSSDEEP_CITY_SPACE_CENTER_2F_TEAM_MAGMA          0x35E
#define FLAG_HIDE_MOSSDEEP_CITY_SPACE_CENTER_2F_STEVEN              0x35F
#define FLAG_HIDE_BATTLE_TOWER_MULTI_BATTLE_PARTNER_ALT_1           0x360
#define FLAG_HIDE_BATTLE_TOWER_MULTI_BATTLE_PARTNER_ALT_2           0x361
#define FLAG_HIDE_PETALBURG_GYM_WALLY                               0x362
#define FLAG_UNKNOWN_0x363                                          0x363 // Set, however has no purpose.
#define FLAG_HIDE_TOSA_PORT_FAT_MAN                           0x364
#define FLAG_HIDE_SLATEPORT_CITY_STERNS_SHIPYARD_MR_BRINEY          0x365
#define FLAG_HIDE_LANETTES_HOUSE_LANETTE                            0x366
#define FLAG_ITEM_ROUTE307_ETHER                                    0x367 // Orchid: item ball (was FLAG_HIDE_FALLARBOR_POKEMON_CENTER_LANETTE)
#define FLAG_HIDE_TRICK_HOUSE_ENTRANCE_MAN                          0x368
#define FLAG_ITEM_ROUTE307_REVIVE                                   0x369 // Orchid: item ball (was FLAG_HIDE_LILYCOVE_CONTEST_HALL_BLEND_MASTER_REPLACEMENT)
#define FLAG_HIDE_DESERT_UNDERPASS_FOSSIL                           0x36A
#define FLAG_HIDE_ROUTE_111_PLAYER_DESCENT                          0x36B
#define FLAG_HIDE_ROUTE_111_DESERT_FOSSIL                           0x36C
#define FLAG_HIDE_MT_CHIMNEY_TRAINERS                               0x36D
#define FLAG_HIDE_RUSTURF_TUNNEL_AQUA_GRUNT                         0x36E
#define FLAG_HIDE_RUSTURF_TUNNEL_BRINEY                             0x36F
#define FLAG_HIDE_RUSTURF_TUNNEL_PEEKO                              0x370
#define FLAG_HIDE_BRINEYS_HOUSE_PEEKO                               0x371
#define FLAG_ITEM_ROUTE307_SUPER_POTION                             0x372 // Orchid: item ball (was FLAG_HIDE_SLATEPORT_CITY_TEAM_AQUA)
#define FLAG_ITEM_ROUTE307_NEST_BALL                                0x373 // Orchid: item ball (was FLAG_HIDE_SLATEPORT_CITY_OCEANIC_MUSEUM_AQUA_GRUNTS)
#define FLAG_HIDE_SLATEPORT_CITY_OCEANIC_MUSEUM_2F_AQUA_GRUNT_1     0x374
#define FLAG_HIDE_SLATEPORT_CITY_OCEANIC_MUSEUM_2F_AQUA_GRUNT_2     0x375
#define FLAG_HIDE_SLATEPORT_CITY_OCEANIC_MUSEUM_2F_ARCHIE           0x376
#define FLAG_ITEM_ROUTE307_MOOMOO_MILK                              0x377 // Orchid: item ball (was FLAG_HIDE_SLATEPORT_CITY_OCEANIC_MUSEUM_2F_CAPTAIN_STERN)
#define FLAG_HIDE_BATTLE_TOWER_OPPONENT                             0x378
#define FLAG_HIDE_TOSA_PORT_BIRCHS_LAB_RIVAL                  0x379
#define FLAG_ITEM_ROUTE307_HONEY                                    0x37A // Orchid: item ball (was FLAG_HIDE_ROUTE_119_TEAM_AQUA)
#define FLAG_HIDE_ROUTE_116_MR_BRINEY                               0x37B
#define FLAG_HIDE_WEATHER_INSTITUTE_1F_WORKERS                      0x37C
#define FLAG_ITEM_ROUTE307_SUN_STONE                                0x37D // Orchid: item ball (was FLAG_HIDE_WEATHER_INSTITUTE_2F_WORKERS)
#define FLAG_ITEM_ROUTE307_ROSE_INCENSE                             0x37E // Orchid: item ball (was FLAG_HIDE_ROUTE_116_WANDAS_BOYFRIEND)
#define FLAG_HIDE_LILYCOVE_CONTEST_HALL_CONTEST_ATTENDANT_2         0x37F
#define FLAG_HIDE_TOSA_PORT_BIRCHS_LAB_UNKNOWN_0x380          0x380
#define FLAG_HIDE_SOUTH_TOSA_RESERVE_BIRCH                                   0x381
#define FLAG_HIDE_ROUTE_103_BIRCH                                   0x382
#define FLAG_ITEM_FABER_TOWN_NUGGET                                 0x383 // Orchid: item ball (was FLAG_HIDE_TRICK_HOUSE_END_MAN)
#define FLAG_ITEM_ROUTE308_SOFT_SAND                                0x384 // Orchid: item ball (was FLAG_HIDE_ROUTE_110_TEAM_AQUA)
#define FLAG_HIDE_ROUTE_118_GABBY_AND_TY_2                          0x385
#define FLAG_HIDE_ROUTE_120_GABBY_AND_TY_2                          0x386
#define FLAG_HIDE_ROUTE_111_GABBY_AND_TY_3                          0x387
#define FLAG_HIDE_ROUTE_118_GABBY_AND_TY_3                          0x388
#define FLAG_ITEM_ROUTE308_BIG_MUSHROOM                             0x389 // Orchid: item ball (was FLAG_HIDE_SLATEPORT_CITY_HARBOR_PATRONS)
#define FLAG_HIDE_ROUTE_104_WHITE_HERB_FLORIST                      0x38A
#define FLAG_ITEM_ROUTE308_SUPER_POTION                             0x38B // Orchid: item ball (was FLAG_HIDE_FALLARBOR_AZURILL)
#define FLAG_ITEM_ROUTE308_MIRACLE_SEED                             0x38C // Orchid: item ball (was FLAG_HIDE_LILYCOVE_HARBOR_FERRY_ATTENDANT)
#define FLAG_HIDE_LILYCOVE_HARBOR_FERRY_SAILOR                      0x38D
#define FLAG_HIDE_SOUTHERN_ISLAND_EON_STONE                         0x38E
#define FLAG_HIDE_SOUTHERN_ISLAND_UNCHOSEN_EON_DUO_MON              0x38F
#define FLAG_HIDE_MAUVILLE_CITY_WATTSON                             0x390
#define FLAG_ITEM_ROUTE308_ETHER                                    0x391 // Orchid: item ball (was FLAG_HIDE_MAUVILLE_GYM_WATTSON)
#define FLAG_ITEM_ROUTE309_SUPER_POTION                             0x392 // Orchid: item ball (was FLAG_HIDE_ROUTE_121_TEAM_AQUA_GRUNTS)
#define FLAG_UNKNOWN_0x393                                          0x393 // Set, however has no purpose.
#define FLAG_ITEM_ROUTE309_SCOPE_LENS                               0x394 // Orchid: item ball (was FLAG_HIDE_MT_PYRE_SUMMIT_ARCHIE)
#define FLAG_ITEM_ROUTE309_SILK_SCARF                               0x395 // Orchid: item ball (was FLAG_HIDE_MT_PYRE_SUMMIT_TEAM_AQUA)
#define FLAG_HIDE_BATTLE_TOWER_REPORTER                             0x396
#define FLAG_ITEM_ROUTE309_REVIVE                                   0x397 // Orchid: item ball (was FLAG_HIDE_ROUTE_110_RIVAL)
#define FLAG_HIDE_CHAMPIONS_ROOM_RIVAL                              0x398
#define FLAG_HIDE_CHAMPIONS_ROOM_BIRCH                              0x399
#define FLAG_HIDE_ROUTE_110_RIVAL_ON_BIKE                           0x39A
#define FLAG_HIDE_ROUTE_119_RIVAL_ON_BIKE                           0x39B
#define FLAG_HIDE_MANOR_HALL_GUEST                                  0x39C // Abandoned House: seen once, never again (was FLAG_HIDE_AQUA_HIDEOUT_GRUNTS)
#define FLAG_HIDE_LILYCOVE_MOTEL_GAME_DESIGNERS                     0x39D
#define FLAG_HIDE_MANOR_DRAWING_ROOM_MAN                            0x39E // Abandoned House: seen once, never again (was FLAG_HIDE_MT_CHIMNEY_TEAM_AQUA)
#define FLAG_HIDE_MANOR_DINERS                                      0x39F // Abandoned House: seen once, never again (was FLAG_HIDE_MT_CHIMNEY_TEAM_MAGMA)
#define FLAG_HIDE_FALLARBOR_HOUSE_PROF_COZMO                        0x3A0
#define FLAG_HIDE_LAVARIDGE_TOWN_RIVAL                              0x3A1
#define FLAG_HIDE_LAVARIDGE_TOWN_RIVAL_ON_BIKE                      0x3A2
#define FLAG_HIDE_RUSTURF_TUNNEL_ROCK_1                             0x3A3
#define FLAG_HIDE_RUSTURF_TUNNEL_ROCK_2                             0x3A4
#define FLAG_HIDE_MANOR_GALLERY_WOMAN                               0x3A5 // Abandoned House: seen once, never again (was FLAG_HIDE_FORTREE_CITY_HOUSE_4_WINGULL)
#define FLAG_HIDE_MOSSDEEP_CITY_HOUSE_2_WINGULL                     0x3A6
#define FLAG_HIDE_REGIROCK                                          0x3A7
#define FLAG_HIDE_REGICE                                            0x3A8
#define FLAG_HIDE_REGISTEEL                                         0x3A9
#define FLAG_HIDE_METEOR_FALLS_TEAM_AQUA                            0x3AA
#define FLAG_HIDE_MANOR_BEDROOM_PAIR                                0x3AB // Abandoned House: seen once, never again (was FLAG_HIDE_METEOR_FALLS_TEAM_MAGMA)
#define FLAG_HIDE_DEWFORD_HALL_SLUDGE_BOMB_MAN                      0x3AC
#define FLAG_HIDE_MANOR_NURSERY_GIRL                                0x3AD // Abandoned House: seen once, never again (was FLAG_HIDE_SEAFLOOR_CAVERN_ENTRANCE_AQUA_GRUNT)
#define FLAG_HIDE_MANOR_LOCKED_ROOM_FIGURE                          0x3AE // Abandoned House: seen once, never again (was FLAG_HIDE_METEOR_FALLS_1F_1R_COZMO)
#define FLAG_ITEM_ROUTE305_FULL_HEAL                                0x3AF // Orchid: item ball (was FLAG_HIDE_AQUA_HIDEOUT_B2F_SUBMARINE_SHADOW)
#define FLAG_HIDE_ROUTE_128_ARCHIE                                  0x3B0
#define FLAG_HIDE_ROUTE_128_MAXIE                                   0x3B1
#define FLAG_ITEM_ROUTE305_RARE_CANDY                               0x3B2 // Orchid: item ball (was FLAG_HIDE_SEAFLOOR_CAVERN_AQUA_GRUNTS)
#define FLAG_HIDE_ROUTE_116_DEVON_EMPLOYEE                          0x3B3
#define FLAG_HIDE_SLATEPORT_CITY_TM_SALESMAN                        0x3B4
#define FLAG_ITEM_ROUTE306_BIG_PEARL                                0x3B5 // Orchid: item ball (was FLAG_HIDE_RUSTBORO_CITY_DEVON_CORP_3F_EMPLOYEE)
#define FLAG_HIDE_SS_TIDAL_CORRIDOR_MR_BRINEY                       0x3B6
#define FLAG_ITEM_ROUTE306_MAX_REPEL                                0x3B7 // Orchid: item ball (was FLAG_HIDE_SS_TIDAL_ROOMS_SNATCH_GIVER)
#define FLAG_UNOWN_CALL                                             0x3B8 // Orchid G13: the Tanoby research team rang and the call cut off (was FLAG_RECEIVED_SHOAL_SALT_1)
#define FLAG_UNOWN_CYNTHIA_JOINED                                   0x3B9 // Orchid G13: Cynthia left the Battle Cafe for Tanoby Ruins (was FLAG_RECEIVED_SHOAL_SALT_2)
#define FLAG_UNOWN_MONEAN_AWAKE                                     0x3BA // Orchid G13: Monean Chamber has woken (A and ?) (was FLAG_RECEIVED_SHOAL_SALT_3)
#define FLAG_UNOWN_LIPTOO_AWAKE                                     0x3BB // Orchid G13: Liptoo Chamber has woken (CDHOU) (was FLAG_RECEIVED_SHOAL_SALT_4)
#define FLAG_UNOWN_WEEPTH_AWAKE                                     0x3BC // Orchid G13: Weepth Chamber has woken (NSEI) (was FLAG_RECEIVED_SHOAL_SHELL_1)
#define FLAG_UNOWN_DILFORD_AWAKE                                    0x3BD // Orchid G13: Dilford Chamber has woken (PLJRQ) (was FLAG_RECEIVED_SHOAL_SHELL_2)
#define FLAG_UNOWN_SCUFIB_AWAKE                                     0x3BE // Orchid G13: Scufib Chamber has woken (YTGFK) (was FLAG_RECEIVED_SHOAL_SHELL_3)
#define FLAG_UNOWN_RIXY_AWAKE                                       0x3BF // Orchid G13: Rixy Chamber has woken (VWXMB) (was FLAG_RECEIVED_SHOAL_SHELL_4)
#define FLAG_ITEM_DAMP_PATH_BLACK_SLUDGE                            0x3C0 // Orchid: item ball (was FLAG_HIDE_ROUTE_111_SECRET_POWER_MAN)
#define FLAG_HIDE_SLATEPORT_MUSEUM_POPULATION                       0x3C1
#define FLAG_ITEM_DAMP_PATH_NUGGET                                  0x3C2 // Orchid: item ball (was FLAG_HIDE_LILYCOVE_DEPARTMENT_STORE_ROOFTOP_SALE_WOMAN)
#define FLAG_ITEM_DAMP_PATH_SUPER_POTION                            0x3C3 // Orchid: item ball (was FLAG_HIDE_MIRAGE_TOWER_ROOT_FOSSIL)
#define FLAG_ITEM_SOUTH_TOSA_RESERVE2_PP_UP                         0x3C4 // Orchid: item ball (was FLAG_HIDE_MIRAGE_TOWER_CLAW_FOSSIL)
#define FLAG_ITEM_NORTH_TOSA_RESERVE_RARE_CANDY                     0x3C5 // Orchid: item ball (was FLAG_HIDE_SLATEPORT_CITY_OCEANIC_MUSEUM_FAMILIAR_AQUA_GRUNT)
#define FLAG_ITEM_SOUTH_TOSA_RESERVE3_SCOPE_LENS                    0x3C6 // Orchid: item ball (was FLAG_HIDE_ROUTE_118_STEVEN)
#define FLAG_HIDE_MOSSDEEP_CITY_STEVENS_HOUSE_STEVEN                0x3C7
#define FLAG_HIDE_MOSSDEEP_CITY_STEVENS_HOUSE_BELDUM_POKEBALL       0x3C8
#define FLAG_ITEM_EAST_TOSA_RESERVE3_ABILITY_CAPSULE                0x3C9 // Orchid: item ball (was FLAG_HIDE_FORTREE_CITY_KECLEON)
#define FLAG_ITEM_EAST_TOSA_RESERVE_WIDE_LENS                       0x3CA // Orchid: item ball (was FLAG_HIDE_ROUTE_120_KECLEON_BRIDGE)
#define FLAG_HIDE_LILYCOVE_CITY_RIVAL                               0x3CB
#define FLAG_HIDE_ROUTE_120_STEVEN                                  0x3CC // FREE
#define FLAG_HIDE_SOOTOPOLIS_CITY_STEVEN                            0x3CD
#define FLAG_HIDE_NEW_MAUVILLE_VOLTORB_1                            0x3CE // FREE
#define FLAG_HIDE_NEW_MAUVILLE_VOLTORB_2                            0x3CF // FREE
#define FLAG_HIDE_NEW_MAUVILLE_VOLTORB_3                            0x3D0 // FREE
#define FLAG_HIDE_AQUA_HIDEOUT_B1F_ELECTRODE_1                      0x3D1 // FREE
#define FLAG_HIDE_AQUA_HIDEOUT_B1F_ELECTRODE_2                      0x3D2 // FREE
#define FLAG_HIDE_OLDALE_TOWN_RIVAL                                 0x3D3 // UNUSED
#define FLAG_HIDE_UNDERWATER_SEA_FLOOR_CAVERN_STOLEN_SUBMARINE      0x3D4 // FREE
#define FLAG_HIDE_ROUTE_120_KECLEON_BRIDGE_SHADOW                   0x3D5 // FREE
#define FLAG_HIDE_ROUTE_120_KECLEON_1                               0x3D6 // FREE
#define FLAG_HIDE_RUSTURF_TUNNEL_WANDA                              0x3D7
#define FLAG_HIDE_VERDANTURF_TOWN_WANDAS_HOUSE_WANDA                0x3D8
#define FLAG_HIDE_ROUTE_120_KECLEON_2                               0x3D9 // FREE
#define FLAG_ITEM_ROUTE305_MAX_REVIVE                               0x3DA // Orchid: item ball (was FLAG_HIDE_ROUTE_120_KECLEON_3)
#define FLAG_ITEM_ROUTE305_PP_UP                                    0x3DB // Orchid: item ball (was FLAG_HIDE_ROUTE_120_KECLEON_4)
#define FLAG_ITEM_ROUTE305_RAZOR_CLAW                               0x3DC // Orchid: item ball (was FLAG_HIDE_ROUTE_120_KECLEON_5)
#define FLAG_ITEM_ROUTE310_ULTRA_BALL                               0x3DD // Orchid: item ball (was FLAG_HIDE_ROUTE_119_KECLEON_1)
#define FLAG_ITEM_ROUTE310_RARE_CANDY                               0x3DE // Orchid: item ball (was FLAG_HIDE_ROUTE_119_KECLEON_2)
#define FLAG_HIDE_SOUTH_TOSA_RESERVE_BOY                                     0x3DF
#define FLAG_HIDE_WEATHER_INSTITUTE_2F_AQUA_GRUNT_M                 0x3E0
#define FLAG_ITEM_ROUTE310_HYPER_POTION                             0x3E1 // Orchid: item ball (was FLAG_HIDE_LILYCOVE_POKEMON_CENTER_CONTEST_LADY_MON)
#define FLAG_HIDE_MT_CHIMNEY_LAVA_COOKIE_LADY                       0x3E2
#define FLAG_HIDE_PETALBURG_CITY_SCOTT                              0x3E3
#define FLAG_HIDE_SOOTOPOLIS_CITY_RAYQUAZA                          0x3E4
#define FLAG_HIDE_SOOTOPOLIS_CITY_KYOGRE                            0x3E5
#define FLAG_HIDE_SOOTOPOLIS_CITY_GROUDON                           0x3E6
#define FLAG_ITEM_ROUTE310_QUICK_CLAW                               0x3E7 // Orchid: item ball (was FLAG_HIDE_RUSTBORO_CITY_POKEMON_SCHOOL_SCOTT)

// Item Ball Flags
#define FLAG_ITEM_SOUTH_TOSA_RESERVE_POTION                         0x3E8 // South Tosa Reserve item ball (west bank)
#define FLAG_ITEM_SEVII_FIVE_ISLAND_MEADOW_MAX_POTION               0x3E9 // Sevii (was FLAG_ITEM_ROUTE_116_X_SPECIAL)
#define FLAG_ITEM_SEVII_FIVE_ISLAND_MEADOW_PP_UP                    0x3EA // Sevii (was FLAG_ITEM_ROUTE_104_PP_UP)
#define FLAG_ITEM_SEVII_FIVE_ISLAND_MEMORIAL_PILLAR_METAL_COAT      0x3EB // Sevii (was FLAG_ITEM_ROUTE_105_IRON)
#define FLAG_ITEM_SEVII_FIVE_ISLAND_ROCKET_WAREHOUSE_BIG_PEARL      0x3EC // Sevii (was FLAG_ITEM_ROUTE_106_PROTEIN)
#define FLAG_ITEM_SEVII_FIVE_ISLAND_ROCKET_WAREHOUSE_TM36           0x3ED // Sevii (was FLAG_ITEM_ROUTE_109_PP_UP)
#define FLAG_ITEM_SEVII_FIVE_ISLAND_ROCKET_WAREHOUSE_PEARL          0x3EE // Sevii (was FLAG_ITEM_ROUTE_110_RARE_CANDY)
#define FLAG_ITEM_SEVII_FIVE_ISLAND_ROCKET_WAREHOUSE_UPGRADE        0x3EF // Sevii (was FLAG_ITEM_ROUTE_110_DIRE_HIT)
#define FLAG_ITEM_SEVII_FOUR_ISLAND_STAR_PIECE                      0x3F0 // Sevii (was FLAG_ITEM_ROUTE_111_TM_SANDSTORM)
#define FLAG_ITEM_SEVII_FOUR_ISLAND_STARDUST                        0x3F1 // Sevii (was FLAG_ITEM_ROUTE_111_STARDUST)
#define FLAG_ITEM_SEVII_FOUR_ISLAND_ICEFALL_CAVE_1F_ICE_STONE       0x3F2 // Sevii (was FLAG_ITEM_ROUTE_111_HP_UP)
#define FLAG_ITEM_SEVII_FOUR_ISLAND_ICEFALL_CAVE_B1F_NEVER_MELT_ICE 0x3F3 // Sevii (was FLAG_ITEM_ROUTE_112_NUGGET)
#define FLAG_ITEM_SEVII_MT_EMBER_EXTERIOR_ULTRA_BALL                0x3F4 // Sevii (was FLAG_ITEM_ROUTE_113_MAX_ETHER)
#define FLAG_ITEM_SEVII_MT_EMBER_EXTERIOR_FIRE_STONE                0x3F5 // Sevii (was FLAG_ITEM_ROUTE_113_SUPER_REPEL)
#define FLAG_ITEM_SEVII_MT_EMBER_EXTERIOR_DIRE_HIT                  0x3F6 // Sevii (was FLAG_ITEM_ROUTE_114_RARE_CANDY)
#define FLAG_ITEM_SEVII_ONE_ISLAND_KINDLE_ROAD_CARBOS               0x3F7 // Sevii (was FLAG_ITEM_ROUTE_114_PROTEIN)
#define FLAG_ITEM_SOUTH_TOSA_RESERVE_SUPER_POTION                   0x3F8 // South Tosa Reserve item ball (river pocket, needs Surf)
#define FLAG_ITEM_SEVII_SEVEN_ISLAND_SEVAULT_CANYON_KINGS_ROCK      0x3F9 // Sevii (was FLAG_ITEM_ROUTE_115_TM_FOCUS_PUNCH)
#define FLAG_ITEM_SEVII_SEVEN_ISLAND_SEVAULT_CANYON_NUGGET          0x3FA // Sevii (was FLAG_ITEM_ROUTE_115_IRON)
#define FLAG_ITEM_SEVII_ONE_ISLAND_KINDLE_ROAD_ETHER                0x3FB // Sevii (was FLAG_ITEM_ROUTE_116_ETHER)
#define FLAG_ITEM_SEVII_SEVEN_ISLAND_SEVAULT_CANYON_HOUSE_LUCKY_PUNCH 0x3FC // Sevii (was FLAG_ITEM_ROUTE_116_REPEL)
#define FLAG_ITEM_SEVII_SEA_ROUTE_A_PEARL                           0x3FD // Sevii (was FLAG_ITEM_ROUTE_116_HP_UP)
#define FLAG_ITEM_SEVII_SEA_ROUTE_B_STAR_PIECE                      0x3FE // Sevii (was FLAG_ITEM_ROUTE_117_GREAT_BALL)
#define FLAG_ITEM_SOUTH_TOSA_RESERVE_REVIVE                         0x3FF // South Tosa Reserve item ball (east bank, needs Surf)
#define FLAG_ITEM_HOLON_FOREST_RARE_CANDY                           0x400 // Orchid G15: item ball (was FLAG_ITEM_ROUTE_119_SUPER_REPEL)
#define FLAG_ITEM_HOLON_FOREST_LEAF_STONE                           0x401 // Orchid G15: item ball (was FLAG_ITEM_ROUTE_119_ZINC)
#define FLAG_ITEM_HOLON_FOREST_PP_MAX                               0x402 // Orchid G15: item ball (was FLAG_ITEM_ROUTE_119_ELIXIR_1)
#define FLAG_ITEM_HOLON_FOREST_NEVER_MELT_ICE                       0x403 // Orchid G15: item ball (was FLAG_ITEM_ROUTE_119_LEAF_STONE)
#define FLAG_ITEM_HOLON_FOREST_FULL_RESTORE                         0x404 // Orchid G15: item ball (was FLAG_ITEM_ROUTE_119_RARE_CANDY)
#define FLAG_ITEM_HOLON_FOREST_BIG_ROOT                             0x405 // Orchid G15: item ball (was FLAG_ITEM_ROUTE_119_HYPER_POTION_1)
#define FLAG_ITEM_HOLON_FOREST_MYSTIC_WATER                         0x406 // Orchid G15: item ball (was FLAG_ITEM_ROUTE_120_NUGGET)
#define FLAG_ITEM_HOLON_FOREST_STAR_PIECE                           0x407 // Orchid G15: item ball (was FLAG_ITEM_ROUTE_120_FULL_HEAL)
#define FLAG_ITEM_ASHFALL_CAVE_FIRE_STONE                           0x408 // Orchid G15: item ball (was FLAG_ITEM_ROUTE_123_CALCIUM)
#define FLAG_ITEM_SEVII_SEA_ROUTE_C_BIG_PEARL                       0x409 // Sevii (was FLAG_ITEM_ROUTE_123_RARE_CANDY)
#define FLAG_ITEM_ASHFALL_CAVE_MAX_ELIXIR                           0x40A // Orchid G15: item ball (was FLAG_ITEM_ROUTE_127_ZINC)
#define FLAG_ITEM_ASHFALL_CAVE_OLD_AMBER                            0x40B // Orchid G15: item ball (was FLAG_ITEM_ROUTE_127_CARBOS)
#define FLAG_ITEM_MT_DRAKE_B1F_MAGMA_STONE                          0x40C // Orchid G15: item ball (was FLAG_ITEM_ROUTE_132_RARE_CANDY)
#define FLAG_ITEM_GALANGAL_FOREST_BIG_ROOT   0x40D // Galangal Forest (was FLAG_ITEM_ROUTE_133_BIG_PEARL)
#define FLAG_ITEM_GALANGAL_FOREST_REVIVAL_HERB_1 0x40E // Galangal Forest (was FLAG_ITEM_ROUTE_133_STAR_PIECE)
#define FLAG_ITEM_SEVII_SIX_ISLAND_RUIN_VALLEY_HP_UP                0x40F // Sevii (was FLAG_ITEM_PETALBURG_CITY_MAX_REVIVE)
#define FLAG_ITEM_SEVII_SIX_ISLAND_RUIN_VALLEY_FULL_RESTORE         0x410 // Sevii (was FLAG_ITEM_PETALBURG_CITY_ETHER)
#define FLAG_ITEM_SEVII_SIX_ISLAND_RUIN_VALLEY_SUN_STONE            0x411 // Sevii (was FLAG_ITEM_RUSTBORO_CITY_X_DEFEND)
#define FLAG_ITEM_SEVII_ONE_ISLAND_KINDLE_ROAD_MAX_REPEL            0x412 // Sevii (was FLAG_ITEM_LILYCOVE_CITY_MAX_REPEL)
#define FLAG_ITEM_SEVII_SIX_ISLAND_WATER_PATH_DRAGON_SCALE          0x413 // Sevii (was FLAG_ITEM_MOSSDEEP_CITY_NET_BALL)
#define FLAG_ITEM_SEVII_THREE_ISLAND_ZINC                           0x414 // Sevii (was FLAG_ITEM_METEOR_FALLS_1F_1R_TM_IRON_TAIL)
#define FLAG_ITEM_SEVII_THREE_ISLAND_BERRY_FOREST_FULL_HEAL         0x415 // Sevii (was FLAG_ITEM_METEOR_FALLS_1F_1R_FULL_HEAL)
#define FLAG_ITEM_SEVII_THREE_ISLAND_BERRY_FOREST_MAX_ELIXIR        0x416 // Sevii (was FLAG_ITEM_METEOR_FALLS_1F_1R_MOON_STONE)
#define FLAG_ITEM_CHALLENGERS_TRAIL_3F_MAX_REVIVE 0x417 // Challenger's Trail 3F (was FLAG_ITEM_METEOR_FALLS_1F_1R_PP_UP)
#define FLAG_ITEM_CHALLENGERS_TRAIL_3F_RARE_CANDY 0x418 // Challenger's Trail 3F (was FLAG_ITEM_RUSTURF_TUNNEL_POKE_BALL)
#define FLAG_ITEM_SEVII_THREE_ISLAND_BERRY_FOREST_MAX_ETHER         0x419 // Sevii (was FLAG_ITEM_RUSTURF_TUNNEL_MAX_ETHER)
#define FLAG_ITEM_MT_BATOK_1F_POTION                                0x41A // MtBatok_1F item ball (was FLAG_ITEM_GRANITE_CAVE_1F_ESCAPE_ROPE)
#define FLAG_ITEM_MT_BATOK_1F_GREAT_BALL                            0x41B // MtBatok_1F item ball (was FLAG_ITEM_GRANITE_CAVE_B1F_POKE_BALL)
#define FLAG_ITEM_MT_BATOK_1F_ESCAPE_ROPE                           0x41C // MtBatok_1F item ball (was FLAG_ITEM_MT_PYRE_5F_LAX_INCENSE)
#define FLAG_ITEM_MT_BATOK_1F_HARD_STONE                            0x41D // MtBatok_1F item ball (was FLAG_ITEM_GRANITE_CAVE_B2F_REPEL)
#define FLAG_HIDDEN_ITEM_MT_BATOK_1F_STARDUST                       0x41E // MtBatok_1F hidden item (was FLAG_ITEM_GRANITE_CAVE_B2F_RARE_CANDY)
#define FLAG_ITEM_MT_BATOK_2F_SUPER_POTION                          0x41F // MtBatok_2F item ball (was FLAG_ITEM_PETALBURG_WOODS_X_ATTACK)
#define FLAG_ITEM_MT_BATOK_2F_REPEL                                 0x420 // MtBatok_2F item ball (was FLAG_ITEM_PETALBURG_WOODS_GREAT_BALL)
#define FLAG_ITEM_MT_BATOK_2F_X_ATTACK                              0x421 // MtBatok_2F item ball (was FLAG_ITEM_ROUTE_104_POKE_BALL)
#define FLAG_ITEM_MT_BATOK_2F_EVERSTONE                             0x422 // MtBatok_2F item ball (was FLAG_ITEM_PETALBURG_WOODS_ETHER)
#define FLAG_HIDDEN_ITEM_MT_BATOK_2F_SOFT_SAND                      0x423 // MtBatok_2F hidden item (was FLAG_ITEM_MAGMA_HIDEOUT_3F_3R_ECAPE_ROPE)
#define FLAG_ITEM_MT_BATOK_3F_FULL_HEAL                             0x424 // MtBatok_3F item ball (was FLAG_ITEM_TRICK_HOUSE_PUZZLE_1_ORANGE_MAIL)
#define FLAG_ITEM_MT_BATOK_3F_SUPER_REPEL                           0x425 // MtBatok_3F item ball (was FLAG_ITEM_TRICK_HOUSE_PUZZLE_2_HARBOR_MAIL)
#define FLAG_ITEM_MT_BATOK_3F_MOON_STONE                            0x426 // MtBatok_3F item ball (was FLAG_ITEM_TRICK_HOUSE_PUZZLE_2_WAVE_MAIL)
#define FLAG_HIDDEN_ITEM_MT_BATOK_3F_ETHER                          0x427 // MtBatok_3F hidden item (was FLAG_ITEM_TRICK_HOUSE_PUZZLE_3_SHADOW_MAIL)
#define FLAG_ITEM_MT_BATOK_EAST_1F_ULTRA_BALL                       0x428 // MtBatok_East_1F item ball (was FLAG_ITEM_TRICK_HOUSE_PUZZLE_3_WOOD_MAIL)
#define FLAG_ITEM_MT_BATOK_EAST_1F_HYPER_POTION                     0x429 // MtBatok_East_1F item ball (was FLAG_ITEM_TRICK_HOUSE_PUZZLE_4_MECH_MAIL)
#define FLAG_ITEM_MT_BATOK_EAST_1F_PROTEIN                          0x42A // MtBatok_East_1F item ball (was FLAG_ITEM_ROUTE_124_YELLOW_SHARD)
#define FLAG_HIDDEN_ITEM_MT_BATOK_EAST_1F_NUGGET                    0x42B // MtBatok_East_1F hidden item (was FLAG_ITEM_TRICK_HOUSE_PUZZLE_6_GLITTER_MAIL)
#define FLAG_ITEM_MT_BATOK_EAST_2F_REVIVE                           0x42C // MtBatok_East_2F item ball (was FLAG_ITEM_TRICK_HOUSE_PUZZLE_7_TROPIC_MAIL)
#define FLAG_ITEM_MT_BATOK_EAST_2F_MAX_REPEL                        0x42D // MtBatok_East_2F item ball (was FLAG_ITEM_TRICK_HOUSE_PUZZLE_8_BEAD_MAIL)
#define FLAG_ITEM_MT_BATOK_EAST_2F_IRON                             0x42E // MtBatok_East_2F item ball (was FLAG_ITEM_JAGGED_PASS_BURN_HEAL)
#define FLAG_ITEM_SEVII_SEVEN_ISLAND_SEVAULT_CANYON_MAX_ELIXIR      0x42F // Sevii (was FLAG_ITEM_AQUA_HIDEOUT_B1F_MAX_ELIXIR)
#define FLAG_HIDDEN_ITEM_MT_BATOK_EAST_2F_STAR_PIECE                0x430 // MtBatok_East_2F hidden item (was FLAG_ITEM_AQUA_HIDEOUT_B2F_NEST_BALL)
#define FLAG_ITEM_MT_BATOK_EAST_3F_ULTRA_BALL                       0x431 // MtBatok_East_3F item ball (was FLAG_ITEM_MT_PYRE_EXTERIOR_MAX_POTION)
#define FLAG_ITEM_MT_BATOK_EAST_3F_DAWN_STONE                       0x432 // MtBatok_East_3F item ball (was FLAG_ITEM_MT_PYRE_EXTERIOR_TM_SKILL_SWAP)
#define FLAG_ITEM_SEVII_FOUR_ISLAND_ICEFALL_CAVE_1F_ULTRA_BALL      0x433 // Sevii (was FLAG_ITEM_NEW_MAUVILLE_ULTRA_BALL)
#define FLAG_ITEM_MT_BATOK_EAST_3F_CARBOS                           0x434 // MtBatok_East_3F item ball (was FLAG_ITEM_NEW_MAUVILLE_ESCAPE_ROPE)
#define FLAG_ITEM_MT_BATOK_EAST_3F_PP_UP                            0x435 // MtBatok_East_3F item ball (was FLAG_ITEM_ABANDONED_SHIP_HIDDEN_FLOOR_ROOM_6_LUXURY_BALL)
#define FLAG_ITEM_MT_BATOK_EAST_3F_REVIVE                           0x436 // MtBatok_East_3F item ball (was FLAG_ITEM_ABANDONED_SHIP_HIDDEN_FLOOR_ROOM_2_SCANNER)
#define FLAG_HIDDEN_ITEM_MT_BATOK_EAST_3F_RARE_CANDY                0x437 // MtBatok_East_3F hidden item (was FLAG_ITEM_SCORCHED_SLAB_TM_SUNNY_DAY)
#define FLAG_ITEM_MT_BATOK_LOWER_FACE_MAX_REPEL                     0x438 // MtBatok_LowerFace item ball (was FLAG_ITEM_METEOR_FALLS_B1F_2R_TM_DRAGON_CLAW)
#define FLAG_ITEM_MT_BATOK_LOWER_FACE_SHARP_BEAK                    0x439 // MtBatok_LowerFace item ball (was FLAG_ITEM_SHOAL_CAVE_ENTRANCE_BIG_PEARL)
#define FLAG_ITEM_MT_BATOK_LOWER_FACE_HP_UP                         0x43A // MtBatok_LowerFace item ball (was FLAG_ITEM_SHOAL_CAVE_INNER_ROOM_RARE_CANDY)
#define FLAG_ITEM_MT_BATOK_EAST_4F_FIRE_STONE                       0x43B // MtBatok_East_4F item ball (was FLAG_ITEM_SHOAL_CAVE_STAIRS_ROOM_ICE_HEAL)
#define FLAG_ITEM_SEVII_SIX_ISLAND_WATER_PATH_ELIXIR                0x43C // Sevii (was FLAG_ITEM_VICTORY_ROAD_1F_MAX_ELIXIR)
#define FLAG_ITEM_MT_BATOK_EAST_4F_MAX_POTION                       0x43D // MtBatok_East_4F item ball (was FLAG_ITEM_VICTORY_ROAD_1F_PP_UP)
#define FLAG_ITEM_SEVII_SEA_ROUTE_A_BIG_PEARL                       0x43E // Sevii (was FLAG_ITEM_VICTORY_ROAD_B1F_TM_PSYCHIC)
#define FLAG_ITEM_SEVII_FOUR_ISLAND_ICEFALL_CAVE_B1F_FULL_RESTORE   0x43F // Sevii (was FLAG_ITEM_VICTORY_ROAD_B1F_FULL_RESTORE)
#define FLAG_ITEM_SEVII_SEA_ROUTE_A_MIRACLE_SEED                    0x440 // Sevii (was FLAG_ITEM_VICTORY_ROAD_B2F_FULL_HEAL)
#define FLAG_ITEM_SEVII_SEA_ROUTE_B_HARD_STONE                      0x441 // Sevii (was FLAG_ITEM_MT_PYRE_6F_TM_SHADOW_BALL)
#define FLAG_ITEM_SEVII_SEA_ROUTE_B_MAX_REVIVE                      0x442 // Sevii (was FLAG_ITEM_SEAFLOOR_CAVERN_ROOM_9_TM_EARTHQUAKE)
#define FLAG_ITEM_SEVII_SEA_ROUTE_C_SUN_STONE                       0x443 // Sevii (was FLAG_ITEM_FIERY_PATH_TM_TOXIC)
#define FLAG_ITEM_SEVII_SEA_ROUTE_C_LEAF_STONE                      0x444 // Sevii (was FLAG_ITEM_ROUTE_124_RED_SHARD)
#define FLAG_ITEM_SEVII_SEA_ROUTE_C2_KINGS_ROCK                     0x445 // Sevii (was FLAG_ITEM_ROUTE_124_BLUE_SHARD)
#define FLAG_ITEM_NIGHT_SAFARI_DUSK_STONE                           0x446
#define FLAG_ITEM_SEVII_SEA_ROUTE_C2_SILVER_POWDER                  0x447 // Sevii (was FLAG_ITEM_ABANDONED_SHIP_ROOMS_1F_HARBOR_MAIL)
#define FLAG_ITEM_SEVII_SEA_ROUTE_D2_SHARP_BEAK                     0x448 // Sevii (was FLAG_ITEM_ABANDONED_SHIP_ROOMS_B1F_ESCAPE_ROPE)
#define FLAG_ITEM_SEVII_SEA_ROUTE_D2_NUGGET                         0x449 // Sevii (was FLAG_ITEM_ABANDONED_SHIP_ROOMS_2_B1F_DIVE_BALL)
#define FLAG_ITEM_SEVII_SEA_ROUTE_D_DUSK_STONE                      0x44A // Sevii (was FLAG_ITEM_ABANDONED_SHIP_ROOMS_B1F_TM_ICE_BEAM)
#define FLAG_ITEM_SEVII_TWO_ISLAND_REVIVE                           0x44B // Sevii (was FLAG_ITEM_ABANDONED_SHIP_ROOMS_2_1F_REVIVE)
#define FLAG_ITEM_SEVII_SEA_ROUTE_D_BLACK_GLASSES                   0x44C // Sevii (was FLAG_ITEM_ABANDONED_SHIP_CAPTAINS_OFFICE_STORAGE_KEY)
#define FLAG_ITEM_SEVII_UNDERWATER_A_STAR_PIECE                     0x44D // Sevii (was FLAG_ITEM_ABANDONED_SHIP_HIDDEN_FLOOR_ROOM_3_WATER_STONE)
#define FLAG_ITEM_SEVII_UNDERWATER_B_BIG_PEARL                      0x44E // Sevii (was FLAG_ITEM_ABANDONED_SHIP_HIDDEN_FLOOR_ROOM_1_TM_RAIN_DANCE)
#define FLAG_ITEM_SEVII_UNDERWATER_C_HEART_SCALE                    0x44F // Sevii (was FLAG_ITEM_ROUTE_121_CARBOS)
#define FLAG_ITEM_EON_ISLAND_LATIASITE                              0x450 // Orchid voyages: Eon Island mega stone item ball
#define FLAG_ITEM_EON_ISLAND_LATIOSITE                              0x451 // Orchid voyages: Eon Island mega stone item ball
#define FLAG_ITEM_SEVII_UNDERWATER_C2_MYSTIC_WATER                  0x452 // Sevii (was FLAG_ITEM_ROUTE_119_HYPER_POTION_2)
#define FLAG_ITEM_SEVII_UNDERWATER_D2_DRAGON_SCALE                  0x453 // Sevii (was FLAG_ITEM_ROUTE_120_HYPER_POTION)
#define FLAG_ITEM_SEVII_UNDERWATER_D_PP_UP                          0x454 // Sevii (was FLAG_ITEM_ROUTE_120_NEST_BALL)
#define FLAG_HIDDEN_ITEM_MT_BATOK_EAST_4F_STAR_PIECE                0x455 // MtBatok_East_4F hidden item (was FLAG_ITEM_ROUTE_123_ELIXIR)
#define FLAG_ITEM_MT_BATOK_UPPER_FACE_FULL_RESTORE                  0x456 // MtBatok_UpperFace item ball (was FLAG_ITEM_NEW_MAUVILLE_THUNDER_STONE)
#define FLAG_ITEM_MT_BATOK_UPPER_FACE_CALCIUM                       0x457 // MtBatok_UpperFace item ball (was FLAG_ITEM_FIERY_PATH_FIRE_STONE)
#define FLAG_ITEM_EIGHT_ISLAND_BIG_PEARL                             0x458 // Eight Island (was FLAG_ITEM_SHOAL_CAVE_ICE_ROOM_TM_HAIL)
#define FLAG_ITEM_EIGHT_ISLAND_PEARL                                 0x459 // Eight Island (was FLAG_ITEM_SHOAL_CAVE_ICE_ROOM_NEVER_MELT_ICE)
#define FLAG_ITEM_EIGHT_ISLAND_STAR_PIECE                            0x45A // Eight Island (was FLAG_ITEM_ROUTE_103_GUARD_SPEC)
#define FLAG_ITEM_ABYSSAL_RUINS_COMET_SHARD                          0x45B // Eight Island: the Gate Hall (was FLAG_ITEM_ROUTE_104_X_ACCURACY)
#define FLAG_ITEM_ABYSSAL_RUINS_GATE_COPPER                          0x45C // Eight Island: the Gate Hall (was FLAG_ITEM_MAUVILLE_CITY_X_SPEED)
#define FLAG_ITEM_SOUTH_TOSA_RESERVE_PARALYZE_HEAL                  0x45D // South Tosa Reserve item ball (west bank)
#define FLAG_ITEM_ABYSSAL_RUINS_FIST_PLATE                           0x45E // Eight Island: the Rubble Hall (was FLAG_ITEM_ROUTE_115_GREAT_BALL)
#define FLAG_ITEM_NIGHT_SAFARI_MOON_STONE                           0x45F
#define FLAG_ITEM_ABYSSAL_RUINS_RUBBLE_COPPER                        0x460 // Eight Island: the Rubble Hall (was FLAG_ITEM_MT_PYRE_3F_SUPER_REPEL)
#define FLAG_ITEM_ABYSSAL_RUINS_HELIX_FOSSIL                         0x461 // Eight Island: the Rubble Hall, in the wall (was FLAG_ITEM_ROUTE_118_HYPER_POTION)
#define FLAG_ITEM_ABYSSAL_RUINS_SPOOKY_PLATE                         0x462 // Eight Island: the Still Room, once the ring has heard you (was FLAG_ITEM_NEW_MAUVILLE_FULL_HEAL)
#define FLAG_ITEM_ABYSSAL_RUINS_STILL_PEARL                          0x463 // Eight Island: the Still Room (was FLAG_ITEM_NEW_MAUVILLE_PARALYZE_HEAL)
#define FLAG_ITEM_ABYSSAL_RUINS_TOXIC_PLATE                          0x464 // Eight Island: the Dark Gallery (was FLAG_ITEM_AQUA_HIDEOUT_B1F_MASTER_BALL)
#define FLAG_ITEM_ABYSSAL_RUINS_RELIC_STATUE                         0x465 // Eight Island: the Dark Gallery (was FLAG_ITEM_OLD_MAGMA_HIDEOUT_B1F_MASTER_BALL)
#define FLAG_ITEM_ABYSSAL_RUINS_DARK_SILVER                          0x466 // Eight Island: the Dark Gallery (was FLAG_ITEM_OLD_MAGMA_HIDEOUT_B1F_MAX_ELIXIR)
#define FLAG_ITEM_ABYSSAL_RUINS_RELIC_VASE                           0x467 // Eight Island: the Walk (was FLAG_ITEM_OLD_MAGMA_HIDEOUT_B2F_NEST_BALL)
#define FLAG_KANTU_SAGE_NEVER_MELT_ICE                              0x468 // Orchid: the sage at Kantu Falls has given the Never-Melt Ice, W6 (was FLAG_UNUSED_0x468)
#define FLAG_ITEM_ABYSSAL_RUINS_WALK_STAR_PIECE                      0x469 // Eight Island: the Walk (was FLAG_ITEM_MT_PYRE_2F_ULTRA_BALL)
#define FLAG_ITEM_ABYSSAL_RUINS_RELIC_BAND                           0x46A // Eight Island: the Guardians' Hall (was FLAG_ITEM_MT_PYRE_4F_SEA_INCENSE)
#define FLAG_ITEM_NIGHT_SAFARI_BIG_MUSHROOM                         0x46B
#define FLAG_ITEM_ABYSSAL_RUINS_DOME_FOSSIL                          0x46C // Eight Island: the Guardians' Hall (was FLAG_ITEM_AQUA_HIDEOUT_B1F_NUGGET)
#define FLAG_ITEM_ABYSSAL_RUINS_BIG_PEARL                            0x46D // Eight Island: the Guardians' Hall (was FLAG_ITEM_MOSSDEEP_STEVENS_HOUSE_HM08)
#define FLAG_ITEM_ABYSSAL_RUINS_ECHO_GOLD                            0x46E // Eight Island: the last of the Echo Halls (was FLAG_ITEM_ROUTE_119_NUGGET)
#define FLAG_ITEM_ABYSSAL_RUINS_ECHO_AMBER                           0x46F // Eight Island: the last of the Echo Halls (was FLAG_ITEM_ROUTE_104_POTION)
#define FLAG_UBE_SILPH_HEARD_PRESIDENT                              0x470 // G9: a Silph clerk told you the President isn't himself (was FLAG_UNUSED_0x470)
#define FLAG_ITEM_ABYSSAL_RUINS_ECHO_SILVER                          0x471 // Eight Island: the last of the Echo Halls (was FLAG_ITEM_ROUTE_103_PP_UP)
#define FLAG_UBE_SILPH_3F_OPEN                                      0x472 // G9: the clerk on Silph 2F stepped away from the stairs (was FLAG_UNUSED_0x472)
#define FLAG_ITEM_ABYSSAL_RUINS_BIG_NUGGET                           0x473 // Eight Island: the Oldest Door (was FLAG_ITEM_ROUTE_108_STAR_PIECE)
#define FLAG_ITEM_ABYSSAL_RUINS_ABILITY_CAPSULE                      0x474 // Eight Island: the Oldest Door (was FLAG_ITEM_ROUTE_109_POTION)
#define FLAG_ITEM_ABYSSAL_RUINS_PIXIE_PLATE                          0x475 // Eight Island: the Treasury (was FLAG_ITEM_ROUTE_110_ELIXIR)
#define FLAG_ITEM_ABYSSAL_RUINS_RELIC_CROWN                          0x476 // Eight Island: the Treasury (was FLAG_ITEM_ROUTE_111_ELIXIR)
#define FLAG_ITEM_ABYSSAL_RUINS_PP_MAX                               0x477 // Eight Island: the Treasury (was FLAG_ITEM_ROUTE_113_HYPER_POTION)
#define FLAG_ITEM_ABYSSAL_RUINS_RARE_BONE                            0x478 // Eight Island: the Treasury (was FLAG_ITEM_ROUTE_115_HEAL_POWDER)
#define FLAG_UBE_SILPH_IMPOSTOR_FLED                                0x479 // G9: the false President went out of the 3F window (was FLAG_UNUSED_0x479)
#define FLAG_ITEM_UNDERWATER_EIGHT_ISLAND_PEARL                      0x47A // Eight Island: the sea floor under the bay (was FLAG_ITEM_ROUTE_116_POTION)
#define FLAG_ITEM_UNDERWATER_EIGHT_ISLAND_STARDUST                   0x47B // Eight Island: the sea floor under the bay (was FLAG_ITEM_ROUTE_119_ELIXIR_2)
#define FLAG_ITEM_MT_BATOK_UPPER_FACE_MAX_REVIVE                    0x47C // MtBatok_UpperFace item ball (was FLAG_ITEM_ROUTE_120_REVIVE)
#define FLAG_ITEM_MT_BATOK_CREVICE_MAX_ELIXIR                       0x47D // MtBatok_Crevice item ball (was FLAG_ITEM_ROUTE_121_REVIVE)
#define FLAG_HIDDEN_ITEM_MT_BATOK_CREVICE_NUGGET                    0x47E // MtBatok_Crevice hidden item (was FLAG_ITEM_ROUTE_121_ZINC)
#define FLAG_ITEM_MT_BATOK_SUMMIT_PP_MAX                            0x47F // MtBatok_Summit item ball (was FLAG_ITEM_MAGMA_HIDEOUT_1F_RARE_CANDY)
#define FLAG_ITEM_GALANGAL_FOREST_ENERGY_ROOT_1 0x480 // Galangal Forest (was FLAG_ITEM_ROUTE_123_PP_UP)
#define FLAG_ITEM_GALANGAL_FOREST_ENERGY_ROOT_2 0x481 // Galangal Forest (was FLAG_ITEM_ROUTE_123_REVIVAL_HERB)
#define FLAG_ITEM_GALANGAL_FOREST_HEAL_POWDER 0x482 // Galangal Forest (was FLAG_ITEM_ROUTE_125_BIG_PEARL)
#define FLAG_ITEM_GALANGAL_FOREST_REVIVAL_HERB_2 0x483 // Galangal Forest (was FLAG_ITEM_ROUTE_127_RARE_CANDY)
#define FLAG_ITEM_GALANGAL_FOREST_ENERGY_POWDER 0x484 // Galangal Forest (was FLAG_ITEM_ROUTE_132_PROTEIN)
#define FLAG_ITEM_CHALLENGERS_TRAIL_CLIFFS_RARE_CANDY 0x485 // Challenger's Trail cliff (was FLAG_ITEM_ROUTE_133_MAX_REVIVE)
#define FLAG_ITEM_CHALLENGERS_TRAIL_CLIFFS_MAX_REVIVE 0x486 // Challenger's Trail cliff (was FLAG_ITEM_ROUTE_134_CARBOS)
#define FLAG_ITEM_CHALLENGERS_TRAIL_CLIFFS_FULL_RESTORE 0x487 // Challenger's Trail cliff (was FLAG_ITEM_ROUTE_134_STAR_PIECE)
#define FLAG_ITEM_CHALLENGERS_TRAIL_1F_FULL_HEAL 0x488 // Challenger's Trail 1F (was FLAG_ITEM_ROUTE_114_ENERGY_POWDER)
#define FLAG_ITEM_CHALLENGERS_TRAIL_1F_MAX_REPEL 0x489 // Challenger's Trail 1F (was FLAG_ITEM_ROUTE_115_PP_UP)
#define FLAG_ITEM_CHALLENGERS_TRAIL_2F_PP_UP 0x48A // Challenger's Trail 2F (was FLAG_ITEM_ARTISAN_CAVE_B1F_HP_UP)
#define FLAG_ITEM_CHALLENGERS_TRAIL_2F_FULL_RESTORE 0x48B // Challenger's Trail 2F (was FLAG_ITEM_ARTISAN_CAVE_1F_CARBOS)
#define FLAG_ITEM_ROUTE302_TM_EARTHQUAKE                            0x48C // Orchid: item ball (was FLAG_ITEM_MAGMA_HIDEOUT_2F_2R_MAX_ELIXIR)
#define FLAG_ITEM_ROUTE302_GREAT_BALL                               0x48D // Orchid: item ball (was FLAG_ITEM_MAGMA_HIDEOUT_2F_2R_FULL_RESTORE)
#define FLAG_ITEM_ROUTE302_POTION                                   0x48E // Orchid: item ball (was FLAG_ITEM_MAGMA_HIDEOUT_3F_1R_NUGGET)
#define FLAG_ITEM_ROUTE302_QUICK_BALL                               0x48F // Orchid: item ball (was FLAG_ITEM_MAGMA_HIDEOUT_3F_2R_PP_MAX)
#define FLAG_ITEM_ROUTE302_REPEL                                    0x490 // Orchid: item ball (was FLAG_ITEM_MAGMA_HIDEOUT_4F_MAX_REVIVE)
#define FLAG_ITEM_NIGHT_SAFARI_LUMINOUS_MOSS                        0x491
#define FLAG_ITEM_HOLON_RUINS_HOUSE_STAR_PIECE                      0x492 // Orchid Holon (was SAFARI_ZONE_SOUTH_EAST_BIG_PEARL)

// Orchid Holon: vanilla item flag reused for the Holon ruins house item ball (Safari Zone is unreachable).
#define FLAG_ITEM_SAFARI_ZONE_SOUTH_EAST_BIG_PEARL FLAG_ITEM_HOLON_RUINS_HOUSE_STAR_PIECE

// Orchid Night Safari: vanilla flags reused (their maps are gone); old names kept so leftovers build.
#define FLAG_ITEM_SAFARI_ZONE_NORTH_WEST_TM_SOLAR_BEAM FLAG_ITEM_NIGHT_SAFARI_DUSK_STONE
#define FLAG_ITEM_SAFARI_ZONE_NORTH_CALCIUM FLAG_ITEM_NIGHT_SAFARI_MOON_STONE
#define FLAG_ITEM_SAFARI_ZONE_SOUTH_WEST_MAX_REVIVE FLAG_ITEM_NIGHT_SAFARI_BIG_MUSHROOM
#define FLAG_ITEM_SAFARI_ZONE_NORTH_EAST_NUGGET FLAG_ITEM_NIGHT_SAFARI_LUMINOUS_MOSS
#define FLAG_HIDDEN_ITEM_SAFARI_ZONE_SOUTH_EAST_FULL_RESTORE FLAG_HIDDEN_ITEM_NIGHT_SAFARI_STARDUST
#define FLAG_HIDDEN_ITEM_SAFARI_ZONE_NORTH_EAST_RARE_CANDY FLAG_HIDDEN_ITEM_NIGHT_SAFARI_TINY_MUSHROOM
#define FLAG_HIDDEN_ITEM_SAFARI_ZONE_NORTH_EAST_ZINC FLAG_HIDDEN_ITEM_NIGHT_SAFARI_HONEY
#define FLAG_HIDDEN_ITEM_SAFARI_ZONE_SOUTH_EAST_PP_UP FLAG_HIDDEN_ITEM_NIGHT_SAFARI_STAR_PIECE
#define FLAG_FORTREE_NPC_TRADE_COMPLETED FLAG_NIGHT_SAFARI_BERRIES_PLANTED
#define FLAG_PACIFIDLOG_NPC_TRADE_COMPLETED FLAG_NIGHT_SAFARI_TRADE_DONE
#define FLAG_DAILY_ROUTE_120_RECEIVED_BERRY FLAG_DAILY_NIGHT_SAFARI_BERRY

// sevii-flags begin: vanilla item / hidden-item flags reused for Sevii items (their maps can't be reached in Orchid,
// dev_scripts/voyages/sevii/reach_flags.py); the aliases keep those maps building.
#define FLAG_HIDDEN_ITEM_FALLARBOR_TOWN_NUGGET               FLAG_HIDDEN_ITEM_SEVII_FOUR_ISLAND_PEARL
#define FLAG_HIDDEN_ITEM_GRANITE_CAVE_B2F_EVERSTONE_1        FLAG_HIDDEN_ITEM_SEVII_ONE_ISLAND_TREASURE_BEACH_STAR_PIECE
#define FLAG_HIDDEN_ITEM_GRANITE_CAVE_B2F_EVERSTONE_2        FLAG_HIDDEN_ITEM_SEVII_ONE_ISLAND_TREASURE_BEACH_BIG_PEARL
#define FLAG_HIDDEN_ITEM_JAGGED_PASS_FULL_HEAL               FLAG_HIDDEN_ITEM_SEVII_THREE_ISLAND_BERRY_FOREST_PINAP_BERRY
#define FLAG_HIDDEN_ITEM_JAGGED_PASS_GREAT_BALL              FLAG_HIDDEN_ITEM_SEVII_THREE_ISLAND_BERRY_FOREST_PERSIM_BERRY
#define FLAG_HIDDEN_ITEM_LAVARIDGE_TOWN_ICE_HEAL             FLAG_HIDDEN_ITEM_SEVII_FIVE_ISLAND_MEMORIAL_PILLAR_RAZZ_BERRY
#define FLAG_HIDDEN_ITEM_LILYCOVE_CITY_HEART_SCALE           FLAG_HIDDEN_ITEM_SEVII_FIVE_ISLAND_ROCKET_WAREHOUSE_NET_BALL
#define FLAG_HIDDEN_ITEM_LILYCOVE_CITY_POKE_BALL             FLAG_HIDDEN_ITEM_SEVII_THREE_ISLAND_BERRY_FOREST_ASPEAR_BERRY
#define FLAG_HIDDEN_ITEM_LILYCOVE_CITY_PP_UP                 FLAG_HIDDEN_ITEM_SEVII_ONE_ISLAND_TREASURE_BEACH_PEARL
#define FLAG_HIDDEN_ITEM_PETALBURG_CITY_RARE_CANDY           FLAG_HIDDEN_ITEM_SEVII_TWO_ISLAND_CAPE_BRINK_RARE_CANDY
#define FLAG_HIDDEN_ITEM_PETALBURG_WOODS_POKE_BALL           FLAG_HIDDEN_ITEM_SEVII_THREE_ISLAND_BERRY_FOREST_WEPEAR_BERRY
#define FLAG_HIDDEN_ITEM_PETALBURG_WOODS_POTION              FLAG_HIDDEN_ITEM_SEVII_THREE_ISLAND_BERRY_FOREST_RAZZ_BERRY
#define FLAG_HIDDEN_ITEM_PETALBURG_WOODS_TINY_MUSHROOM_1     FLAG_HIDDEN_ITEM_SEVII_THREE_ISLAND_BERRY_FOREST_BLUK_BERRY
#define FLAG_HIDDEN_ITEM_PETALBURG_WOODS_TINY_MUSHROOM_2     FLAG_HIDDEN_ITEM_SEVII_THREE_ISLAND_BERRY_FOREST_NANAB_BERRY
#define FLAG_HIDDEN_ITEM_ROUTE_104_ANTIDOTE                  FLAG_HIDDEN_ITEM_SEVII_THREE_ISLAND_BOND_BRIDGE_PEARL
#define FLAG_HIDDEN_ITEM_ROUTE_104_HEART_SCALE               FLAG_HIDDEN_ITEM_SEVII_SEVEN_ISLAND_TANOBY_RUINS_HEART_SCALE
#define FLAG_HIDDEN_ITEM_ROUTE_104_POKE_BALL                 FLAG_HIDDEN_ITEM_SEVII_THREE_ISLAND_BERRY_FOREST_ORAN_BERRY
#define FLAG_HIDDEN_ITEM_ROUTE_104_POTION                    FLAG_HIDDEN_ITEM_SEVII_MT_EMBER_EXTERIOR_ULTRA_BALL
#define FLAG_HIDDEN_ITEM_ROUTE_104_SUPER_POTION              FLAG_HIDDEN_ITEM_SEVII_ONE_ISLAND_TREASURE_BEACH_PEARL_2
#define FLAG_HIDDEN_ITEM_ROUTE_105_BIG_PEARL                 FLAG_HIDDEN_ITEM_SEVII_FIVE_ISLAND_MEMORIAL_PILLAR_BIG_PEARL
#define FLAG_HIDDEN_ITEM_ROUTE_105_HEART_SCALE               FLAG_HIDDEN_ITEM_SEVII_SEVEN_ISLAND_TANOBY_RUINS_HEART_SCALE_2
#define FLAG_HIDDEN_ITEM_ROUTE_106_HEART_SCALE               FLAG_HIDDEN_ITEM_SEVII_ONE_ISLAND_TREASURE_BEACH_ULTRA_BALL_2
#define FLAG_HIDDEN_ITEM_ROUTE_106_POKE_BALL                 FLAG_HIDDEN_ITEM_SEVII_THREE_ISLAND_BERRY_FOREST_CHERI_BERRY
#define FLAG_HIDDEN_ITEM_ROUTE_106_STARDUST                  FLAG_HIDDEN_ITEM_SEVII_ONE_ISLAND_TREASURE_BEACH_STARDUST
#define FLAG_HIDDEN_ITEM_ROUTE_108_RARE_CANDY                FLAG_HIDDEN_ITEM_SEVII_THREE_ISLAND_BOND_BRIDGE_STARDUST
#define FLAG_HIDDEN_ITEM_ROUTE_109_ETHER                     FLAG_HIDDEN_ITEM_SEVII_THREE_ISLAND_BERRY_FOREST_CHESTO_BERRY
#define FLAG_HIDDEN_ITEM_ROUTE_109_GREAT_BALL                FLAG_HIDDEN_ITEM_SEVII_SEVEN_ISLAND_SEVAULT_CANYON_ENTRANCE_RAWST_BERRY
#define FLAG_HIDDEN_ITEM_ROUTE_109_HEART_SCALE_1             FLAG_HIDDEN_ITEM_SEVII_SEVEN_ISLAND_TANOBY_RUINS_HEART_SCALE_4
#define FLAG_HIDDEN_ITEM_ROUTE_109_HEART_SCALE_2             FLAG_HIDDEN_ITEM_SEVII_TWO_ISLAND_CAPE_BRINK_PP_MAX
#define FLAG_HIDDEN_ITEM_ROUTE_109_REVIVE                    FLAG_HIDDEN_ITEM_SEVII_SEVEN_ISLAND_SEVAULT_CANYON_CHERI_BERRY
#define FLAG_HIDDEN_ITEM_ROUTE_110_FULL_HEAL                 FLAG_HIDDEN_ITEM_SEVII_SIX_ISLAND_WATER_PATH_ORAN_BERRY
#define FLAG_HIDDEN_ITEM_ROUTE_110_GREAT_BALL                FLAG_HIDDEN_ITEM_SEVII_SIX_ISLAND_LEPPA_BERRY
#define FLAG_HIDDEN_ITEM_ROUTE_110_POKE_BALL                 FLAG_HIDDEN_ITEM_SEVII_THREE_ISLAND_BERRY_FOREST_PECHA_BERRY
#define FLAG_HIDDEN_ITEM_ROUTE_110_REVIVE                    FLAG_HIDDEN_ITEM_SEVII_SIX_ISLAND_WATER_PATH_ASPEAR_BERRY
#define FLAG_HIDDEN_ITEM_ROUTE_111_PROTEIN                   FLAG_HIDDEN_ITEM_SEVII_SIX_ISLAND_WATER_PATH_PINAP_BERRY
#define FLAG_HIDDEN_ITEM_ROUTE_111_RARE_CANDY                FLAG_HIDDEN_ITEM_SEVII_THREE_ISLAND_PP_UP
#define FLAG_HIDDEN_ITEM_ROUTE_111_STARDUST                  FLAG_HIDDEN_ITEM_SEVII_FIVE_ISLAND_MEMORIAL_PILLAR_SITRUS_BERRY
#define FLAG_HIDDEN_ITEM_ROUTE_113_ETHER                     FLAG_HIDDEN_ITEM_SEVII_FIVE_ISLAND_MEMORIAL_PILLAR_BLUK_BERRY
#define FLAG_HIDDEN_ITEM_ROUTE_113_NUGGET                    FLAG_HIDDEN_ITEM_SEVII_THREE_ISLAND_DUNSPARCE_TUNNEL_NUGGET
#define FLAG_HIDDEN_ITEM_ROUTE_113_TM_DOUBLE_TEAM            FLAG_HIDDEN_ITEM_SEVII_MT_EMBER_EXTERIOR_FIRE_STONE
#define FLAG_HIDDEN_ITEM_ROUTE_114_CARBOS                    FLAG_HIDDEN_ITEM_SEVII_FIVE_ISLAND_ROCKET_WAREHOUSE_NEST_BALL
#define FLAG_HIDDEN_ITEM_ROUTE_114_REVIVE                    FLAG_HIDDEN_ITEM_SEVII_ONE_ISLAND_TREASURE_BEACH_STARDUST_2
#define FLAG_HIDDEN_ITEM_ROUTE_115_HEART_SCALE               FLAG_HIDDEN_ITEM_SEVII_SEVEN_ISLAND_TANOBY_RUINS_HEART_SCALE_3
#define FLAG_HIDDEN_ITEM_ROUTE_116_SUPER_POTION              FLAG_HIDDEN_ITEM_SEVII_ONE_ISLAND_TREASURE_BEACH_ULTRA_BALL
#define FLAG_HIDDEN_ITEM_ROUTE_117_REPEL                     FLAG_HIDDEN_ITEM_SEVII_THREE_ISLAND_BERRY_FOREST_RAWST_BERRY
#define FLAG_HIDDEN_ITEM_VICTORY_ROAD_1F_ULTRA_BALL          FLAG_HIDDEN_ITEM_SEVII_FOUR_ISLAND_ULTRA_BALL
#define FLAG_HIDDEN_ITEM_VICTORY_ROAD_B2F_ELIXIR             FLAG_HIDDEN_ITEM_SEVII_THREE_ISLAND_BERRY_FOREST_LUM_BERRY
#define FLAG_HIDDEN_ITEM_VICTORY_ROAD_B2F_MAX_REPEL          FLAG_HIDDEN_ITEM_SEVII_THREE_ISLAND_BOND_BRIDGE_MAX_REPEL
#define FLAG_ITEM_ABANDONED_SHIP_ROOMS_2_1F_REVIVE           FLAG_ITEM_SEVII_TWO_ISLAND_REVIVE
#define FLAG_ITEM_AQUA_HIDEOUT_B1F_MAX_ELIXIR                FLAG_ITEM_SEVII_SEVEN_ISLAND_SEVAULT_CANYON_MAX_ELIXIR
#define FLAG_ITEM_LILYCOVE_CITY_MAX_REPEL                    FLAG_ITEM_SEVII_ONE_ISLAND_KINDLE_ROAD_MAX_REPEL
#define FLAG_ITEM_METEOR_FALLS_1F_1R_FULL_HEAL               FLAG_ITEM_SEVII_THREE_ISLAND_BERRY_FOREST_FULL_HEAL
#define FLAG_ITEM_METEOR_FALLS_1F_1R_MOON_STONE              FLAG_ITEM_SEVII_THREE_ISLAND_BERRY_FOREST_MAX_ELIXIR
#define FLAG_ITEM_METEOR_FALLS_1F_1R_TM_IRON_TAIL            FLAG_ITEM_SEVII_THREE_ISLAND_ZINC
#define FLAG_ITEM_MOSSDEEP_CITY_NET_BALL                     FLAG_ITEM_SEVII_SIX_ISLAND_WATER_PATH_DRAGON_SCALE
#define FLAG_ITEM_NEW_MAUVILLE_ULTRA_BALL                    FLAG_ITEM_SEVII_FOUR_ISLAND_ICEFALL_CAVE_1F_ULTRA_BALL
#define FLAG_ITEM_PETALBURG_CITY_ETHER                       FLAG_ITEM_SEVII_SIX_ISLAND_RUIN_VALLEY_FULL_RESTORE
#define FLAG_ITEM_PETALBURG_CITY_MAX_REVIVE                  FLAG_ITEM_SEVII_SIX_ISLAND_RUIN_VALLEY_HP_UP
#define FLAG_ITEM_ROUTE_104_PP_UP                            FLAG_ITEM_SEVII_FIVE_ISLAND_MEADOW_PP_UP
#define FLAG_ITEM_ROUTE_105_IRON                             FLAG_ITEM_SEVII_FIVE_ISLAND_MEMORIAL_PILLAR_METAL_COAT
#define FLAG_ITEM_ROUTE_106_PROTEIN                          FLAG_ITEM_SEVII_FIVE_ISLAND_ROCKET_WAREHOUSE_BIG_PEARL
#define FLAG_ITEM_ROUTE_109_PP_UP                            FLAG_ITEM_SEVII_FIVE_ISLAND_ROCKET_WAREHOUSE_TM36
#define FLAG_ITEM_ROUTE_110_DIRE_HIT                         FLAG_ITEM_SEVII_FIVE_ISLAND_ROCKET_WAREHOUSE_UPGRADE
#define FLAG_ITEM_ROUTE_110_RARE_CANDY                       FLAG_ITEM_SEVII_FIVE_ISLAND_ROCKET_WAREHOUSE_PEARL
#define FLAG_ITEM_ROUTE_111_HP_UP                            FLAG_ITEM_SEVII_FOUR_ISLAND_ICEFALL_CAVE_1F_ICE_STONE
#define FLAG_ITEM_ROUTE_111_STARDUST                         FLAG_ITEM_SEVII_FOUR_ISLAND_STARDUST
#define FLAG_ITEM_ROUTE_111_TM_SANDSTORM                     FLAG_ITEM_SEVII_FOUR_ISLAND_STAR_PIECE
#define FLAG_ITEM_ROUTE_112_NUGGET                           FLAG_ITEM_SEVII_FOUR_ISLAND_ICEFALL_CAVE_B1F_NEVER_MELT_ICE
#define FLAG_ITEM_ROUTE_113_MAX_ETHER                        FLAG_ITEM_SEVII_MT_EMBER_EXTERIOR_ULTRA_BALL
#define FLAG_ITEM_ROUTE_113_SUPER_REPEL                      FLAG_ITEM_SEVII_MT_EMBER_EXTERIOR_FIRE_STONE
#define FLAG_ITEM_ROUTE_114_PROTEIN                          FLAG_ITEM_SEVII_ONE_ISLAND_KINDLE_ROAD_CARBOS
#define FLAG_ITEM_ROUTE_114_RARE_CANDY                       FLAG_ITEM_SEVII_MT_EMBER_EXTERIOR_DIRE_HIT
#define FLAG_ITEM_ROUTE_115_IRON                             FLAG_ITEM_SEVII_SEVEN_ISLAND_SEVAULT_CANYON_NUGGET
#define FLAG_ITEM_ROUTE_115_TM_FOCUS_PUNCH                   FLAG_ITEM_SEVII_SEVEN_ISLAND_SEVAULT_CANYON_KINGS_ROCK
#define FLAG_ITEM_ROUTE_116_ETHER                            FLAG_ITEM_SEVII_ONE_ISLAND_KINDLE_ROAD_ETHER
#define FLAG_ITEM_ROUTE_116_HP_UP                            FLAG_ITEM_SEVII_SEA_ROUTE_A_PEARL
#define FLAG_ITEM_ROUTE_116_REPEL                            FLAG_ITEM_SEVII_SEVEN_ISLAND_SEVAULT_CANYON_HOUSE_LUCKY_PUNCH
#define FLAG_ITEM_ROUTE_116_X_SPECIAL                        FLAG_ITEM_SEVII_FIVE_ISLAND_MEADOW_MAX_POTION
#define FLAG_ITEM_ROUTE_117_GREAT_BALL                       FLAG_ITEM_SEVII_SEA_ROUTE_B_STAR_PIECE
#define FLAG_ITEM_ROUTE_123_RARE_CANDY                       FLAG_ITEM_SEVII_SEA_ROUTE_C_BIG_PEARL
#define FLAG_ITEM_RUSTBORO_CITY_X_DEFEND                     FLAG_ITEM_SEVII_SIX_ISLAND_RUIN_VALLEY_SUN_STONE
#define FLAG_ITEM_RUSTURF_TUNNEL_MAX_ETHER                   FLAG_ITEM_SEVII_THREE_ISLAND_BERRY_FOREST_MAX_ETHER
#define FLAG_ITEM_VICTORY_ROAD_1F_MAX_ELIXIR                 FLAG_ITEM_SEVII_SIX_ISLAND_WATER_PATH_ELIXIR
#define FLAG_ITEM_VICTORY_ROAD_B1F_FULL_RESTORE              FLAG_ITEM_SEVII_FOUR_ISLAND_ICEFALL_CAVE_B1F_FULL_RESTORE
// sevii-flags end

// Orchid: Route 118 is unreachable; its hidden Heart Scale flag now marks the one on the South Tosa Reserve riverbank.
#define FLAG_HIDDEN_ITEM_ROUTE_118_HEART_SCALE               FLAG_HIDDEN_ITEM_SOUTH_TOSA_RESERVE_HEART_SCALE
// Orchid: Route 109's Soft Sand gift is unreachable; its flag marks the chef's free Old Gateau.
#define FLAG_RECEIVED_SOFT_SAND                              FLAG_RECEIVED_CHEF_OLD_GATEAU







// Orchid: these vanilla item flags were reused for South Tosa Reserve item balls. Their maps can't be
// reached in Orchid; the aliases keep those maps building.
#define FLAG_ITEM_ROUTE_102_POTION               FLAG_ITEM_SOUTH_TOSA_RESERVE_POTION
#define FLAG_ITEM_PETALBURG_WOODS_PARALYZE_HEAL  FLAG_ITEM_SOUTH_TOSA_RESERVE_PARALYZE_HEAL
#define FLAG_ITEM_ROUTE_115_SUPER_POTION         FLAG_ITEM_SOUTH_TOSA_RESERVE_SUPER_POTION
#define FLAG_ITEM_ROUTE_117_REVIVE               FLAG_ITEM_SOUTH_TOSA_RESERVE_REVIVE
// Orchid voyages: Eon Island mega stones (Route 123 / 126 are unreachable from Tosa Port)
#define FLAG_ITEM_ROUTE_123_ULTRA_BALL           FLAG_ITEM_EON_ISLAND_LATIASITE
#define FLAG_ITEM_ROUTE_126_GREEN_SHARD          FLAG_ITEM_EON_ISLAND_LATIOSITE

#define FLAG_ITEM_ROUTE402_FIRE_STONE                               0x493 // Route402 item ball (was FLAG_UNUSED_0x493)
#define FLAG_ITEM_ROUTE402_PP_UP                                    0x494 // Route402 item ball (was FLAG_UNUSED_0x494)
#define FLAG_ITEM_ROUTE402_STAR_PIECE                               0x495 // Route402 item ball (was FLAG_UNUSED_0x495)
#define FLAG_ITEM_ROUTE402_HEAT_ROCK                                0x496 // Route402 item ball (was FLAG_UNUSED_0x496)
#define FLAG_ITEM_ROUTE402_MAX_ELIXIR                               0x497 // Route402 item ball (was FLAG_UNUSED_0x497)
#define FLAG_ITEM_MT_DRAKE_SOUTH_FACE_FLOAT_STONE                   0x498 // MtDrake_SouthFace item ball (was FLAG_UNUSED_0x498)
#define FLAG_ITEM_MT_DRAKE_SOUTH_FACE_MAX_REVIVE                    0x499 // MtDrake_SouthFace item ball (was FLAG_UNUSED_0x499)
#define FLAG_ITEM_MT_DRAKE_WEST_FACE_SMOOTH_ROCK                    0x49A // MtDrake_WestFace item ball (was FLAG_UNUSED_0x49A)
#define FLAG_ITEM_MT_DRAKE_WEST_FACE_ABILITY_CAPSULE                0x49B // MtDrake_WestFace item ball (was FLAG_UNUSED_0x49B)
#define FLAG_ITEM_MT_DRAKE_NORTH_FACE_RARE_CANDY                    0x49C // MtDrake_NorthFace item ball (was FLAG_UNUSED_0x49C)
#define FLAG_ITEM_MT_DRAKE_NORTH_FACE_FULL_RESTORE                  0x49D // MtDrake_NorthFace item ball (was FLAG_UNUSED_0x49D)
#define FLAG_ITEM_MT_DRAKE_1F_PROTECTOR                            0x49E // MtDrake_1F item ball (was FLAG_UNUSED_0x49E)
#define FLAG_ITEM_MT_DRAKE_1F_MAX_REPEL                            0x49F // MtDrake_1F item ball (was FLAG_UNUSED_0x49F)
#define FLAG_ITEM_MT_DRAKE_1F_DUSK_STONE                           0x4A0 // MtDrake_1F item ball (was FLAG_UNUSED_0x4A0)
#define FLAG_ITEM_FERRUM_SHRINE_ROOM1_IRON_BALL                     0x4A1 // FerrumShrine_Room1 item ball (was FLAG_UNUSED_0x4A1)
#define FLAG_ITEM_FERRUM_SHRINE_ROOM1_METAL_COAT                    0x4A2 // FerrumShrine_Room1 item ball (was FLAG_UNUSED_0x4A2)
#define FLAG_ITEM_FERRUM_SHRINE_ROOM2_HARD_STONE                    0x4A3 // FerrumShrine_Room2 item ball (was FLAG_UNUSED_0x4A3)
#define FLAG_ITEM_FERRUM_SHRINE_ROOM2_MAX_ELIXIR                    0x4A4 // FerrumShrine_Room2 item ball (was FLAG_UNUSED_0x4A4)
#define FLAG_ITEM_FERRUM_SHRINE_ROOM3_IRON_PLATE                    0x4A5 // FerrumShrine_Room3 item ball (was FLAG_UNUSED_0x4A5)
#define FLAG_ITEM_FERRUM_SHRINE_ROOM3_PP_MAX                        0x4A6 // FerrumShrine_Room3 item ball (was FLAG_UNUSED_0x4A6)
#define FLAG_ITEM_ROUTE403_SAFETY_GOGGLES                           0x4A7 // Route403 item ball (was FLAG_UNUSED_0x4A7)
#define FLAG_ITEM_ROUTE403_SOFT_SAND                                0x4A8 // Route403 item ball (was FLAG_UNUSED_0x4A8)
#define FLAG_ITEM_ROUTE403_FULL_RESTORE                             0x4A9 // Route403 item ball (was FLAG_UNUSED_0x4A9)
#define FLAG_ITEM_ROUTE403_MAX_ELIXIR                               0x4AA // Route403 item ball (was FLAG_UNUSED_0x4AA)
#define FLAG_ITEM_REGOLIS_SHRINE_ROOM1_STONE_PLATE                  0x4AB // RegolisShrine_Room1 item ball (was FLAG_UNUSED_0x4AB)
#define FLAG_ITEM_REGOLIS_SHRINE_ROOM2_EARTH_PLATE                  0x4AC // RegolisShrine_Room2 item ball (was FLAG_UNUSED_0x4AC)
#define FLAG_ITEM_REGOLIS_SHRINE_ROOM2_MAX_ELIXIR                   0x4AD // RegolisShrine_Room2 item ball (was FLAG_UNUSED_0x4AD)
#define FLAG_ITEM_REGOLIS_SHRINE_ROOM3_ROCKY_HELMET                 0x4AE // RegolisShrine_Room3 item ball (was FLAG_UNUSED_0x4AE)
#define FLAG_ITEM_REGOLIS_SHRINE_ROOM3_PP_MAX                       0x4AF // RegolisShrine_Room3 item ball (was FLAG_UNUSED_0x4AF)
#define FLAG_ITEM_ROUTE404_SKY_PLATE                                0x4B0 // Route404 item ball (was FLAG_UNUSED_0x4B0)
#define FLAG_ITEM_ROUTE404_SHINY_STONE                              0x4B1 // Route404 item ball (was FLAG_UNUSED_0x4B1)
#define FLAG_ITEM_ROUTE404_FULL_RESTORE                             0x4B2 // Route404 item ball (was FLAG_UNUSED_0x4B2)
#define FLAG_ITEM_ROUTE405_MEADOW_PLATE                             0x4B3 // Route405 item ball (was FLAG_UNUSED_0x4B3)
#define FLAG_ITEM_ROUTE405_PP_UP                                    0x4B4 // Route405 item ball (was FLAG_UNUSED_0x4B4)
#define FLAG_ITEM_ROUTE405_MAX_ETHER                                0x4B5 // Route405 item ball (was FLAG_UNUSED_0x4B5)
#define FLAG_ITEM_ROUTE405_NUGGET                                   0x4B6 // Route405 item ball (was FLAG_UNUSED_0x4B6)
#define FLAG_ITEM_ROUTE406_WIDE_LENS                                0x4B7 // Route406 item ball (was FLAG_UNUSED_0x4B7)
#define FLAG_ITEM_ROUTE406_MIND_PLATE                               0x4B8 // Route406 item ball (was FLAG_UNUSED_0x4B8)
#define FLAG_ITEM_ROUTE406_RAZOR_FANG                               0x4B9 // Route406 item ball (was FLAG_UNUSED_0x4B9)
#define FLAG_ITEM_ROUTE406_FULL_RESTORE                             0x4BA // Route406 item ball (was FLAG_UNUSED_0x4BA)
#define FLAG_ITEM_ROUTE406_MAX_ELIXIR                               0x4BB // Route406 item ball (was FLAG_UNUSED_0x4BB)
#define FLAG_ITEM_RIMBA_WOOD_INSECT_PLATE                           0x4BC // RimbaWood item ball (was FLAG_UNUSED_0x4BC)
#define FLAG_ITEM_RIMBA_WOOD_BIG_ROOT                               0x4BD // RimbaWood item ball (was FLAG_UNUSED_0x4BD)
#define FLAG_ITEM_RIMBA_WOOD_FULL_HEAL                              0x4BE // RimbaWood item ball (was FLAG_UNUSED_0x4BE)
#define FLAG_ITEM_RIMBA_WOOD_PP_MAX                                 0x4BF // RimbaWood item ball (was FLAG_UNUSED_0x4BF)
#define FLAG_ITEM_ROUTE_407_MAX_REVIVE                              0x4C0 // Route 407 item ball (was FLAG_UNUSED_0x4C0)
#define FLAG_ITEM_ROUTE_407_HEAT_ROCK                               0x4C1 // Route 407 item ball (was FLAG_UNUSED_0x4C1)
#define FLAG_ITEM_ROUTE_407_DUSK_STONE                              0x4C2 // Route 407 item ball (was FLAG_UNUSED_0x4C2)
#define FLAG_ITEM_ROUTE_407_RARE_CANDY                              0x4C3 // Route 407 item ball (was FLAG_UNUSED_0x4C3)
#define FLAG_ITEM_ROUTE_407_EXPERT_BELT                             0x4C4 // Route 407 item ball (was FLAG_UNUSED_0x4C4)
#define FLAG_ITEM_ROUTE_401_FULL_RESTORE                            0x4C5 // Route 401 item ball (was FLAG_UNUSED_0x4C5)
#define FLAG_ITEM_ROUTE_401_SMOOTH_ROCK                             0x4C6 // Route 401 item ball (was FLAG_UNUSED_0x4C6)
#define FLAG_ITEM_ROUTE_401_SUN_STONE                               0x4C7 // Route 401 item ball (was FLAG_UNUSED_0x4C7)
#define FLAG_ITEM_ROUTE_401_PP_UP                                   0x4C8 // Route 401 item ball (was FLAG_UNUSED_0x4C8)
#define FLAG_ITEM_ROUTE_401_THUNDER_STONE                           0x4C9 // Route 401 item ball (was FLAG_UNUSED_0x4C9)
#define FLAG_ITEM_ROUTE_401_BIG_NUGGET                              0x4CA // Route 401 item ball (was FLAG_UNUSED_0x4CA)
#define FLAG_RECEIVED_SILPH_CO_UP_GRADE                             0x4CB // Silph Co., Ube City (was FLAG_UNUSED_0x4CB)
#define FLAG_ITEM_GAVANI_PATH_ROOM1_MAGNET                          0x4CC // Gavani Path item ball (was FLAG_UNUSED_0x4CC)
#define FLAG_ITEM_GAVANI_PATH_ROOM2_MAX_ELIXIR                      0x4CD // Gavani Path item ball (was FLAG_UNUSED_0x4CD)
#define FLAG_ITEM_GAVANI_PATH_ROOM2_LIFE_ORB                        0x4CE // Gavani Path item ball (was FLAG_UNUSED_0x4CE)
#define FLAG_ITEM_GAVANI_PATH_ROOM3_RARE_CANDY                      0x4CF // Gavani Path item ball (was FLAG_UNUSED_0x4CF)
#define FLAG_ITEM_GAVANI_PATH_ROOM3_ZAP_PLATE                       0x4D0 // Gavani Path item ball (was FLAG_UNUSED_0x4D0)
#define FLAG_ITEM_GAVANI_PATH_ROOM3_FULL_RESTORE                    0x4D1 // Gavani Path item ball (was FLAG_UNUSED_0x4D1)
#define FLAG_TOUCHED_GAVANI_CRYSTAL                                 0x4D2 // Has touched a crystal in Gavani Path once (was FLAG_UNUSED_0x4D2)
#define FLAG_ITEM_ROUTE408_SPLASH_PLATE                             0x4D3 // Tiksi item ball (was FLAG_UNUSED_0x4D3)
#define FLAG_ITEM_ROUTE408_RARE_CANDY                               0x4D4 // Tiksi item ball (was FLAG_UNUSED_0x4D4)
#define FLAG_ITEM_ROUTE408_COMET_SHARD                              0x4D5 // Tiksi item ball (was FLAG_UNUSED_0x4D5)
#define FLAG_ITEM_ROUTE408_MAX_ELIXIR                               0x4D6 // Tiksi item ball (was FLAG_UNUSED_0x4D6)
#define FLAG_ITEM_ROUTE409_ICICLE_PLATE                             0x4D7 // Tiksi item ball (was FLAG_UNUSED_0x4D7)
#define FLAG_ITEM_ROUTE409_ICE_STONE                                0x4D8 // Tiksi item ball (was FLAG_UNUSED_0x4D8)
#define FLAG_ITEM_ROUTE409_FULL_RESTORE                             0x4D9 // Tiksi item ball (was FLAG_UNUSED_0x4D9)
#define FLAG_ITEM_FRIGO_CAVE_RARE_CANDY                             0x4DA // Tiksi item ball (was FLAG_UNUSED_0x4DA)
#define FLAG_ITEM_FRIGO_CAVE_NEVER_MELT_ICE                         0x4DB // Tiksi item ball (was FLAG_UNUSED_0x4DB)
#define FLAG_ITEM_FRIGO_CAVE_WEAKNESS_POLICY                        0x4DC // Tiksi item ball (was FLAG_UNUSED_0x4DC)
#define FLAG_ITEM_FRIGO_CAVE_PP_MAX                                 0x4DD // Tiksi item ball (was FLAG_UNUSED_0x4DD)
#define FLAG_RECEIVED_CHARCOAL_ROUTE408                             0x4DE // Given by the people in the last house on Route 408 (was FLAG_UNUSED_0x4DE)
#define FLAG_ITEM_MT_DRAKE_2F_COMET_SHARD                           0x4DF // Tiksi item ball (was FLAG_UNUSED_0x4DF)
#define FLAG_ITEM_MT_DRAKE_2F_FULL_RESTORE                          0x4E0 // Tiksi item ball (was FLAG_UNUSED_0x4E0)
#define FLAG_ITEM_MT_DRAKE_3F_PP_MAX                                0x4E1 // Tiksi item ball (was FLAG_UNUSED_0x4E1)
#define FLAG_ITEM_MT_DRAKE_4F_RARE_CANDY                            0x4E2 // Tiksi item ball (was FLAG_UNUSED_0x4E2)
#define FLAG_ITEM_MT_DRAKE_4F_DRACO_PLATE                           0x4E3 // Tiksi item ball (was FLAG_UNUSED_0x4E3)
#define FLAG_ITEM_TIKSI_TEMPLE_MAX_REVIVE                           0x4E4 // Tiksi item ball (was FLAG_UNUSED_0x4E4)
#define FLAG_ITEM_TANOBY_DELTA_ADAMANT_ORB                          0x4E5 // Tiksi item ball (was FLAG_UNUSED_0x4E5)
#define FLAG_ITEM_TANOBY_DELTA_LUSTROUS_ORB                         0x4E6 // Tiksi item ball (was FLAG_UNUSED_0x4E6)
#define FLAG_ITEM_TANOBY_DELTA_GRISEOUS_ORB                         0x4E7 // Tiksi item ball (was FLAG_UNUSED_0x4E7)
#define FLAG_ITEM_TANOBY_DELTA_DESTINY_KNOT                         0x4E8 // Tiksi item ball (was FLAG_UNUSED_0x4E8)
#define FLAG_ITEM_ROUTE410_MAX_ELIXIR                               0x4E9 // Tiksi item ball (was FLAG_UNUSED_0x4E9)
#define FLAG_ITEM_ROUTE410_LEAF_STONE                               0x4EA // Tiksi item ball (was FLAG_UNUSED_0x4EA)
#define FLAG_ITEM_MT_DRAKE_B1F_BIG_NUGGET                           0x4EB // Tiksi item ball (was FLAG_UNUSED_0x4EB)
#define FLAG_ITEM_MT_DRAKE_B1F_FLAME_PLATE                          0x4EC // Tiksi item ball (was FLAG_UNUSED_0x4EC)
#define FLAG_ITEM_MT_DRAKE_B1F_MAGMARIZER                           0x4ED // Tiksi item ball (was FLAG_UNUSED_0x4ED)
#define FLAG_ITEM_LAKE_RASA_SOOTHE_BELL                             0x4EE // Tiksi item ball (was FLAG_UNUSED_0x4EE)
#define FLAG_ITEM_LAKE_INGAT_WISE_GLASSES                           0x4EF // Tiksi item ball (was FLAG_UNUSED_0x4EF)

#define FLAG_DEFEATED_RUSTBORO_GYM                                  0x4F0
#define FLAG_DEFEATED_DEWFORD_GYM                                   0x4F1
#define FLAG_DEFEATED_MAUVILLE_GYM                                  0x4F2 // FREE
#define FLAG_DEFEATED_LAVARIDGE_GYM                                 0x4F3
#define FLAG_DEFEATED_PETALBURG_GYM                                 0x4F4
#define FLAG_DEFEATED_FORTREE_GYM                                   0x4F5 // FREE
#define FLAG_DEFEATED_MOSSDEEP_GYM                                  0x4F6
#define FLAG_DEFEATED_SOOTOPOLIS_GYM                                0x4F7
#define FLAG_DEFEATED_METEOR_FALLS_STEVEN                           0x4F8

#define FLAG_TIKSI_RACE_WON                                         0x4F9 // Orchid G11: beat Bram's old Sneasler up Base Camp's practice wall (was FLAG_UNUSED_0x4F9)
#define FLAG_TIKSI_RACE_RECORD                                      0x4FA // Orchid G11: beat her again, when she went all out (was FLAG_UNUSED_0x4FA)

#define FLAG_DEFEATED_ELITE_4_SIDNEY                                0x4FB
#define FLAG_DEFEATED_ELITE_4_PHOEBE                                0x4FC
#define FLAG_DEFEATED_ELITE_4_GLACIA                                0x4FD
#define FLAG_DEFEATED_ELITE_4_DRAKE                                 0x4FE

#define FLAG_UNUSED_0x4FF                                           0x4FF // Unused Flag

// Trainer Flags
// Trainer flags occupy 0x500 - 0x85F, the last 9 of which are unused
// See constants/opponents.h. The values there + FLAG_TRAINER_FLAG_START are the flag IDs

#define TRAINER_FLAGS_START                                         0x500
#define TRAINER_FLAGS_END                                           (TRAINER_FLAGS_START + MAX_TRAINERS_COUNT - 1) // 0x85F

// System Flags

#define SYSTEM_FLAGS                                   (TRAINER_FLAGS_END + 1) // 0x860

#define FLAG_SYS_POKEMON_GET                         (SYSTEM_FLAGS + 0x0) // FLAG_0x860
#define FLAG_SYS_POKEDEX_GET                         (SYSTEM_FLAGS + 0x1)
#define FLAG_SYS_POKENAV_GET                         (SYSTEM_FLAGS + 0x2)
#define FLAG_SYS_ROTOM_PHONE_GET                     FLAG_SYS_POKENAV_GET // Orchid: has the Rotom Phone (set on arriving in Tosa Port); quests also need FLAG_SYS_PHONE_ACTIVE
#define FLAG_SYS_PHONE_ACTIVE                        (SYSTEM_FLAGS + 0x3) // Rotom Phone apps online (off = X-eyed Rotom, clock only)
#define FLAG_SYS_GAME_CLEAR                          (SYSTEM_FLAGS + 0x4)
#define FLAG_SYS_CHAT_USED                           (SYSTEM_FLAGS + 0x5)
#define FLAG_UNLOCKED_TRENDY_SAYINGS                 (SYSTEM_FLAGS + 0x6)

// Badges
#define FLAG_BADGE01_GET                      (SYSTEM_FLAGS + 0x7)
#define FLAG_BADGE02_GET                      (SYSTEM_FLAGS + 0x8)
#define FLAG_BADGE03_GET                      (SYSTEM_FLAGS + 0x9)
#define FLAG_BADGE04_GET                      (SYSTEM_FLAGS + 0xA)
#define FLAG_BADGE05_GET                      (SYSTEM_FLAGS + 0xB)
#define FLAG_BADGE06_GET                      (SYSTEM_FLAGS + 0xC)
#define FLAG_BADGE07_GET                      (SYSTEM_FLAGS + 0xD)
#define FLAG_BADGE08_GET                      (SYSTEM_FLAGS + 0xE)
#define NUM_BADGES                            (1 + FLAG_BADGE08_GET - FLAG_BADGE01_GET)

// Towns and Cities
#define FLAG_VISITED_TOSA_PORT              (SYSTEM_FLAGS + 0xF)
#define FLAG_VISITED_TELOK_TOWN                    (SYSTEM_FLAGS + 0x10)
#define FLAG_VISITED_DEWFORD_TOWN                   (SYSTEM_FLAGS + 0x11)
#define FLAG_VISITED_LAVARIDGE_TOWN                 (SYSTEM_FLAGS + 0x12)
#define FLAG_VISITED_FALLARBOR_TOWN                 (SYSTEM_FLAGS + 0x13)
#define FLAG_VISITED_VERDANTURF_TOWN                (SYSTEM_FLAGS + 0x14)
#define FLAG_VISITED_PACIFIDLOG_TOWN                (SYSTEM_FLAGS + 0x15)
#define FLAG_VISITED_PETALBURG_CITY                 (SYSTEM_FLAGS + 0x16)
#define FLAG_VISITED_SLATEPORT_CITY                 (SYSTEM_FLAGS + 0x17)
#define FLAG_VISITED_MAUVILLE_CITY                  (SYSTEM_FLAGS + 0x18)
#define FLAG_VISITED_RUSTBORO_CITY                  (SYSTEM_FLAGS + 0x19)
#define FLAG_VISITED_FORTREE_CITY                   (SYSTEM_FLAGS + 0x1A)
#define FLAG_VISITED_LILYCOVE_CITY                  (SYSTEM_FLAGS + 0x1B)
#define FLAG_VISITED_MOSSDEEP_CITY                  (SYSTEM_FLAGS + 0x1C)
#define FLAG_VISITED_SOOTOPOLIS_CITY                (SYSTEM_FLAGS + 0x1D)
#define FLAG_VISITED_EVER_GRANDE_CITY               (SYSTEM_FLAGS + 0x1E)
// Orchid: Tosa towns with no Hoenn section to inherit, on the flags of Hoenn towns that are gone
#define FLAG_VISITED_BURA_CITY                      FLAG_VISITED_DEWFORD_TOWN
#define FLAG_VISITED_FABER_TOWN                     FLAG_VISITED_LAVARIDGE_TOWN
#define FLAG_VISITED_PINESTAMP_TOWN                 FLAG_VISITED_FALLARBOR_TOWN
#define FLAG_VISITED_WAVEBREAK_TOWN                 FLAG_VISITED_VERDANTURF_TOWN
#define FLAG_VISITED_POKETOPIA_GATE                 FLAG_VISITED_PACIFIDLOG_TOWN

#define FLAG_IS_CHAMPION                            (SYSTEM_FLAGS + 0x1F) // Seems to be related to linking.
#define FLAG_NURSE_UNION_ROOM_REMINDER              (SYSTEM_FLAGS + 0x20)

#define FLAG_VISITED_TIKSI                          (SYSTEM_FLAGS + 0x21) // Orchid: set on first entry to any Tiksi map (or by script); unlocks L/R region switch in the phone MAP
#define FLAG_VISITED_TANGLYN_TOWN                   (SYSTEM_FLAGS + 0x22) // Orchid: Tiksi fly point (set by the town map script)
#define FLAG_VISITED_DRAKE_BASE_CAMP                (SYSTEM_FLAGS + 0x23) // Orchid: Tiksi fly point (set by the town map script)
#define FLAG_VISITED_UBE_CITY                       (SYSTEM_FLAGS + 0x24) // Orchid: Tiksi fly point (set by the town map script)
#define FLAG_VISITED_FURONG_VILLAGE                 (SYSTEM_FLAGS + 0x25) // Orchid: Tiksi fly point (set by the town map script)
#define FLAG_HIDE_REGIELEKI                         (SYSTEM_FLAGS + 0x26) // Orchid: Tiksi Regi cave (gen_tiksi_maps.py)
#define FLAG_HIDE_REGIDRAGO                         (SYSTEM_FLAGS + 0x27) // Orchid: Tiksi Regi cave (gen_tiksi_maps.py)

#define FLAG_SYS_USE_FLASH                          (SYSTEM_FLAGS + 0x28)
#define FLAG_SYS_USE_STRENGTH                       (SYSTEM_FLAGS + 0x29)
// Sets abnormal weather on maps that check for it
#define FLAG_SYS_WEATHER_CTRL                       (SYSTEM_FLAGS + 0x2A)
#define FLAG_SYS_CYCLING_ROAD                       (SYSTEM_FLAGS + 0x2B)
#define FLAG_SYS_SAFARI_MODE                        (SYSTEM_FLAGS + 0x2C)
#define FLAG_SYS_CRUISE_MODE                        (SYSTEM_FLAGS + 0x2D)

#define FLAG_DEFEATED_REGIELEKI                     (SYSTEM_FLAGS + 0x2E) // Orchid: Tiksi Regi cave (gen_tiksi_maps.py)
#define FLAG_DEFEATED_REGIDRAGO                     (SYSTEM_FLAGS + 0x2F) // Orchid: Tiksi Regi cave (gen_tiksi_maps.py)

#define FLAG_SYS_TV_HOME                            (SYSTEM_FLAGS + 0x30)
#define FLAG_SYS_TV_WATCH                           (SYSTEM_FLAGS + 0x31)
#define FLAG_SYS_TV_START                           (SYSTEM_FLAGS + 0x32)
#define FLAG_SYS_CHANGED_DEWFORD_TREND              (SYSTEM_FLAGS + 0x33)
#define FLAG_SYS_MIX_RECORD                         (SYSTEM_FLAGS + 0x34)
#define FLAG_SYS_CLOCK_SET                          (SYSTEM_FLAGS + 0x35)
#define FLAG_SYS_NATIONAL_DEX                       (SYSTEM_FLAGS + 0x36)
#define FLAG_SYS_CAVE_SHIP                          (SYSTEM_FLAGS + 0x37) // Unused Flag, leftover from R/S debug, presumably used by Emerald's debug too
#define FLAG_SYS_CAVE_WONDER                        (SYSTEM_FLAGS + 0x38) // Unused Flag, same as above
#define FLAG_SYS_CAVE_BATTLE                        (SYSTEM_FLAGS + 0x39) // Unused Flag, same as above
#define FLAG_SYS_SHOAL_TIDE                         (SYSTEM_FLAGS + 0x3A)
#define FLAG_SYS_RIBBON_GET                         (SYSTEM_FLAGS + 0x3B)

#define FLAG_LANDMARK_FLOWER_SHOP                   (SYSTEM_FLAGS + 0x3C)
#define FLAG_LANDMARK_MR_BRINEY_HOUSE               (SYSTEM_FLAGS + 0x3D)
#define FLAG_LANDMARK_ABANDONED_SHIP                (SYSTEM_FLAGS + 0x3E)
#define FLAG_LANDMARK_SEASHORE_HOUSE                (SYSTEM_FLAGS + 0x3F)
#define FLAG_LANDMARK_NEW_MAUVILLE                  (SYSTEM_FLAGS + 0x40)
#define FLAG_LANDMARK_OLD_LADY_REST_SHOP            (SYSTEM_FLAGS + 0x41)
#define FLAG_LANDMARK_TRICK_HOUSE                   (SYSTEM_FLAGS + 0x42)
#define FLAG_LANDMARK_WINSTRATE_FAMILY              (SYSTEM_FLAGS + 0x43)
#define FLAG_LANDMARK_GLASS_WORKSHOP                (SYSTEM_FLAGS + 0x44)
#define FLAG_LANDMARK_LANETTES_HOUSE                (SYSTEM_FLAGS + 0x45)
#define FLAG_LANDMARK_POKEMON_DAYCARE               (SYSTEM_FLAGS + 0x46)
#define FLAG_LANDMARK_SEAFLOOR_CAVERN               (SYSTEM_FLAGS + 0x47)
#define FLAG_LANDMARK_BATTLE_FRONTIER               (SYSTEM_FLAGS + 0x48)
#define FLAG_LANDMARK_SOUTHERN_ISLAND               (SYSTEM_FLAGS + 0x49)
#define FLAG_LANDMARK_FIERY_PATH                    (SYSTEM_FLAGS + 0x4A)

#define FLAG_SYS_PC_LANETTE                         (SYSTEM_FLAGS + 0x4B)
#define FLAG_SYS_MYSTERY_EVENT_ENABLE               (SYSTEM_FLAGS + 0x4C)
#define FLAG_SYS_ENC_UP_ITEM                        (SYSTEM_FLAGS + 0x4D)
#define FLAG_SYS_ENC_DOWN_ITEM                      (SYSTEM_FLAGS + 0x4E)
#define FLAG_SYS_BRAILLE_DIG                        (SYSTEM_FLAGS + 0x4F)
#define FLAG_SYS_REGIROCK_PUZZLE_COMPLETED          (SYSTEM_FLAGS + 0x50)
#define FLAG_SYS_BRAILLE_REGICE_COMPLETED           (SYSTEM_FLAGS + 0x51)
#define FLAG_SYS_REGISTEEL_PUZZLE_COMPLETED         (SYSTEM_FLAGS + 0x52)
#define FLAG_ENABLE_SHIP_SOUTHERN_ISLAND            (SYSTEM_FLAGS + 0x53)

#define FLAG_LANDMARK_POKEMON_LEAGUE                (SYSTEM_FLAGS + 0x54)
#define FLAG_LANDMARK_ISLAND_CAVE                   (SYSTEM_FLAGS + 0x55)
#define FLAG_LANDMARK_DESERT_RUINS                  (SYSTEM_FLAGS + 0x56)
#define FLAG_LANDMARK_FOSSIL_MANIACS_HOUSE          (SYSTEM_FLAGS + 0x57)
#define FLAG_LANDMARK_SCORCHED_SLAB                 (SYSTEM_FLAGS + 0x58)
#define FLAG_LANDMARK_ANCIENT_TOMB                  (SYSTEM_FLAGS + 0x59)
#define FLAG_LANDMARK_TUNNELERS_REST_HOUSE          (SYSTEM_FLAGS + 0x5A)
#define FLAG_LANDMARK_HUNTERS_HOUSE                 (SYSTEM_FLAGS + 0x5B)
#define FLAG_LANDMARK_SEALED_CHAMBER                (SYSTEM_FLAGS + 0x5C)

#define FLAG_SYS_TV_LATIAS_LATIOS                   (SYSTEM_FLAGS + 0x5D)

#define FLAG_LANDMARK_SKY_PILLAR                    (SYSTEM_FLAGS + 0x5E)

#define FLAG_SYS_SHOAL_ITEM                         (SYSTEM_FLAGS + 0x5F)
#define FLAG_SYS_B_DASH                             (SYSTEM_FLAGS + 0x60) // RECEIVED Running Shoes
#define FLAG_SYS_CTRL_OBJ_DELETE                    (SYSTEM_FLAGS + 0x61)
#define FLAG_SYS_RESET_RTC_ENABLE                   (SYSTEM_FLAGS + 0x62)

#define FLAG_LANDMARK_BERRY_MASTERS_HOUSE           (SYSTEM_FLAGS + 0x63)

#define FLAG_SYS_TOWER_SILVER                       (SYSTEM_FLAGS + 0x64)
#define FLAG_SYS_TOWER_GOLD                         (SYSTEM_FLAGS + 0x65)
#define FLAG_SYS_DOME_SILVER                        (SYSTEM_FLAGS + 0x66)
#define FLAG_SYS_DOME_GOLD                          (SYSTEM_FLAGS + 0x67)
#define FLAG_SYS_PALACE_SILVER                      (SYSTEM_FLAGS + 0x68)
#define FLAG_SYS_PALACE_GOLD                        (SYSTEM_FLAGS + 0x69)
#define FLAG_SYS_ARENA_SILVER                       (SYSTEM_FLAGS + 0x6A)
#define FLAG_SYS_ARENA_GOLD                         (SYSTEM_FLAGS + 0x6B)
#define FLAG_SYS_FACTORY_SILVER                     (SYSTEM_FLAGS + 0x6C)
#define FLAG_SYS_FACTORY_GOLD                       (SYSTEM_FLAGS + 0x6D)
#define FLAG_SYS_PIKE_SILVER                        (SYSTEM_FLAGS + 0x6E)
#define FLAG_SYS_PIKE_GOLD                          (SYSTEM_FLAGS + 0x6F)
#define FLAG_SYS_PYRAMID_SILVER                     (SYSTEM_FLAGS + 0x70)
#define FLAG_SYS_PYRAMID_GOLD                       (SYSTEM_FLAGS + 0x71)
#define FLAG_SYS_FRONTIER_PASS                      (SYSTEM_FLAGS + 0x72)

#define FLAG_MAP_SCRIPT_CHECKED_DEOXYS              (SYSTEM_FLAGS + 0x73)
#define FLAG_DEOXYS_ROCK_COMPLETE                   (SYSTEM_FLAGS + 0x74)
#define FLAG_ENABLE_SHIP_BIRTH_ISLAND               (SYSTEM_FLAGS + 0x75)
#define FLAG_ENABLE_SHIP_FARAWAY_ISLAND             (SYSTEM_FLAGS + 0x76)

#define FLAG_SHOWN_BOX_WAS_FULL_MESSAGE             (SYSTEM_FLAGS + 0x77)

#define FLAG_ARRIVED_ON_FARAWAY_ISLAND              (SYSTEM_FLAGS + 0x78)
#define FLAG_ARRIVED_AT_MARINE_CAVE_EMERGE_SPOT     (SYSTEM_FLAGS + 0x79)
#define FLAG_ARRIVED_AT_TERRA_CAVE_ENTRANCE         (SYSTEM_FLAGS + 0x7A)

#define FLAG_SYS_MYSTERY_GIFT_ENABLE                (SYSTEM_FLAGS + 0x7B)

#define FLAG_ENTERED_MIRAGE_TOWER                   (SYSTEM_FLAGS + 0x7C)
#define FLAG_LANDMARK_ALTERING_CAVE                 (SYSTEM_FLAGS + 0x7D)
#define FLAG_LANDMARK_DESERT_UNDERPASS              (SYSTEM_FLAGS + 0x7E)
#define FLAG_LANDMARK_ARTISAN_CAVE                  (SYSTEM_FLAGS + 0x7F)
#define FLAG_ENABLE_SHIP_NAVEL_ROCK                 (SYSTEM_FLAGS + 0x80)
#define FLAG_ARRIVED_AT_NAVEL_ROCK                  (SYSTEM_FLAGS + 0x81)
#define FLAG_LANDMARK_TRAINER_HILL                  (SYSTEM_FLAGS + 0x82)

#define FLAG_UNUSED_0x8E3                           (SYSTEM_FLAGS + 0x83) // Unused Flag

#define FLAG_RECEIVED_POKEDEX_FROM_BIRCH            (SYSTEM_FLAGS + 0x84)

#define FLAG_SYS_TIKSI_STORY_CLEAR                  (SYSTEM_FLAGS + 0x85) // Orchid: Tiksi subplot finished (final villain beaten on Mt. Drake); trainer card star
#define FLAG_UNUSED_0x8E6                           (SYSTEM_FLAGS + 0x86) // Unused Flag
#define FLAG_UNUSED_0x8E7                           (SYSTEM_FLAGS + 0x87) // Unused Flag
#define FLAG_UNUSED_0x8E8                           (SYSTEM_FLAGS + 0x88) // Unused Flag
#define FLAG_UNUSED_0x8E9                           (SYSTEM_FLAGS + 0x89) // Unused Flag
#define FLAG_UNUSED_0x8EA                           (SYSTEM_FLAGS + 0x8A) // Unused Flag
#define FLAG_UNUSED_0x8EB                           (SYSTEM_FLAGS + 0x8B) // Unused Flag
#define FLAG_UNUSED_0x8EC                           (SYSTEM_FLAGS + 0x8C) // Unused Flag
#define FLAG_UNUSED_0x8ED                           (SYSTEM_FLAGS + 0x8D) // Unused Flag
#define FLAG_UNUSED_0x8EE                           (SYSTEM_FLAGS + 0x8E) // Unused Flag
#define FLAG_TANOBY_TIME                            (SYSTEM_FLAGS + 0x8F) // Tanoby Delta: the first chamber has been answered (was FLAG_UNUSED_0x8EF)
#define FLAG_TANOBY_SPACE                           (SYSTEM_FLAGS + 0x90) // Tanoby Delta: the second chamber (was FLAG_UNUSED_0x8F0)
#define FLAG_TANOBY_VOID                            (SYSTEM_FLAGS + 0x91) // Tanoby Delta: the third chamber (was FLAG_UNUSED_0x8F1)
#define FLAG_TANOBY_HEART                           (SYSTEM_FLAGS + 0x92) // Tanoby Delta: the fourth chamber (was FLAG_UNUSED_0x8F2)
#define FLAG_TANOBY_ORIGIN                          (SYSTEM_FLAGS + 0x93) // Tanoby Delta: the middle chamber (was FLAG_UNUSED_0x8F3)
#define FLAG_TANOBY_CHAMBER_OF_ORIGIN               (SYSTEM_FLAGS + 0x94) // Tanoby Delta: the Chamber of Origin is open (was FLAG_UNUSED_0x8F4)
#define FLAG_CAUGHT_DIALGA                          (SYSTEM_FLAGS + 0x95) // Tanoby Delta (was FLAG_UNUSED_0x8F5)
#define FLAG_CAUGHT_PALKIA                          (SYSTEM_FLAGS + 0x96) // Tanoby Delta (was FLAG_UNUSED_0x8F6)
#define FLAG_CAUGHT_GIRATINA                        (SYSTEM_FLAGS + 0x97) // Tanoby Delta (was FLAG_UNUSED_0x8F7)
#define FLAG_CAUGHT_ARCEUS                          (SYSTEM_FLAGS + 0x98) // Tanoby Delta. Also hides it (was FLAG_UNUSED_0x8F8)
#define FLAG_UNOWN_REPORT_10                        (SYSTEM_FLAGS + 0x99) // Tanoby Delta: paid for ten letters (was FLAG_UNUSED_0x8F9)
#define FLAG_UNOWN_REPORT_20                        (SYSTEM_FLAGS + 0x9A) // Tanoby Delta: paid for twenty letters (was FLAG_UNUSED_0x8FA)
#define FLAG_UNOWN_REPORT_28                        (SYSTEM_FLAGS + 0x9B) // Tanoby Delta: paid for every letter (was FLAG_UNUSED_0x8FB)
#define FLAG_SEVII_ARC_FINISHED                     (SYSTEM_FLAGS + 0x9C) // Set when the Sevii League's story ends (S10, docs/orchid/sevii.md): Tanoby Delta reads it for Palkia (was FLAG_UNUSED_0x8FC)
#define FLAG_CAUGHT_HEATRAN                         (SYSTEM_FLAGS + 0x9D) // Tiksi phase 10: caught, so it never comes back (was FLAG_UNUSED_0x8FD)
#define FLAG_CAUGHT_MESPRIT                         (SYSTEM_FLAGS + 0x9E) // Tiksi phase 10: caught, so it never comes back (was FLAG_UNUSED_0x8FE)
#define FLAG_CAUGHT_UXIE                            (SYSTEM_FLAGS + 0x9F) // Tiksi phase 10: caught, so it never comes back (was FLAG_UNUSED_0x8FF)
#define FLAG_CAUGHT_AZELF                           (SYSTEM_FLAGS + 0xA0) // Tiksi phase 10: caught, so it never comes back (was FLAG_UNUSED_0x900)
#define FLAG_ITEM_LAKE_TEKAD_MUSCLE_BAND            (SYSTEM_FLAGS + 0xA1) // Tiksi item ball (was FLAG_UNUSED_0x901)
#define FLAG_ITEM_TUNNELS_EARTH_PLATE               (SYSTEM_FLAGS + 0xA2) // Tiksi item ball (was FLAG_UNUSED_0x902)
#define FLAG_ITEM_TUNNELS_ABILITY_CAPSULE           (SYSTEM_FLAGS + 0xA3) // Tiksi item ball (was FLAG_UNUSED_0x903)
#define FLAG_ITEM_TUNNELS_PP_MAX                    (SYSTEM_FLAGS + 0xA4) // Tiksi item ball (was FLAG_UNUSED_0x904)
#define FLAG_ITEM_TUNNELS_RARE_CANDY                (SYSTEM_FLAGS + 0xA5) // Tiksi item ball (was FLAG_UNUSED_0x905)
#define FLAG_ITEM_TUNNELS_OVAL_STONE                (SYSTEM_FLAGS + 0xA6) // Tiksi item ball (was FLAG_UNUSED_0x906)
#define FLAG_ITEM_QUIET_COVE_SHINY_STONE            (SYSTEM_FLAGS + 0xA7) // Tiksi item ball (was FLAG_UNUSED_0x907)
#define FLAG_ITEM_QUIET_COVE_DREAD_PLATE            (SYSTEM_FLAGS + 0xA8) // Tiksi item ball (was FLAG_UNUSED_0x908)
#define FLAG_ITEM_QUIET_COVE_PP_MAX                 (SYSTEM_FLAGS + 0xA9) // Tiksi item ball (was FLAG_UNUSED_0x909)
#define FLAG_UNUSED_0x90A                           (SYSTEM_FLAGS + 0xAA) // Unused Flag
#define FLAG_UNUSED_0x90B                           (SYSTEM_FLAGS + 0xAB) // Unused Flag
#define FLAG_UNUSED_0x90C                           (SYSTEM_FLAGS + 0xAC) // Unused Flag
#define FLAG_UNUSED_0x90D                           (SYSTEM_FLAGS + 0xAD) // Unused Flag
#define FLAG_UNUSED_0x90E                           (SYSTEM_FLAGS + 0xAE) // Unused Flag
#define FLAG_UNUSED_0x90F                           (SYSTEM_FLAGS + 0xAF) // Unused Flag
#define FLAG_UNUSED_0x910                           (SYSTEM_FLAGS + 0xB0) // Unused Flag
#define FLAG_UNUSED_0x911                           (SYSTEM_FLAGS + 0xB1) // Unused Flag
#define FLAG_UNUSED_0x912                           (SYSTEM_FLAGS + 0xB2) // Unused Flag
#define FLAG_UNUSED_0x913                           (SYSTEM_FLAGS + 0xB3) // Unused Flag
#define FLAG_UNUSED_0x914                           (SYSTEM_FLAGS + 0xB4) // Unused Flag
#define FLAG_UNUSED_0x915                           (SYSTEM_FLAGS + 0xB5) // Unused Flag
#define FLAG_UNUSED_0x916                           (SYSTEM_FLAGS + 0xB6) // Unused Flag
#define FLAG_UNUSED_0x917                           (SYSTEM_FLAGS + 0xB7) // Unused Flag
#define FLAG_UNUSED_0x918                           (SYSTEM_FLAGS + 0xB8) // Unused Flag
#define FLAG_UNUSED_0x919                           (SYSTEM_FLAGS + 0xB9) // Unused Flag
#define FLAG_UNUSED_0x91A                           (SYSTEM_FLAGS + 0xBA) // Unused Flag
#define FLAG_UNUSED_0x91B                           (SYSTEM_FLAGS + 0xBB) // Unused Flag
#define FLAG_UNUSED_0x91C                           (SYSTEM_FLAGS + 0xBC) // Unused Flag
#define FLAG_UNUSED_0x91D                           (SYSTEM_FLAGS + 0xBD) // Unused Flag
#define FLAG_UNUSED_0x91E                           (SYSTEM_FLAGS + 0xBE) // Unused Flag
#define FLAG_UNUSED_0x91F                           (SYSTEM_FLAGS + 0xBF) // Unused Flag

// Daily Flags
// These flags are cleared once per day
// The start and end are byte-aligned because the flags are cleared in byte increments
#define DAILY_FLAGS_START                           (FLAG_UNUSED_0x91F + (8 - FLAG_UNUSED_0x91F % 8))
#define FLAG_UNUSED_0x920                           (DAILY_FLAGS_START + 0x0)  // Unused Flag
#define FLAG_DAILY_CONTEST_LOBBY_RECEIVED_BERRY     (DAILY_FLAGS_START + 0x1)
#define FLAG_DAILY_SECRET_BASE                      (DAILY_FLAGS_START + 0x2)
#define FLAG_DAILY_GALANGAL_HEAL_POWDER     (DAILY_FLAGS_START + 0x3)  // Galangal Forest: the root gatherer's Heal Powder (was FLAG_UNUSED_0x923)
#define FLAG_UNUSED_0x924                           (DAILY_FLAGS_START + 0x4)  // Unused Flag
#define FLAG_UNUSED_0x925                           (DAILY_FLAGS_START + 0x5)  // Unused Flag
#define FLAG_UNUSED_0x926                           (DAILY_FLAGS_START + 0x6)  // Unused Flag
#define FLAG_UNUSED_0x927                           (DAILY_FLAGS_START + 0x7)  // Unused Flag
#define FLAG_UNUSED_0x928                           (DAILY_FLAGS_START + 0x8)  // Unused Flag
#define FLAG_UNUSED_0x929                           (DAILY_FLAGS_START + 0x9)  // Unused Flag
#define FLAG_DAILY_PICKED_LOTO_TICKET               (DAILY_FLAGS_START + 0xA)
#define FLAG_DAILY_ROUTE_114_RECEIVED_BERRY         (DAILY_FLAGS_START + 0xB)
#define FLAG_DAILY_ROUTE_111_RECEIVED_BERRY         (DAILY_FLAGS_START + 0xC)
#define FLAG_DAILY_BERRY_MASTER_RECEIVED_BERRY      (DAILY_FLAGS_START + 0xD)
#define FLAG_DAILY_NIGHT_SAFARI_BERRY               (DAILY_FLAGS_START + 0xE)
#define FLAG_DAILY_LILYCOVE_RECEIVED_BERRY          (DAILY_FLAGS_START + 0xF)
#define FLAG_DAILY_FLOWER_SHOP_RECEIVED_BERRY       (DAILY_FLAGS_START + 0x10)
#define FLAG_DAILY_BERRY_MASTERS_WIFE               (DAILY_FLAGS_START + 0x11)
#define FLAG_DAILY_SOOTOPOLIS_RECEIVED_BERRY        (DAILY_FLAGS_START + 0x12)
#define FLAG_DAILY_BATTLE_RESORT_CAFE               (DAILY_FLAGS_START + 0x13) // Battle Resort café: today's guest has been beaten (was FLAG_UNUSED_0x933)
#define FLAG_DAILY_APPRENTICE_LEAVES                (DAILY_FLAGS_START + 0x14)

#define FLAG_DAILY_SYNDICATE_SPA                    (DAILY_FLAGS_START + 0x15) // Ribbon Syndicate: today's treatment (was FLAG_UNUSED_0x935)
#define FLAG_DAILY_TUNNELS_DUG_1                    (DAILY_FLAGS_START + 0x16) // The old tunnels: this rock has been dug out today (was FLAG_UNUSED_0x936)
#define FLAG_DAILY_TUNNELS_DUG_2                    (DAILY_FLAGS_START + 0x17) // The old tunnels: this rock has been dug out today (was FLAG_UNUSED_0x937)
#define FLAG_DAILY_TUNNELS_DUG_3                    (DAILY_FLAGS_START + 0x18) // The old tunnels: this rock has been dug out today (was FLAG_UNUSED_0x938)
#define FLAG_DAILY_TUNNELS_DUG_4                    (DAILY_FLAGS_START + 0x19) // The old tunnels: this rock has been dug out today (was FLAG_UNUSED_0x939)
#define FLAG_UNUSED_0x93A                           (DAILY_FLAGS_START + 0x1A) // Unused Flag
#define FLAG_UNUSED_0x93B                           (DAILY_FLAGS_START + 0x1B) // Unused Flag
#define FLAG_UNUSED_0x93C                           (DAILY_FLAGS_START + 0x1C) // Unused Flag
#define FLAG_UNUSED_0x93D                           (DAILY_FLAGS_START + 0x1D) // Unused Flag
#define FLAG_UNUSED_0x93E                           (DAILY_FLAGS_START + 0x1E) // Unused Flag
#define FLAG_UNUSED_0x93F                           (DAILY_FLAGS_START + 0x1F) // Unused Flag
#define FLAG_DAILY_TUNNELS_DUG_5                    (DAILY_FLAGS_START + 0x20) // The old tunnels: this rock has been dug out today (was FLAG_UNUSED_0x940)
#define FLAG_DAILY_TUNNELS_DUG_6                    (DAILY_FLAGS_START + 0x21) // The old tunnels: this rock has been dug out today (was FLAG_UNUSED_0x941)
#define FLAG_DAILY_TUNNELS_DUG_7                    (DAILY_FLAGS_START + 0x22) // The old tunnels: this rock has been dug out today (was FLAG_UNUSED_0x942)
#define FLAG_DAILY_TUNNELS_DUG_8                    (DAILY_FLAGS_START + 0x23) // The old tunnels: this rock has been dug out today (was FLAG_UNUSED_0x943)
#define FLAG_DAILY_TUNNELS_DUG_9                    (DAILY_FLAGS_START + 0x24) // The old tunnels: this rock has been dug out today (was FLAG_UNUSED_0x944)
#define FLAG_DAILY_TUNNELS_DUG_10                   (DAILY_FLAGS_START + 0x25) // The old tunnels: this rock has been dug out today (was FLAG_UNUSED_0x945)
#define FLAG_DAILY_TUNNELS_DUG_11                   (DAILY_FLAGS_START + 0x26) // The old tunnels: this rock has been dug out today (was FLAG_UNUSED_0x946)
#define FLAG_DAILY_TUNNELS_DUG_12                   (DAILY_FLAGS_START + 0x27) // The old tunnels: this rock has been dug out today (was FLAG_UNUSED_0x947)
#define FLAG_DAILY_GUARDIAN_REMATCH                 (DAILY_FLAGS_START + 0x28) // Drake Base Camp: the Guardian in camp has battled today (was FLAG_UNUSED_0x948)
#define FLAG_DAILY_REMATCH_HANA                     (DAILY_FLAGS_START + 0x29) // G6: beaten Hana again today (was FLAG_UNUSED_0x949)
#define FLAG_DAILY_REMATCH_MERU                     (DAILY_FLAGS_START + 0x2A) // G6: beaten Meru again today (was FLAG_UNUSED_0x94A)
#define FLAG_DAILY_REMATCH_MARIA                    (DAILY_FLAGS_START + 0x2B) // G6: beaten Maria again today (was FLAG_UNUSED_0x94B)
#define FLAG_DAILY_REMATCH_TORK                     (DAILY_FLAGS_START + 0x2C) // G6: beaten Tork again today (was FLAG_UNUSED_0x94C)
#define FLAG_DAILY_REMATCH_MO                       (DAILY_FLAGS_START + 0x2D) // G6: beaten Mo again today (was FLAG_UNUSED_0x94D)
#define FLAG_DAILY_REMATCH_MARINA                   (DAILY_FLAGS_START + 0x2E) // G6: beaten Marina again today (was FLAG_UNUSED_0x94E)
#define FLAG_DAILY_REMATCH_LARRY                    (DAILY_FLAGS_START + 0x2F) // G6: beaten Larry again today (was FLAG_UNUSED_0x94F)
#define FLAG_DAILY_REMATCH_FREA                     (DAILY_FLAGS_START + 0x30) // G6: beaten Frea again today (was FLAG_UNUSED_0x950)
#define FLAG_UNUSED_0x951                           (DAILY_FLAGS_START + 0x31) // Unused Flag
#define FLAG_UNUSED_0x952                           (DAILY_FLAGS_START + 0x32) // Unused Flag
#define FLAG_UNUSED_0x953                           (DAILY_FLAGS_START + 0x33) // Unused Flag
#define FLAG_UNUSED_0x954                           (DAILY_FLAGS_START + 0x34) // Unused Flag
#define FLAG_UNUSED_0x955                           (DAILY_FLAGS_START + 0x35) // Unused Flag
#define FLAG_UNUSED_0x956                           (DAILY_FLAGS_START + 0x36) // Unused Flag
#define FLAG_UNUSED_0x957                           (DAILY_FLAGS_START + 0x37) // Unused Flag
#define FLAG_UNUSED_0x958                           (DAILY_FLAGS_START + 0x38) // Unused Flag
#define FLAG_UNUSED_0x959                           (DAILY_FLAGS_START + 0x39) // Unused Flag
#define FLAG_UNUSED_0x95A                           (DAILY_FLAGS_START + 0x3A) // Unused Flag
#define FLAG_UNUSED_0x95B                           (DAILY_FLAGS_START + 0x3B) // Unused Flag
#define FLAG_UNUSED_0x95C                           (DAILY_FLAGS_START + 0x3C) // Unused Flag
#define FLAG_UNUSED_0x95D                           (DAILY_FLAGS_START + 0x3D) // Unused Flag
#define FLAG_UNUSED_0x95E                           (DAILY_FLAGS_START + 0x3E) // Unused Flag
#define FLAG_UNUSED_0x95F                           (DAILY_FLAGS_START + 0x3F) // Unused Flag
#define DAILY_FLAGS_END                             (FLAG_UNUSED_0x95F + (7 - FLAG_UNUSED_0x95F % 8))
#define NUM_DAILY_FLAGS                             (DAILY_FLAGS_END - DAILY_FLAGS_START + 1)

#define FLAGS_COUNT (DAILY_FLAGS_END + 1)

// Special Flags (Stored in EWRAM (sSpecialFlags), not in the SaveBlock)
#define SPECIAL_FLAGS_START                     0x4000
#define FLAG_HIDE_MAP_NAME_POPUP                (SPECIAL_FLAGS_START + 0x0)
#define FLAG_DONT_TRANSITION_MUSIC              (SPECIAL_FLAGS_START + 0x1)
#define FLAG_ENABLE_MULTI_CORRIDOR_DOOR         (SPECIAL_FLAGS_START + 0x2)
#define FLAG_SPECIAL_FLAG_UNUSED_0x4003         (SPECIAL_FLAGS_START + 0x3) // Unused Flag
#define FLAG_STORING_ITEMS_IN_PYRAMID_BAG       (SPECIAL_FLAGS_START + 0x4)
#define FLAG_SAFE_FOLLOWER_MOVEMENT             (SPECIAL_FLAGS_START + 0x5) // When set, applymovement does not put the follower inside a pokeball
                                                                            // Also, scripted movements on the player will move follower(s), too
// FLAG_SPECIAL_FLAG_0x4005 - 0x407F also exist and are unused
#define SPECIAL_FLAGS_END                       (SPECIAL_FLAGS_START + 0x7F)
#define NUM_SPECIAL_FLAGS                       (SPECIAL_FLAGS_END - SPECIAL_FLAGS_START + 1)

// Temp flag aliases
#define FLAG_TEMP_SKIP_GABBY_INTERVIEW          FLAG_TEMP_1
#define FLAG_TEMP_REGICE_PUZZLE_STARTED         FLAG_TEMP_2
#define FLAG_TEMP_REGICE_PUZZLE_FAILED          FLAG_TEMP_3
#define FLAG_TEMP_HIDE_FOLLOWER                 FLAG_TEMP_E
#define FLAG_MOONGROVE_GYM_IN_BOAT              FLAG_TEMP_5 // Orchid: hides the moored rowboat while the player is in it
#define FLAG_TEMP_MARSH_LOW_TIDE                FLAG_TEMP_6 // Orchid: Moongrove Marsh, the tide as it was on the way in (src/moongrove_marsh.c)
#define FLAG_TEMP_HIDE_MIRAGE_ISLAND_BERRY_TREE FLAG_TEMP_11
#define FLAG_TEMP_INKA_HIDE_DARK                FLAG_TEMP_5 // Orchid: hides the people who are only about while Inka City is dark
#define FLAG_TEMP_DESALINATION_HIDE_HARU         FLAG_TEMP_5 // Orchid: hides Haru, and whoever else isn't there yet, at the Desalination Plant
#define FLAG_TEMP_DESALINATION_HIDE_CROWD        FLAG_TEMP_6 // Orchid: hides everybody who got out, until it's all over, and Haru's Xatu
#define FLAG_TEMP_DESALINATION_HIDE_MATT         FLAG_TEMP_7 // Orchid: the two of them have walked out of the boiler hall
#define FLAG_TEMP_DESALINATION_HIDE_COURTNEY     FLAG_TEMP_8
#define FLAG_TEMP_DESALINATION_HIDE_BUILDERS     FLAG_TEMP_9 // Orchid: hides the builders, who are only there while the plant is being rebuilt
#define FLAG_TEMP_DESALINATION_HIDE_VISITORS     FLAG_TEMP_A // Orchid: hides the people outside the rebuilt plant until it opens
#define FLAG_TEMP_RESORT_HIDE_PARTY             FLAG_TEMP_1 // Orchid: hides the guests at Villa de Pula's housewarming, set by src/villa.c
#define FLAG_TEMP_RESORT_HIDE_SENG              FLAG_TEMP_2 // Orchid: the same, and for anybody the player hasn't met
#define FLAG_TEMP_RESORT_HIDE_DENG              FLAG_TEMP_3
#define FLAG_TEMP_RESORT_HIDE_HARU              FLAG_TEMP_4
#define FLAG_TEMP_RESORT_HIDE_SHELLY            FLAG_TEMP_5
#define FLAG_TEMP_RESORT_HIDE_SYNDICATE         FLAG_TEMP_6 // Orchid: hides the people the Ribbon Syndicate brings to the terraces
#define FLAG_TEMP_RESORT_HIDE_CONTESTS          FLAG_TEMP_7 // Orchid: hides the people the contests bring, up there and on the beach
#define FLAG_TEMP_RESORT_HIDE_GUARDS            FLAG_TEMP_8 // Orchid: hides the villa's old guards in their new jobs, until Pak's gone
#define FLAG_TEMP_PINESTAMP_HIDE_MARKET         FLAG_TEMP_6 // Orchid: hides the market's sellers and shoppers while it is shut
#define FLAG_TEMP_PINESTAMP_HIDE_GARDENER      FLAG_TEMP_8 // Orchid: hides the flower lover until the player has a bed at the allotments
#define FLAG_TEMP_PINESTAMP_MARKET_OPEN         FLAG_TEMP_7 // Orchid: the market is set up; also hides the resident who sells there
#define FLAG_TEMP_PINESTAMP_HIDE_TYCOON         FLAG_TEMP_9 // Orchid: hides the tycoon on the green, where he makes his offer
#define FLAG_TEMP_PINESTAMP_HIDE_GRAND_TABLE    FLAG_TEMP_A // Orchid: hides his stall's people when it isn't trading
#define FLAG_TEMP_PINESTAMP_GRAND_TABLE_OPEN    FLAG_TEMP_B // Orchid: his stall is set up; also hides a resident, as only 16 characters fit
#define FLAG_TEMP_PINESTAMP_HIDE_SHOPPER        FLAG_TEMP_C // Orchid: hides one shopper while he's about, for the same reason
#define FLAG_TEMP_PINESTAMP_HIDE_KUEH           FLAG_TEMP_D // Orchid: hides the kueh seller while the market or the cart is shut
#define FLAG_TEMP_PINESTAMP_HIDE_SHOPPERS       FLAG_TEMP_F // Orchid: hides the other two shoppers, who make way for the festival's guests and the player's customers
#define FLAG_TEMP_PINESTAMP_FESTIVAL            FLAG_TEMP_10 // Orchid: the harvest festival is on; also hides the residents who've gone to it from their houses
#define FLAG_TEMP_PINESTAMP_HIDE_FESTIVAL       FLAG_TEMP_15 // Orchid: hides the festival's guests
#define FLAG_TEMP_PINESTAMP_HIDE_THANKS         FLAG_TEMP_16 // Orchid: hides the people at the gate, who thank the player at the first festival
#define FLAG_TEMP_PINESTAMP_HIDE_CUSTOMERS      FLAG_TEMP_17 // Orchid: hides the customers at the player's pitch until it opens
#define FLAG_TEMP_PINESTAMP_HIDE_CARMINE        FLAG_TEMP_13 // Orchid: hides Carmine in town when the mochi stall's packed up, and on the terraces when it isn't
#define FLAG_TEMP_KITAKAMI_HIDE_MOCHI           FLAG_TEMP_18 // Orchid: hides the purple mochi beside Carmine, unless she's about to say what it is
#define FLAG_TEMP_KITAKAMI_HIDE_FOUR            FLAG_TEMP_19 // Orchid: hides Pecharunt, Okidogi, Munkidori and Fezandipiti at the Aquifer, unless one of their scenes is on

// Orchid: who comes with the water petition (src/water_plant.c sets these in the maps it names, and nowhere else)
#define FLAG_TEMP_PETITION_HIDE_THANKS          FLAG_TEMP_1C // hides Quek and the Ranger in Timah City, who stay up to WATER_PLANT_BUILDING
#define FLAG_TEMP_PETITION_HIDE_CROWD           FLAG_TEMP_1D // hides everybody who's only there while people are signing
#define FLAG_TEMP_PETITION_HIDE_CLERK           FLAG_TEMP_1E // hides the clerk, who stays until the result has been read out
#define FLAG_TEMP_PETITION_HIDE_NOTABLE         FLAG_TEMP_1F // hides Meru, Palm or Hana: in town, or indoors while they're out
// Orchid: who's at Kantu Falls and in the North Tosa Reserve at each stage of the water plant. src/water_plant.c clears one and sets the rest
#define FLAG_TEMP_WATER_SITE_HIDE_1             FLAG_TEMP_11 // WATER_PLANT_PETITION
#define FLAG_TEMP_WATER_SITE_HIDE_2             FLAG_TEMP_12
#define FLAG_TEMP_WATER_SITE_HIDE_3             FLAG_TEMP_13
#define FLAG_TEMP_WATER_SITE_HIDE_4             FLAG_TEMP_14
#define FLAG_TEMP_WATER_SITE_HIDE_5             FLAG_TEMP_15
#define FLAG_TEMP_WATER_SITE_HIDE_6             FLAG_TEMP_16
#define FLAG_TEMP_WATER_SITE_HIDE_7             FLAG_TEMP_17 // WATER_PLANT_OPEN
#define FLAG_TEMP_KANTU_HIDE_HARU_BATTLE        FLAG_TEMP_8 // Orchid: hides Haru on the last islet, except between Tork's Badge and the warm river
#define FLAG_TEMP_ROUTE303_HIDE_SAGES           FLAG_TEMP_1 // Orchid: the sages queueing at Kantu Falls' gatehouse have gone in
#define FLAG_TEMP_KANTU_SPRING_HIDE_HELP        FLAG_TEMP_1  // Orchid: hides Meru and the two Rangers in Kantu Cave's Spring until Courtney is beaten (W6)
#define FLAG_TEMP_MARLIN_TURNED                 FLAG_TEMP_1  // Orchid: a Marlin Co. room's lever is pulled (Unit 4's belts turned round, W7); a map change puts it back

// FRLG flags

#define FLAG_HIDE_BULBASAUR_BALL                           0
#define FLAG_HIDE_SQUIRTLE_BALL                            0
#define FLAG_HIDE_CHARMANDER_BALL                          0
#define FLAG_HIDE_OAK_IN_HIS_LAB                           0
#define FLAG_HIDE_OAK_IN_PALLET_TOWN                       0
#define FLAG_HIDE_RIVAL_IN_LAB                             0
#define FLAG_HIDE_PEWTER_CITY_GYM_GUIDE                    0
#define FLAG_HIDE_DOME_FOSSIL                              0
#define FLAG_HIDE_HELIX_FOSSIL                             0
#define FLAG_HIDE_NUGGET_BRIDGE_ROCKET                     0
#define FLAG_HIDE_BILL_CLEFAIRY                            0
#define FLAG_HIDE_BILL_HUMAN_SEA_COTTAGE                   0
#define FLAG_HIDE_TOWER_FUJI                               0
#define FLAG_HIDE_POKEHOUSE_FUJI                           0
#define FLAG_HIDE_LIFT_KEY                                 0
#define FLAG_HIDE_SILPH_SCOPE                              0
#define FLAG_HIDE_HIDEOUT_GIOVANNI                         0
#define FLAG_HIDE_TOWN_MAP                                 0
#define FLAG_HIDE_POKEDEX                                  0
#define FLAG_HIDE_CERULEAN_ROCKET                          0
#define FLAG_HIDE_CERULEAN_RIVAL                           0
#define FLAG_HIDE_SS_ANNE_RIVAL                            0
#define FLAG_HIDE_SAFFRON_ROCKETS                          0
#define FLAG_HIDE_SAFFRON_CIVILIANS                        0
#define FLAG_HIDE_SEAFOAM_1F_BOULDER_1                     0
#define FLAG_HIDE_SEAFOAM_1F_BOULDER_2                     0
#define FLAG_HIDE_SEAFOAM_B1F_BOULDER_1                    0
#define FLAG_HIDE_SEAFOAM_B1F_BOULDER_2                    0
#define FLAG_HIDE_SEAFOAM_B2F_BOULDER_1                    0
#define FLAG_HIDE_SEAFOAM_B2F_BOULDER_2                    0
#define FLAG_HIDE_SEAFOAM_B3F_BOULDER_1                    0
#define FLAG_HIDE_SEAFOAM_B3F_BOULDER_2                    0
#define FLAG_HIDE_SEAFOAM_B3F_BOULDER_3                    0
#define FLAG_HIDE_SEAFOAM_B3F_BOULDER_4                    0
#define FLAG_HIDE_SEAFOAM_B3F_BOULDER_5                    0
#define FLAG_HIDE_SEAFOAM_B3F_BOULDER_6                    0
#define FLAG_HIDE_SEAFOAM_B4F_BOULDER_1                    0
#define FLAG_HIDE_SEAFOAM_B4F_BOULDER_2                    0
#define FLAG_HIDE_SILPH_RIVAL                              0
#define FLAG_HIDE_ROUTE_22_RIVAL                           0
#define FLAG_HIDE_PEWTER_MUSEUM_GUIDE                      0
#define FLAG_HIDE_TOWER_RIVAL                              0
#define FLAG_HIDE_MOLTRES                                  0
#define FLAG_HIDE_SILPH_ROCKETS                            0
#define FLAG_HIDE_ROUTE_12_SNORLAX                         0
#define FLAG_HIDE_VIRIDIAN_GIOVANNI                        0
#define FLAG_HIDE_OLD_AMBER                                0
#define FLAG_HIDE_EEVEE_BALL                               0
#define FLAG_HIDE_VICTORY_ROAD_2F_BOULDER                  0
#define FLAG_HIDE_VICTORY_ROAD_3F_BOULDER                  0
#define FLAG_HIDE_OAK_IN_CHAMP_ROOM                        0
#define FLAG_HIDE_GAME_CORNER_ROCKET                       0
#define FLAG_HIDE_CERULEAN_CAVE_GUARD                      0
#define FLAG_HIDE_ZAPDOS                                   0
#define FLAG_HIDE_TOWER_ROCKET_1                           0
#define FLAG_HIDE_CELADON_ROCKETS                          0
#define FLAG_HIDE_DOJO_HITMONLEE_BALL                      0
#define FLAG_HIDE_DOJO_HITMONCHAN_BALL                     0
#define FLAG_HIDE_CINNABAR_BILL                            0
#define FLAG_HIDE_UNION_ROOM_PLAYER_1                      0
#define FLAG_HIDE_UNION_ROOM_PLAYER_2                      0
#define FLAG_HIDE_UNION_ROOM_PLAYER_3                      0
#define FLAG_HIDE_UNION_ROOM_PLAYER_4                      0
#define FLAG_HIDE_UNION_ROOM_PLAYER_5                      0
#define FLAG_HIDE_UNION_ROOM_PLAYER_6                      0
#define FLAG_HIDE_UNION_ROOM_PLAYER_7                      0
#define FLAG_HIDE_UNION_ROOM_PLAYER_8                      0
#define FLAG_HIDE_CINNABAR_SEAGALLOP                       0
#define FLAG_HIDE_SAFFRON_FAN_CLUB_BLACKBELT               0
#define FLAG_HIDE_SAFFRON_FAN_CLUB_ROCKER                  0
#define FLAG_HIDE_SAFFRON_FAN_CLUB_WOMAN                   0
#define FLAG_HIDE_SAFFRON_FAN_CLUB_BEAUTY                  0
#define FLAG_HIDE_MG_DELIVERYMEN                           0
#define FLAG_HIDE_ONE_ISLAND_BILL                          0
#define FLAG_HIDE_ONE_ISLAND_POKECENTER_BILL               0
#define FLAG_HIDE_ONE_ISLAND_POKECENTER_CELIO              0
#define FLAG_HIDE_TWO_ISLAND_GAME_CORNER_BIKER             0
#define FLAG_HIDE_TWO_ISLAND_GAME_CORNER_LOSTELLE          0
#define FLAG_HIDE_LOSTELLE_IN_HER_HOME                     0
#define FLAG_0x077                                         0
#define FLAG_0x078                                         0
#define FLAG_HIDE_THREE_ISLAND_BIKERS                      0
#define FLAG_HIDE_LOSTELLE_IN_BERRY_FOREST                 0
#define FLAG_HIDE_TWO_ISLAND_WOMAN                         0
#define FLAG_HIDE_TWO_ISLAND_BEAUTY                        0
#define FLAG_HIDE_TWO_ISLAND_SUPER_NERD                    0
#define FLAG_HIDE_THREE_ISLAND_ANTIBIKERS                  0
#define FLAG_0x07F                                         0
#define FLAG_HIDE_ROUTE_16_SNORLAX                         0
#define FLAG_HIDE_MEWTWO                                   0
#define FLAG_HIDE_ARTICUNO                                 0
#define FLAG_HIDE_TOWER_ROCKET_2                           0
#define FLAG_HIDE_TOWER_ROCKET_3                           0
#define FLAG_HIDE_POWER_PLANT_ELECTRODE_1                  0
#define FLAG_HIDE_POWER_PLANT_ELECTRODE_2                  0
#define FLAG_HIDE_SS_ANNE                                  0
#define FLAG_HIDE_FIVE_ISLAND_ROCKETS                      0
#define FLAG_HIDE_MT_EMBER_EXTERIOR_ROCKETS                0
#define FLAG_HIDE_RUBY                                     0
#define FLAG_HIDE_ICEFALL_CAVE_LORELEI                     0
#define FLAG_HIDE_LORELEI_IN_HER_HOUSE                     0
#define FLAG_HIDE_ICEFALL_CAVE_ROCKETS                     0
#define FLAG_HIDE_RUIN_VALLEY_SCIENTIST                    0
#define FLAG_HIDE_SAPPHIRE                                 0
#define FLAG_HIDE_DOTTED_HOLE_SCIENTIST                    0
#define FLAG_HIDE_THREE_ISLAND_LONE_BIKER                  0
#define FLAG_HIDE_PEWTER_CITY_RUNNING_SHOES_GUY            0
#define FLAG_HIDE_LOST_CAVE_SELPHY                         0
#define FLAG_HIDE_RESORT_GORGEOUS_SELPHY                   0
#define FLAG_HIDE_RESORT_GORGEOUS_INSIDE_SELPHY            0
#define FLAG_HIDE_SELPHYS_BUTLER                           0
#define FLAG_HIDE_FOUR_ISLAND_RIVAL                        0
#define FLAG_HIDE_SIX_ISLAND_POKECENTER_RIVAL              0
#define FLAG_HIDE_BIRTH_ISLAND_METEORITE                   0
#define FLAG_HIDE_POSTGAME_GOSSIPERS                       0
#define FLAG_HIDE_FAME_CHECKER_ERIKA_JOURNALS              0
#define FLAG_HIDE_FAME_CHECKER_KOGA_JOURNAL                0
#define FLAG_HIDE_FAME_CHECKER_LT_SURGE_JOURNAL            0
#define FLAG_HIDE_VERMILION_CITY_OAKS_AIDE                 0
#define FLAG_HIDE_CINNABAR_POKECENTER_BILL                 0
#define FLAG_HIDE_CREDITS_RIVAL                            0
#define FLAG_HIDE_CREDITS_OAK                              0
#define FLAG_HIDE_LORELEI_HOUSE_MEOWTH_DOLL                0
#define FLAG_HIDE_LORELEI_HOUSE_CHANSEY_DOLL               0
#define FLAG_HIDE_LORELEIS_HOUSE_NIDORAN_F_DOLL            0
#define FLAG_HIDE_LORELEI_HOUSE_JIGGLYPUFF_DOLL            0
#define FLAG_HIDE_LORELEIS_HOUSE_NIDORAN_M_DOLL            0
#define FLAG_HIDE_LORELEIS_HOUSE_FEAROW_DOLL               0
#define FLAG_HIDE_LORELEIS_HOUSE_PIDGEOT_DOLL              0
#define FLAG_HIDE_LORELEIS_HOUSE_LAPRAS_DOLL               0
#define FLAG_HIDE_MISC_KANTO_ROCKETS                       0
#define FLAG_HIDE_SAFFRON_CITY_POKECENTER_SABRINA_JOURNALS 0

#define FLAG_HIDE_ROUTE2_ETHER                                  0
#define FLAG_HIDE_ROUTE2_PARALYZE_HEAL                          0
#define FLAG_HIDE_VIRIDIAN_FOREST_POKE_BALL                     0
#define FLAG_HIDE_VIRIDIAN_FOREST_ANTIDOTE                      0
#define FLAG_HIDE_VIRIDIAN_FOREST_POTION                        0
#define FLAG_HIDE_MT_MOON_1F_PARALYZE_HEAL                      0
#define FLAG_HIDE_MT_MOON_1F_TM09                               0
#define FLAG_HIDE_MT_MOON_1F_POTION                             0
#define FLAG_HIDE_MT_MOON_1F_RARE_CANDY                         0
#define FLAG_HIDE_MT_MOON_1F_ESCAPE_ROPE                        0
#define FLAG_HIDE_MT_MOON_1F_MOON_STONE                         0
#define FLAG_HIDE_MT_MOON_B2F_STAR_PIECE                        0
#define FLAG_HIDE_MT_MOON_B2F_TM46                              0
#define FLAG_HIDE_ROUTE4_TM05                                   0
#define FLAG_HIDE_ROUTE24_TM45                                  0
#define FLAG_HIDE_ROUTE25_TM43                                  0
#define FLAG_HIDE_SSANNE_1F_ROOM2_TM31                          0
#define FLAG_HIDE_SSANNE_2F_ROOM2_STARDUST                      0
#define FLAG_HIDE_SSANNE_2F_ROOM4_X_ATTACK                      0
#define FLAG_HIDE_SSANNE_B1F_ROOM2_TM44                         0
#define FLAG_HIDE_SSANNE_B1F_ROOM3_ETHER                        0
#define FLAG_HIDE_SSANNE_B1F_ROOM5_SUPER_POTION                 0
#define FLAG_HIDE_SSANNE_KITCHEN_GREAT_BALL                     0
#define FLAG_HIDE_ROUTE9_TM40                                   0
#define FLAG_HIDE_ROCKET_HIDEOUT_B1F_ESCAPE_ROPE                0
#define FLAG_HIDE_ROCKET_HIDEOUT_B1F_HYPER_POTION               0
#define FLAG_HIDE_ROCKET_HIDEOUT_B2F_X_SPEED                    0
#define FLAG_HIDE_ROCKET_HIDEOUT_B2F_MOON_STONE                 0
#define FLAG_HIDE_ROCKET_HIDEOUT_B2F_TM12                       0
#define FLAG_HIDE_ROCKET_HIDEOUT_B2F_SUPER_POTION               0
#define FLAG_HIDE_ROCKET_HIDEOUT_B3F_RARE_CANDY                 0
#define FLAG_HIDE_ROCKET_HIDEOUT_B3F_TM21                       0
#define FLAG_HIDE_ROCKET_HIDEOUT_B4F_TM49                       0
#define FLAG_HIDE_ROCKET_HIDEOUT_B4F_MAX_ETHER                  0
#define FLAG_HIDE_ROCKET_HIDEOUT_B4F_CALCIUM                    0
#define FLAG_HIDE_POKEMON_TOWER_3F_ESCAPE_ROPE                  0
#define FLAG_HIDE_POKEMON_TOWER_4F_ELIXIR                       0
#define FLAG_HIDE_POKEMON_TOWER_4F_AWAKENING                    0
#define FLAG_HIDE_POKEMON_TOWER_4F_GREAT_BALL                   0
#define FLAG_HIDE_POKEMON_TOWER_5F_NUGGET                       0
#define FLAG_HIDE_POKEMON_TOWER_6F_RARE_CANDY                   0
#define FLAG_HIDE_POKEMON_TOWER_6F_X_ACCURACY                   0
#define FLAG_HIDE_ROUTE12_TM48                                  0
#define FLAG_HIDE_ROUTE12_IRON                                  0
#define FLAG_HIDE_ROUTE15_TM18                                  0
#define FLAG_HIDE_SAFARI_ZONE_CENTER_NUGGET                     0
#define FLAG_HIDE_SAFARI_ZONE_EAST_MAX_POTION                   0
#define FLAG_HIDE_SAFARI_ZONE_EAST_FULL_RESTORE                 0
#define FLAG_HIDE_SAFARI_ZONE_EAST_TM11                         0
#define FLAG_HIDE_SAFARI_ZONE_EAST_LEAF_STONE                   0
#define FLAG_HIDE_SAFARI_ZONE_NORTH_PROTEIN                     0
#define FLAG_HIDE_SAFARI_ZONE_NORTH_TM47                        0
#define FLAG_HIDE_SAFARI_ZONE_WEST_TM32                         0
#define FLAG_HIDE_SAFARI_ZONE_WEST_GOLD_TEETH                   0
#define FLAG_HIDE_SAFARI_ZONE_WEST_MAX_POTION                   0
#define FLAG_HIDE_SAFARI_ZONE_WEST_MAX_REVIVE                   0
#define FLAG_HIDE_SILPH_CO_3F_HYPER_POTION                      0
#define FLAG_HIDE_SILPH_CO_4F_MAX_REVIVE                        0
#define FLAG_HIDE_SILPH_CO_4F_ESCAPE_ROPE                       0
#define FLAG_HIDE_SILPH_CO_4F_FULL_HEAL                         0
#define FLAG_HIDE_SILPH_CO_5F_PROTEIN                           0
#define FLAG_HIDE_SILPH_CO_5F_TM01                              0
#define FLAG_HIDE_SILPH_CO_5F_CARD_KEY                          0
#define FLAG_HIDE_SILPH_CO_6F_HP_UP                             0
#define FLAG_HIDE_SILPH_CO_6F_X_SPECIAL                         0
#define FLAG_HIDE_SILPH_CO_7F_CALCIUM                           0
#define FLAG_HIDE_SILPH_CO_7F_TM08                              0
#define FLAG_HIDE_SILPH_CO_10F_CARBOS                           0
#define FLAG_HIDE_SILPH_CO_10F_ULTRA_BALL                       0
#define FLAG_HIDE_SILPH_CO_10F_RARE_CANDY                       0
#define FLAG_HIDE_POWER_PLANT_MAX_POTION                        0
#define FLAG_HIDE_POWER_PLANT_TM17                              0
#define FLAG_HIDE_POWER_PLANT_TM25                              0
#define FLAG_HIDE_POWER_PLANT_THUNDER_STONE                     0
#define FLAG_HIDE_POWER_PLANT_ELIXIR                            0
#define FLAG_HIDE_POKEMON_MANSION_1F_CARBOS                     0
#define FLAG_HIDE_POKEMON_MANSION_1F_ESCAPE_ROPE                0
#define FLAG_HIDE_POKEMON_MANSION_2F_CALCIUM                    0
#define FLAG_HIDE_POKEMON_MANSION_3F_MAX_POTION                 0
#define FLAG_HIDE_POKEMON_MANSION_3F_IRON                       0
#define FLAG_HIDE_POKEMON_MANSION_B1F_TM14                      0
#define FLAG_HIDE_POKEMON_MANSION_B1F_FULL_RESTORE              0
#define FLAG_0x1A6                                              0
#define FLAG_HIDE_POKEMON_MANSION_B1F_TM22                      0
#define FLAG_HIDE_POKEMON_MANSION_B1F_SECRET_KEY                0
#define FLAG_HIDE_VICTORY_ROAD_1F_RARE_CANDY                    0
#define FLAG_HIDE_VICTORY_ROAD_1F_TM02                          0
#define FLAG_HIDE_VICTORY_ROAD_2F_GUARD_SPEC                    0
#define FLAG_HIDE_VICTORY_ROAD_2F_TM07                          0
#define FLAG_HIDE_VICTORY_ROAD_2F_FULL_HEAL                     0
#define FLAG_HIDE_VICTORY_ROAD_2F_TM37                          0
#define FLAG_HIDE_VICTORY_ROAD_3F_MAX_REVIVE                    0
#define FLAG_HIDE_VICTORY_ROAD_3F_TM50                          0
#define FLAG_HIDE_CERULEAN_CAVE_1F_MAX_ELIXIR                   0
#define FLAG_HIDE_CERULEAN_CAVE_1F_NUGGET                       0
#define FLAG_HIDE_CERULEAN_CAVE_1F_FULL_RESTORE                 0
#define FLAG_HIDE_CERULEAN_CAVE_2F_FULL_RESTORE                 0
#define FLAG_HIDE_CERULEAN_CAVE_2F_PP_UP                        0
#define FLAG_HIDE_CERULEAN_CAVE_2F_ULTRA_BALL                   0
#define FLAG_HIDE_CERULEAN_CAVE_B1F_MAX_REVIVE                  0
#define FLAG_HIDE_CERULEAN_CAVE_B1F_ULTRA_BALL                  0
#define FLAG_HIDE_FUCHSIA_CITY_WARDENS_HOUSE_RARE_CANDY         0
#define FLAG_HIDE_TWO_ISLAND_REVIVE                             0
#define FLAG_HIDE_THREE_ISLAND_ZINC                             0
#define FLAG_0x1BC                                              0
#define FLAG_0x1BD                                              0
#define FLAG_HIDE_VIRIDIAN_FOREST_POTION_2                      0
#define FLAG_HIDE_MT_MOON_B2F_REVIVE                            0
#define FLAG_HIDE_MT_MOON_B2F_ANTIDOTE                          0
#define FLAG_HIDE_ROUTE11_X_DEFEND                              0
#define FLAG_HIDE_ROUTE9_BURN_HEAL                              0
#define FLAG_HIDE_ROCK_TUNNEL_1F_REPEL                          0
#define FLAG_HIDE_ROCK_TUNNEL_1F_PEARL                          0
#define FLAG_HIDE_ROCK_TUNNEL_1F_ESCAPE_ROPE                    0
#define FLAG_HIDE_ROCK_TUNNEL_B1F_REVIVE                        0
#define FLAG_HIDE_ROCK_TUNNEL_B1F_MAX_ETHER                     0
#define FLAG_HIDE_SILPH_CO_8F_IRON                              0
#define FLAG_HIDE_SILPH_CO_11F_ZINC                             0
#define FLAG_HIDE_POKEMON_MANSION_1F_PROTEIN                    0
#define FLAG_HIDE_POKEMON_MANSION_2F_ZINC                       0
#define FLAG_HIDE_POKEMON_MANSION_2F_HP_UP                      0
#define FLAG_HIDE_VIRIDIAN_CITY_POTION                          0
#define FLAG_HIDE_ROUTE11_GREAT_BALL                            0
#define FLAG_HIDE_ROUTE11_AWAKENING                             0
#define FLAG_HIDE_POKEMON_TOWER_5F_CLEANSE_TAG                  0
#define FLAG_HIDE_CELADON_CITY_ETHER                            0
#define FLAG_HIDE_ROCKET_HIDEOUT_B3F_BLACK_GLASSES              0
#define FLAG_HIDE_SAFARI_ZONE_NORTH_QUICK_CLAW                  0
#define FLAG_HIDE_SEAFOAM_ISLANDS_1F_ICE_HEAL                   0
#define FLAG_HIDE_SEAFOAM_ISLANDS_B1F_WATER_STONE               0
#define FLAG_HIDE_SEAFOAM_ISLANDS_B1F_REVIVE                    0
#define FLAG_HIDE_SEAFOAM_ISLANDS_B2F_BIG_PEARL                 0
#define FLAG_HIDE_SEAFOAM_ISLANDS_B4F_ULTRA_BALL                0
#define FLAG_HIDE_FOUR_ISLAND_STAR_PIECE                        0
#define FLAG_HIDE_FOUR_ISLAND_STARDUST                          0
#define FLAG_HIDE_ONE_ISLAND_KINDLE_ROAD_ETHER                  0
#define FLAG_HIDE_ONE_ISLAND_KINDLE_ROAD_MAX_REPEL              0
#define FLAG_HIDE_ONE_ISLAND_KINDLE_ROAD_CARBOS                 0
#define FLAG_HIDE_FIVE_ISLAND_MEADOW_MAX_POTION                 0
#define FLAG_HIDE_FIVE_ISLAND_MEADOW_PP_UP                      0
#define FLAG_HIDE_FIVE_ISLAND_MEMORIAL_PILLAR_METAL_COAT        0
#define FLAG_HIDE_SIX_ISLAND_OUTCAST_ISLAND_PP_UP               0
#define FLAG_HIDE_SIX_ISLAND_WATER_PATH_ELIXIR                  0
#define FLAG_HIDE_SIX_ISLAND_WATER_PATH_DRAGON_SCALE            0
#define FLAG_HIDE_SIX_ISLAND_RUIN_VALLEY_FULL_RESTORE           0
#define FLAG_HIDE_SIX_ISLAND_RUIN_VALLEY_HP_UP                  0
#define FLAG_HIDE_SIX_ISLAND_RUIN_VALLEY_SUN_STONE              0
#define FLAG_HIDE_SEVEN_ISLAND_SEVAULT_CANYON_KINGS_ROCK        0
#define FLAG_HIDE_SEVEN_ISLAND_SEVAULT_CANYON_MAX_ELIXIR        0
#define FLAG_HIDE_SEVEN_ISLAND_SEVAULT_CANYON_NUGGET            0
#define FLAG_HIDE_THREE_ISLAND_BERRY_FOREST_MAX_ETHER           0
#define FLAG_HIDE_THREE_ISLAND_BERRY_FOREST_FULL_HEAL           0
#define FLAG_HIDE_THREE_ISLAND_BERRY_FOREST_MAX_ELIXIR          0
#define FLAG_HIDE_MT_EMBER_EXTERIOR_ULTRA_BALL                  0
#define FLAG_HIDE_MT_EMBER_EXTERIOR_FIRE_STONE                  0
#define FLAG_HIDE_MT_EMBER_EXTERIOR_DIRE_HIT                    0
#define FLAG_HIDE_FOUR_ISLAND_ICEFALL_CAVE_1F_ULTRA_BALL        0
#define FLAG_HIDE_FOUR_ISLAND_ICEFALL_CAVE_1F_HM07              0
#define FLAG_HIDE_FOUR_ISLAND_ICEFALL_CAVE_B1F_FULL_RESTORE     0
#define FLAG_HIDE_FOUR_ISLAND_ICEFALL_CAVE_B1F_NEVER_MELT_ICE   0
#define FLAG_HIDE_FIVE_ISLAND_ROCKET_WAREHOUSE_BIG_PEARL        0
#define FLAG_HIDE_FIVE_ISLAND_ROCKET_WAREHOUSE_TM36             0
#define FLAG_HIDE_FIVE_ISLAND_ROCKET_WAREHOUSE_PEARL            0
#define FLAG_HIDE_FIVE_ISLAND_ROCKET_WAREHOUSE_UP_GRADE         0
#define FLAG_HIDE_FIVE_ISLAND_LOST_CAVE_ROOM10_SILK_SCARF       0
#define FLAG_HIDE_FIVE_ISLAND_LOST_CAVE_ROOM11_LAX_INCENSE      0
#define FLAG_HIDE_FIVE_ISLAND_LOST_CAVE_ROOM12_SEA_INCENSE      0
#define FLAG_HIDE_FIVE_ISLAND_LOST_CAVE_ROOM13_MAX_REVIVE       0
#define FLAG_HIDE_FIVE_ISLAND_LOST_CAVE_ROOM14_RARE_CANDY       0
#define FLAG_HIDE_SEVEN_ISLAND_SEVAULT_CANYON_HOUSE_LUCKY_PUNCH 0
#define FLAG_HIDE_SILPH_CO_4F_TM41                              0

#define STORY_FLAGS_START                                0
#define FLAG_GOT_POTION_ON_ROUTE_1                       0
#define FLAG_GOT_TM34_FROM_SURGE                         0
#define FLAG_GOT_FOSSIL_FROM_MT_MOON                     0
#define FLAG_HELPED_BILL_IN_SEA_COTTAGE                  0
#define FLAG_GOT_SS_TICKET                               0
#define FLAG_GOT_SS_TICKET_DUP                           0
#define FLAG_GOT_TM42_AT_MEMORIAL_PILLAR                 0
#define FLAG_GOT_HM01                                    0
#define FLAG_GOT_HM02                                    0
#define FLAG_GOT_HM03                                    0
#define FLAG_GOT_HM04                                    0
#define FLAG_GOT_HM05                                    0
#define FLAG_RESCUED_MR_FUJI                             0
#define FLAG_GOT_POKE_FLUTE                              0
#define FLAG_0x23E                                       0
#define FLAG_GOT_TM28_FROM_ROCKET                        0
#define FLAG_GOT_OLD_ROD                                 0
#define FLAG_GOT_BIKE_VOUCHER                            0
#define FLAG_0x242                                       0
#define FLAG_GOT_COIN_CASE                               0
#define FLAG_GOT_GOOD_ROD                                0
#define FLAG_GOT_TM29_FROM_MR_PSYCHIC                    0
#define FLAG_GOT_LAPRAS_FROM_SILPH                       0
#define FLAG_GOT_POKEBALLS_FROM_OAK_AFTER_22_RIVAL       0
#define FLAG_DID_MIMIEN_TRADE                            0
#define FLAG_BOUGHT_MAGIKARP                             0
#define FLAG_DID_ZYNX_TRADE                              0
#define FLAG_DID_MS_NIDO_TRADE                           0
#define FLAG_0x24C                                       0
#define FLAG_DID_CH_DING_TRADE                           0
#define FLAG_GOT_TM38_FROM_BLAINE                        0
#define FLAG_OAK_SKIP_22_RIVAL_CHECK                     0
#define FLAG_GOT_MASTER_BALL_FROM_SILPH                  0
#define FLAG_DID_NINA_TRADE                              0
#define FLAG_GOT_ITEMFINDER                              0
#define FLAG_WOKE_UP_ROUTE_12_SNORLAX                    0
#define FLAG_GOT_TM39_FROM_BROCK                         0
#define FLAG_GOT_SUPER_ROD                               0
#define FLAG_GOT_EXP_SHARE_FROM_OAKS_AIDE                0
#define FLAG_DID_MARC_TRADE                              0
#define FLAG_BEAT_RIVAL_IN_OAKS_LAB                      0
#define FLAG_GOT_TM06_FROM_KOGA                          0
#define FLAG_0x25A                                       0
#define FLAG_GOT_TM27                                    0
#define FLAG_0x25C                                       0
#define FLAG_0x25D                                       0
#define FLAG_GOT_OLD_AMBER                               0
#define FLAG_0x25F                                       0
#define FLAG_0x260                                       0
#define FLAG_0x261                                       0
#define FLAG_0x262                                       0
#define FLAG_GOT_EEVEE                                   0
#define FLAG_FOUND_BOTH_VERMILION_GYM_SWITCHES           0
#define FLAG_CINNABAR_GYM_QUIZ_1                         0
#define FLAG_CINNABAR_GYM_QUIZ_2                         0
#define FLAG_CINNABAR_GYM_QUIZ_3                         0
#define FLAG_CINNABAR_GYM_QUIZ_4                         0
#define FLAG_CINNABAR_GYM_QUIZ_5                         0
#define FLAG_CINNABAR_GYM_QUIZ_6                         0
#define FLAG_POKEMON_MANSION_SWITCH_STATE                0
#define FLAG_OPENED_ROCKET_HIDEOUT                       0
#define FLAG_GOT_10_COINS_FROM_GAMBLER                   0
#define FLAG_GOT_20_COINS_FROM_GAMBLER                   0
#define FLAG_GOT_20_COINS_FROM_GAMBLER_2                 0
#define FLAG_GOT_BICYCLE                                 0
#define FLAG_GOT_DOME_FOSSIL                             0
#define FLAG_GOT_HELIX_FOSSIL                            0
#define FLAG_DID_ESPHERE_TRADE                           0
#define FLAG_DID_TANGENY_TRADE                           0
#define FLAG_DID_SEELOR_TRADE                            0
#define FLAG_0x277                                       0
#define FLAG_GOT_HITMON_FROM_DOJO                        0
#define FLAG_0x279                                       0
#define FLAG_SILPH_2F_DOOR_1                             0
#define FLAG_SILPH_2F_DOOR_2                             0
#define FLAG_SILPH_3F_DOOR_1                             0
#define FLAG_SILPH_3F_DOOR_2                             0
#define FLAG_SILPH_4F_DOOR_1                             0
#define FLAG_SILPH_4F_DOOR_2                             0
#define FLAG_SILPH_5F_DOOR_1                             0
#define FLAG_SILPH_5F_DOOR_2                             0
#define FLAG_SILPH_5F_DOOR_3                             0
#define FLAG_SILPH_6F_DOOR                               0
#define FLAG_SILPH_7F_DOOR_1                             0
#define FLAG_SILPH_7F_DOOR_2                             0
#define FLAG_SILPH_7F_DOOR_3                             0
#define FLAG_SILPH_8F_DOOR                               0
#define FLAG_SILPH_9F_DOOR_1                             0
#define FLAG_SILPH_9F_DOOR_2                             0
#define FLAG_SILPH_9F_DOOR_3                             0
#define FLAG_SILPH_9F_DOOR_4                             0
#define FLAG_SILPH_10F_DOOR                              0
#define FLAG_SILPH_11F_DOOR                              0
#define FLAG_0x28E                                       0
#define FLAG_0x28F                                       0
#define FLAG_MET_STICKER_MAN                             0
#define FLAG_PALLET_LADY_NOT_BLOCKING_SIGN               0
#define FLAG_GOT_VS_SEEKER                               0
#define FLAG_GOT_TM19_FROM_ERIKA                         0
#define FLAG_GOT_TM33_FROM_THIRSTY_GIRL                  0
#define FLAG_GOT_TM20_FROM_THIRSTY_GIRL                  0
#define FLAG_GOT_TM16_FROM_THIRSTY_GIRL                  0
#define FLAG_GOT_TM03_FROM_MISTY                         0
#define FLAG_GOT_TM26_FROM_GIOVANNI                      0
#define FLAG_0x299                                       0
#define FLAG_GOT_TM04_FROM_SABRINA                       0
#define FLAG_GOT_FAME_CHECKER                            0
#define FLAG_GOT_RECORD_SETTING_MAGIKARP                 0
#define FLAG_TWO_ISLAND_SHOP_INTRODUCED                  0
#define FLAG_TWO_ISLAND_SHOP_EXPANDED_1                  0
#define FLAG_TWO_ISLAND_SHOP_EXPANDED_2                  0
#define FLAG_TWO_ISLAND_SHOP_EXPANDED_3                  0
#define FLAG_SEVII_DETOUR_FINISHED                       0
// FLAG_VISITED_TWO_ISLAND: defined with the Sevii flags (0x265)
#define FLAG_RESCUED_LOSTELLE                            0
#define FLAG_0x2A4                                       0
#define FLAG_CAN_USE_ROCKET_HIDEOUT_LIFT                 0
#define FLAG_GOT_TEA                                     0
#define FLAG_GOT_POWDER_JAR                              0
#define FLAG_FOUGHT_MEWTWO                               0
#define FLAG_FOUGHT_MOLTRES                              0
#define FLAG_FOUGHT_ARTICUNO                             0
#define FLAG_FOUGHT_ZAPDOS                               0
#define FLAG_TUTOR_DOUBLE_EDGE                           0
#define FLAG_TUTOR_THUNDER_WAVE                          0
#define FLAG_TUTOR_ROCK_SLIDE                            0
#define FLAG_TUTOR_EXPLOSION                             0
#define FLAG_TUTOR_MEGA_PUNCH                            0
#define FLAG_TUTOR_MEGA_KICK                             0
#define FLAG_TUTOR_DREAM_EATER                           0
#define FLAG_TUTOR_SOFT_BOILED                           0
#define FLAG_TUTOR_SUBSTITUTE                            0
#define FLAG_TUTOR_SWORDS_DANCE                          0
#define FLAG_TUTOR_SEISMIC_TOSS                          0
#define FLAG_TUTOR_COUNTER                               0
#define FLAG_TUTOR_METRONOME                             0
#define FLAG_TUTOR_MIMIC                                 0
#define FLAG_TUTOR_BODY_SLAM                             0
#define FLAG_VISITED_OAKS_LAB                            0
#define FLAG_FOUGHT_POWER_PLANT_ELECTRODE_1              0
#define FLAG_FOUGHT_POWER_PLANT_ELECTRODE_2              0
#define FLAG_STOPPED_SEAFOAM_B3F_CURRENT                 0
#define FLAG_STOPPED_SEAFOAM_B4F_CURRENT                 0
#define FLAG_TALKED_TO_LORELEI_AFTER_WAREHOUSE           0
#define FLAG_DEFEATED_ROCKETS_IN_WAREHOUSE               0
#define FLAG_UNLOCKED_ROCKET_WAREHOUSE                   0
#define FLAG_NO_ROOM_FOR_TM42_AT_MEMORIAL_PILLAR         0
#define FLAG_LEARNED_YES_NAH_CHANSEY                     0
#define FLAG_GOT_NEST_BALL_FROM_WATER_PATH_HOUSE_1       0
#define FLAG_GOT_TOGEPI_EGG                              0
#define FLAG_NO_ROOM_FOR_TOGEPI_EGG                      0
#define FLAG_RECOVERED_SAPPHIRE                          0
#define FLAG_GOT_RUBY                                    0
#define FLAG_TUTOR_FRENZY_PLANT                          0
#define FLAG_TUTOR_BLAST_BURN                            0
#define FLAG_TUTOR_HYDRO_CANNON                          0
#define FLAG_LEARNED_ALL_MOVES_AT_CAPE_BRINK             0
#define FLAG_GOT_NUGGET_FROM_DUNSPARCE_TUNNEL            0
#define FLAG_USED_CUT_ON_RUIN_VALLEY_BRAILLE             0
#define FLAG_FOUGHT_DEOXYS                               0
#define FLAG_0x2E5                                       0
#define FLAG_0x2E6                                       0
#define FLAG_0x2E7                                       0
#define FLAG_0x2E8                                       0
#define FLAG_0x2E9                                       0
#define FLAG_0x2EA                                       0
#define FLAG_0x2EB                                       0
#define FLAG_REVIVED_DOME                                0
#define FLAG_REVIVED_HELIX                               0
#define FLAG_REVIVED_AMBER                               0
#define FLAG_GOT_HM06                                    0
#define FLAG_FOUGHT_LUGIA                                0
#define FLAG_FOUGHT_HO_OH                                0
#define FLAG_OAK_SAW_DEX_COMPLETION                      0
#define FLAG_LUGIA_FLEW_AWAY                             0
#define FLAG_HO_OH_FLEW_AWAY                             0
#define FLAG_DEOXYS_FLEW_AWAY                            0
#define FLAG_TALKED_TO_TEA_LADY_AFTER_HOF                0
#define FLAG_TALKED_TO_OAKS_AIDE_IN_VERMILION            0
#define FLAG_GOT_EVERSTONE_FROM_OAKS_AIDE                0
#define FLAG_GOT_MOON_STONE_FROM_JOYFUL_GAME_CORNER      0
#define FLAG_GOT_FULL_RESTORE_FROM_THREE_ISLAND_DEFENDER 0
#define FLAG_GOT_AMULET_COIN_FROM_OAKS_AIDE              0
#define FLAG_NO_ROOM_FOR_JOYFUL_GAME_CORNER_MOON_STONE   0
#define FLAG_OAKS_RATING_IS_VIA_PC                       0

#define FLAG_HIDDEN_ITEM_VIRIDIAN_FOREST_POTION                            0
#define FLAG_HIDDEN_ITEM_VIRIDIAN_FOREST_ANTIDOTE                          0
#define FLAG_HIDDEN_ITEM_MT_MOON_B2F_MOON_STONE                            0
#define FLAG_HIDDEN_ITEM_MT_MOON_B2F_ETHER                                 0
#define FLAG_HIDDEN_ITEM_ROUTE25_ELIXIR                                    0
#define FLAG_HIDDEN_ITEM_ROUTE25_ETHER                                     0
#define FLAG_HIDDEN_ITEM_ROUTE9_ETHER                                      0
#define FLAG_HIDDEN_ITEM_UNUSED_0x07                                       0
#define FLAG_HIDDEN_ITEM_SSANNE_B1F_CORRIDOR_HYPER_POTION                  0
#define FLAG_HIDDEN_ITEM_ROUTE10_SUPER_POTION                              0
#define FLAG_HIDDEN_ITEM_ROUTE10_MAX_ETHER                                 0
#define FLAG_HIDDEN_ITEM_ROCKET_HIDEOUT_B1F_PP_UP                          0
#define FLAG_HIDDEN_ITEM_ROCKET_HIDEOUT_B3F_NUGGET                         0
#define FLAG_HIDDEN_ITEM_ROCKET_HIDEOUT_B4F_NEST_BALL                      0
#define FLAG_HIDDEN_ITEM_POKEMON_TOWER_5F_BIG_MUSHROOM                     0
#define FLAG_HIDDEN_ITEM_ROUTE13_PP_UP                                     0
#define FLAG_HIDDEN_ITEM_UNUSED_0x10                                       0
#define FLAG_HIDDEN_ITEM_ROUTE17_RARE_CANDY                                0
#define FLAG_HIDDEN_ITEM_ROUTE17_FULL_RESTORE                              0
#define FLAG_HIDDEN_ITEM_ROUTE17_PP_UP                                     0
#define FLAG_HIDDEN_ITEM_ROUTE17_MAX_REVIVE                                0
#define FLAG_HIDDEN_ITEM_ROUTE17_MAX_ELIXIR                                0
#define FLAG_HIDDEN_ITEM_SAFARI_ZONE_CENTER_LEAF_STONE                     0
#define FLAG_HIDDEN_ITEM_SAFARI_ZONE_WEST_REVIVE                           0
#define FLAG_HIDDEN_ITEM_SILPH_CO_5F_ELIXIR                                0
#define FLAG_HIDDEN_ITEM_SILPH_CO_9F_MAX_POTION                            0
#define FLAG_HIDDEN_ITEM_SAFFRON_CITY_COPYCATS_HOUSE_2F_NUGGET             0
#define FLAG_HIDDEN_ITEM_POWER_PLANT_MAX_ELIXIR                            0
#define FLAG_HIDDEN_ITEM_POWER_PLANT_THUNDER_STONE                         0
#define FLAG_HIDDEN_ITEM_SEAFOAM_ISLANDS_B3F_NUGGET                        0
#define FLAG_HIDDEN_ITEM_SEAFOAM_ISLANDS_B4F_WATER_STONE                   0
#define FLAG_HIDDEN_ITEM_POKEMON_MANSION_1F_MOON_STONE                     0
#define FLAG_HIDDEN_ITEM_POKEMON_MANSION_3F_RARE_CANDY                     0
#define FLAG_HIDDEN_ITEM_POKEMON_MANSION_B1F_ELIXIR                        0
#define FLAG_HIDDEN_ITEM_ROUTE23_FULL_RESTORE                              0
#define FLAG_HIDDEN_ITEM_ROUTE23_ULTRA_BALL                                0
#define FLAG_HIDDEN_ITEM_ROUTE23_MAX_ETHER                                 0
#define FLAG_HIDDEN_ITEM_VICTORY_ROAD_1F_FULL_RESTORE                      0
#define FLAG_HIDDEN_ITEM_CERULEAN_CAVE_1F_ULTRA_BALL                       0
#define FLAG_HIDDEN_ITEM_UNUSED_0x28                                       0
#define FLAG_HIDDEN_ITEM_ROUTE11_ESCAPE_ROPE                               0
#define FLAG_HIDDEN_ITEM_ROUTE12_HYPER_POTION                              0
#define FLAG_HIDDEN_ITEM_UNUSED_0x2B                                       0
#define FLAG_HIDDEN_ITEM_UNUSED_0x2C                                       0
#define FLAG_HIDDEN_ITEM_UNUSED_0x2D                                       0
#define FLAG_HIDDEN_ITEM_UNUSED_0x2E                                       0
#define FLAG_HIDDEN_ITEM_CELADON_CITY_PP_UP                                0
#define FLAG_HIDDEN_ITEM_VERMILION_CITY_MAX_ETHER                          0
#define FLAG_HIDDEN_ITEM_CERULEAN_CITY_RARE_CANDY                          0
#define FLAG_HIDDEN_ITEM_ROUTE4_GREAT_BALL                                 0
#define FLAG_HIDDEN_ITEM_CELADON_CITY_GAME_CORNER_COINS                    0
#define FLAG_HIDDEN_ITEM_CELADON_CITY_GAME_CORNER_COINS_2                  0
#define FLAG_HIDDEN_ITEM_CELADON_CITY_GAME_CORNER_COINS_3                  0
#define FLAG_HIDDEN_ITEM_CELADON_CITY_GAME_CORNER_COINS_4                  0
#define FLAG_HIDDEN_ITEM_CELADON_CITY_GAME_CORNER_COINS_5                  0
#define FLAG_HIDDEN_ITEM_CELADON_CITY_GAME_CORNER_COINS_6                  0
#define FLAG_HIDDEN_ITEM_CELADON_CITY_GAME_CORNER_COINS_7                  0
#define FLAG_HIDDEN_ITEM_CELADON_CITY_GAME_CORNER_COINS_8                  0
#define FLAG_HIDDEN_ITEM_CELADON_CITY_GAME_CORNER_COINS_9                  0
#define FLAG_HIDDEN_ITEM_CELADON_CITY_GAME_CORNER_COINS_10                 0
#define FLAG_HIDDEN_ITEM_CELADON_CITY_GAME_CORNER_COINS_11                 0
#define FLAG_HIDDEN_ITEM_CELADON_CITY_GAME_CORNER_COINS_12                 0
#define FLAG_HIDDEN_ITEM_SEVEN_ISLAND_SEVAULT_CANYON_CHERI_BERRY           0
#define FLAG_HIDDEN_ITEM_SEVEN_ISLAND_TANOBY_RUINS_HEART_SCALE_4           0
#define FLAG_HIDDEN_ITEM_SEVEN_ISLAND_TANOBY_RUINS_HEART_SCALE             0
#define FLAG_HIDDEN_ITEM_SEVEN_ISLAND_TANOBY_RUINS_HEART_SCALE_2           0
#define FLAG_HIDDEN_ITEM_SEVEN_ISLAND_TANOBY_RUINS_HEART_SCALE_3           0
#define FLAG_HIDDEN_ITEM_FIVE_ISLAND_ROCKET_WAREHOUSE_NEST_BALL            0
#define FLAG_HIDDEN_ITEM_FIVE_ISLAND_ROCKET_WAREHOUSE_NET_BALL             0
#define FLAG_HIDDEN_ITEM_UNDERGROUND_PATH_NORTH_SOUTH_TUNNEL_POTION        0
#define FLAG_HIDDEN_ITEM_UNDERGROUND_PATH_NORTH_SOUTH_TUNNEL_ANTIDOTE      0
#define FLAG_HIDDEN_ITEM_UNDERGROUND_PATH_NORTH_SOUTH_TUNNEL_PARALYZE_HEAL 0
#define FLAG_HIDDEN_ITEM_UNDERGROUND_PATH_NORTH_SOUTH_TUNNEL_AWAKENING     0
#define FLAG_HIDDEN_ITEM_UNDERGROUND_PATH_NORTH_SOUTH_TUNNEL_BURN_HEAL     0
#define FLAG_HIDDEN_ITEM_UNDERGROUND_PATH_NORTH_SOUTH_TUNNEL_ICE_HEAL      0
#define FLAG_HIDDEN_ITEM_UNDERGROUND_PATH_NORTH_SOUTH_TUNNEL_ETHER         0
#define FLAG_HIDDEN_ITEM_UNDERGROUND_PATH_EAST_WEST_TUNNEL_POTION          0
#define FLAG_HIDDEN_ITEM_UNDERGROUND_PATH_EAST_WEST_TUNNEL_ANTIDOTE        0
#define FLAG_HIDDEN_ITEM_UNDERGROUND_PATH_EAST_WEST_TUNNEL_PARALYZE_HEAL   0
#define FLAG_HIDDEN_ITEM_UNDERGROUND_PATH_EAST_WEST_TUNNEL_AWAKENING       0
#define FLAG_HIDDEN_ITEM_UNDERGROUND_PATH_EAST_WEST_TUNNEL_BURN_HEAL       0
#define FLAG_HIDDEN_ITEM_UNDERGROUND_PATH_EAST_WEST_TUNNEL_ICE_HEAL        0
#define FLAG_HIDDEN_ITEM_UNDERGROUND_PATH_EAST_WEST_TUNNEL_ETHER           0
#define FLAG_HIDDEN_ITEM_MT_MOON_B1F_TINY_MUSHROOM                         0
#define FLAG_HIDDEN_ITEM_MT_MOON_B1F_TINY_MUSHROOM_2                       0
#define FLAG_HIDDEN_ITEM_MT_MOON_B1F_TINY_MUSHROOM_3                       0
#define FLAG_HIDDEN_ITEM_MT_MOON_B1F_BIG_MUSHROOM                          0
#define FLAG_HIDDEN_ITEM_MT_MOON_B1F_BIG_MUSHROOM_2                        0
#define FLAG_HIDDEN_ITEM_MT_MOON_B1F_BIG_MUSHROOM_3                        0
#define FLAG_HIDDEN_ITEM_THREE_ISLAND_BERRY_FOREST_RAZZ_BERRY              0
#define FLAG_HIDDEN_ITEM_THREE_ISLAND_BERRY_FOREST_BLUK_BERRY              0
#define FLAG_HIDDEN_ITEM_THREE_ISLAND_BERRY_FOREST_NANAB_BERRY             0
#define FLAG_HIDDEN_ITEM_THREE_ISLAND_BERRY_FOREST_WEPEAR_BERRY            0
#define FLAG_HIDDEN_ITEM_THREE_ISLAND_BERRY_FOREST_ORAN_BERRY              0
#define FLAG_HIDDEN_ITEM_THREE_ISLAND_BERRY_FOREST_CHERI_BERRY             0
#define FLAG_HIDDEN_ITEM_THREE_ISLAND_BERRY_FOREST_CHESTO_BERRY            0
#define FLAG_HIDDEN_ITEM_THREE_ISLAND_BERRY_FOREST_PECHA_BERRY             0
#define FLAG_HIDDEN_ITEM_THREE_ISLAND_BERRY_FOREST_RAWST_BERRY             0
#define FLAG_HIDDEN_ITEM_THREE_ISLAND_BERRY_FOREST_ASPEAR_BERRY            0
#define FLAG_HIDDEN_ITEM_THREE_ISLAND_BERRY_FOREST_PERSIM_BERRY            0
#define FLAG_HIDDEN_ITEM_THREE_ISLAND_BERRY_FOREST_PINAP_BERRY             0
#define FLAG_HIDDEN_ITEM_THREE_ISLAND_BERRY_FOREST_LUM_BERRY               0
#define FLAG_HIDDEN_ITEM_ONE_ISLAND_TREASURE_BEACH_STARDUST                0
#define FLAG_HIDDEN_ITEM_ONE_ISLAND_TREASURE_BEACH_STARDUST_2              0
#define FLAG_HIDDEN_ITEM_ONE_ISLAND_TREASURE_BEACH_PEARL                   0
#define FLAG_HIDDEN_ITEM_ONE_ISLAND_TREASURE_BEACH_PEARL_2                 0
#define FLAG_HIDDEN_ITEM_ONE_ISLAND_TREASURE_BEACH_ULTRA_BALL              0
#define FLAG_HIDDEN_ITEM_ONE_ISLAND_TREASURE_BEACH_ULTRA_BALL_2            0
#define FLAG_HIDDEN_ITEM_ONE_ISLAND_TREASURE_BEACH_STAR_PIECE              0
#define FLAG_HIDDEN_ITEM_ONE_ISLAND_TREASURE_BEACH_BIG_PEARL               0
#define FLAG_HIDDEN_ITEM_TWO_ISLAND_CAPE_BRINK_RARE_CANDY                  0
#define FLAG_HIDDEN_ITEM_PEWTER_CITY_POKE_BALL                             0
#define FLAG_HIDDEN_ITEM_ROUTE3_ORAN_BERRY                                 0
#define FLAG_HIDDEN_ITEM_ROUTE4_PERSIM_BERRY                               0
#define FLAG_HIDDEN_ITEM_ROUTE24_PECHA_BERRY                               0
#define FLAG_HIDDEN_ITEM_ROUTE25_ORAN_BERRY                                0
#define FLAG_HIDDEN_ITEM_ROUTE25_BLUK_BERRY                                0
#define FLAG_HIDDEN_ITEM_ROUTE6_SITRUS_BERRY                               0
#define FLAG_HIDDEN_ITEM_ROUTE6_RARE_CANDY                                 0
#define FLAG_HIDDEN_ITEM_SSANNE_KITCHEN_PECHA_BERRY                        0
#define FLAG_HIDDEN_ITEM_SSANNE_KITCHEN_CHERI_BERRY                        0
#define FLAG_HIDDEN_ITEM_SSANNE_KITCHEN_CHESTO_BERRY                       0
#define FLAG_HIDDEN_ITEM_ROUTE9_RARE_CANDY                                 0
#define FLAG_HIDDEN_ITEM_UNUSED_0x7C                                       0
#define FLAG_HIDDEN_ITEM_ROUTE10_PERSIM_BERRY                              0
#define FLAG_HIDDEN_ITEM_ROUTE10_CHERI_BERRY                               0
#define FLAG_HIDDEN_ITEM_ROUTE8_RAWST_BERRY                                0
#define FLAG_HIDDEN_ITEM_ROUTE8_LUM_BERRY                                  0
#define FLAG_HIDDEN_ITEM_ROUTE8_LEPPA_BERRY                                0
#define FLAG_HIDDEN_ITEM_ROUTE12_RARE_CANDY                                0
#define FLAG_HIDDEN_ITEM_ROUTE12_LEFTOVERS                                 0
#define FLAG_HIDDEN_ITEM_ROUTE16_LEFTOVERS                                 0
#define FLAG_HIDDEN_ITEM_FUCHSIA_CITY_MAX_REVIVE                           0
#define FLAG_HIDDEN_ITEM_ROCKET_HIDEOUT_B4F_NET_BALL                       0
#define FLAG_HIDDEN_ITEM_SILPH_CO_2F_ULTRA_BALL                            0
#define FLAG_HIDDEN_ITEM_SILPH_CO_3F_PROTEIN                               0
#define FLAG_HIDDEN_ITEM_SILPH_CO_4F_IRON                                  0
#define FLAG_HIDDEN_ITEM_SILPH_CO_5F_PP_UP                                 0
#define FLAG_HIDDEN_ITEM_SILPH_CO_6F_CARBOS                                0
#define FLAG_HIDDEN_ITEM_SILPH_CO_7F_ZINC                                  0
#define FLAG_HIDDEN_ITEM_SILPH_CO_8F_NUGGET                                0
#define FLAG_HIDDEN_ITEM_SILPH_CO_9F_CALCIUM                               0
#define FLAG_HIDDEN_ITEM_SILPH_CO_10F_HP_UP                                0
#define FLAG_HIDDEN_ITEM_SILPH_CO_11F_REVIVE                               0
#define FLAG_HIDDEN_ITEM_ROUTE23_LUM_BERRY                                 0
#define FLAG_HIDDEN_ITEM_ROUTE23_SITRUS_BERRY                              0
#define FLAG_HIDDEN_ITEM_ROUTE23_ASPEAR_BERRY                              0
#define FLAG_HIDDEN_ITEM_ROUTE23_LEPPA_BERRY                               0
#define FLAG_HIDDEN_ITEM_ROUTE14_ZINC                                      0
#define FLAG_HIDDEN_ITEM_ROUTE9_CHESTO_BERRY                               0
#define FLAG_HIDDEN_ITEM_ROUTE10_NANAB_BERRY                               0
#define FLAG_HIDDEN_ITEM_ROUTE7_WEPEAR_BERRY                               0
#define FLAG_HIDDEN_ITEM_ROUTE20_STARDUST                                  0
#define FLAG_HIDDEN_ITEM_ROUTE21_NORTH_PEARL                               0
#define FLAG_HIDDEN_ITEM_ROUTE23_MAX_ELIXIR                                0
#define FLAG_HIDDEN_ITEM_ROUTE4_RAZZ_BERRY                                 0
#define FLAG_HIDDEN_ITEM_ROUTE14_PINAP_BERRY                               0
#define FLAG_HIDDEN_ITEM_MT_EMBER_EXTERIOR_FIRE_STONE                      0
#define FLAG_HIDDEN_ITEM_POKEMON_TOWER_7F_SOOTHE_BELL                      0
#define FLAG_HIDDEN_ITEM_NAVEL_ROCK_SUMMIT_SACRED_ASH                      0
#define FLAG_HIDDEN_ITEM_TWO_ISLAND_CAPE_BRINK_PP_MAX                      0
#define FLAG_HIDDEN_ITEM_MT_EMBER_EXTERIOR_ULTRA_BALL                      0
#define FLAG_HIDDEN_ITEM_THREE_ISLAND_DUNSPARCE_TUNNEL_NUGGET              0
#define FLAG_HIDDEN_ITEM_THREE_ISLAND_PP_UP                                0
#define FLAG_HIDDEN_ITEM_THREE_ISLAND_BOND_BRIDGE_MAX_REPEL                0
#define FLAG_HIDDEN_ITEM_THREE_ISLAND_BOND_BRIDGE_PEARL                    0
#define FLAG_HIDDEN_ITEM_THREE_ISLAND_BOND_BRIDGE_STARDUST                 0
#define FLAG_HIDDEN_ITEM_FOUR_ISLAND_PEARL                                 0
#define FLAG_HIDDEN_ITEM_FOUR_ISLAND_ULTRA_BALL                            0
#define FLAG_HIDDEN_ITEM_FIVE_ISLAND_MEMORIAL_PILLAR_BIG_PEARL             0
#define FLAG_HIDDEN_ITEM_FIVE_ISLAND_MEMORIAL_PILLAR_RAZZ_BERRY            0
#define FLAG_HIDDEN_ITEM_FIVE_ISLAND_MEMORIAL_PILLAR_SITRUS_BERRY          0
#define FLAG_HIDDEN_ITEM_FIVE_ISLAND_MEMORIAL_PILLAR_BLUK_BERRY            0
#define FLAG_HIDDEN_ITEM_FIVE_ISLAND_RESORT_GORGEOUS_NEST_BALL             0
#define FLAG_HIDDEN_ITEM_FIVE_ISLAND_RESORT_GORGEOUS_STARDUST              0
#define FLAG_HIDDEN_ITEM_FIVE_ISLAND_RESORT_GORGEOUS_STAR_PIECE            0
#define FLAG_HIDDEN_ITEM_FIVE_ISLAND_RESORT_GORGEOUS_STARDUST_2            0
#define FLAG_HIDDEN_ITEM_SIX_ISLAND_OUTCAST_ISLAND_STAR_PIECE              0
#define FLAG_HIDDEN_ITEM_SIX_ISLAND_OUTCAST_ISLAND_NET_BALL                0
#define FLAG_HIDDEN_ITEM_SIX_ISLAND_GREEN_PATH_ULTRA_BALL                  0
#define FLAG_HIDDEN_ITEM_SIX_ISLAND_WATER_PATH_ASPEAR_BERRY                0
#define FLAG_HIDDEN_ITEM_SIX_ISLAND_WATER_PATH_ORAN_BERRY                  0
#define FLAG_HIDDEN_ITEM_SIX_ISLAND_WATER_PATH_PINAP_BERRY                 0
#define FLAG_HIDDEN_ITEM_SIX_ISLAND_LEPPA_BERRY                            0
#define FLAG_HIDDEN_ITEM_SEVEN_ISLAND_TRAINER_TOWER_BIG_PEARL              0
#define FLAG_HIDDEN_ITEM_SEVEN_ISLAND_TRAINER_TOWER_PEARL                  0
#define FLAG_HIDDEN_ITEM_SEVEN_ISLAND_TRAINER_TOWER_NANAB_BERRY            0
#define FLAG_HIDDEN_ITEM_SEVEN_ISLAND_SEVAULT_CANYON_ENTRANCE_RAWST_BERRY  0
#define FLAG_HIDDEN_ITEM_VIRIDIAN_CITY_GYM_MACHO_BRACE                     0
#define FLAG_HIDDEN_ITEM_SSANNE_EXTERIOR_LAVA_COOKIE                       0

#define FLAG_DEFEATED_BROCK           0
#define FLAG_DEFEATED_MISTY           0
#define FLAG_DEFEATED_LT_SURGE        0
#define FLAG_DEFEATED_ERIKA           0
#define FLAG_DEFEATED_KOGA            0
#define FLAG_DEFEATED_SABRINA         0
#define FLAG_DEFEATED_BLAINE          0
#define FLAG_DEFEATED_LEADER_GIOVANNI 0
#define FLAG_DEFEATED_LORELEI         0
#define FLAG_DEFEATED_BRUNO           0
#define FLAG_DEFEATED_AGATHA          0
#define FLAG_DEFEATED_LANCE           0
#define FLAG_DEFEATED_CHAMP           0

#define FLAG_0x82A                                                  0
#define FLAG_0x82B                                                  0
#define FLAG_SYS_SET_TRAINER_CARD_PROFILE                           0
#define FLAG_0x82E                                                  0
#define FLAG_SYS_ON_CYCLING_ROAD                                    0
#define FLAG_0x831                                                  0
#define FLAG_0x832                                                  0
#define FLAG_0x833                                                  0
#define FLAG_0x835                                                  0
#define FLAG_0x836                                                  0
#define FLAG_0x838                                                  0 // Set, never read
#define FLAG_0x83A                                                  0
#define FLAG_SYS_SAW_HELP_SYSTEM_INTRO                              0
#define FLAG_0x83D                                                  0
#define FLAG_OPENED_START_MENU                                      0
#define FLAG_SYS_PC_STORAGE_DISABLED                                0
#define FLAG_SYS_SEVII_MAP_123                                      0
#define FLAG_SYS_SEVII_MAP_4567                                     0
#define FLAG_SYS_GOT_BERRY_POUCH                                    0
#define FLAG_SYS_UNLOCKED_TANOBY_RUINS                              0

// World Map Flags
#define FLAG_WORLD_MAP_PALLET_TOWN                                  0
#define FLAG_WORLD_MAP_VIRIDIAN_CITY                                0
#define FLAG_WORLD_MAP_PEWTER_CITY                                  0
#define FLAG_WORLD_MAP_CERULEAN_CITY                                0
#define FLAG_WORLD_MAP_LAVENDER_TOWN                                0
#define FLAG_WORLD_MAP_VERMILION_CITY                               0
#define FLAG_WORLD_MAP_CELADON_CITY                                 0
#define FLAG_WORLD_MAP_FUCHSIA_CITY                                 0
#define FLAG_WORLD_MAP_CINNABAR_ISLAND                              0
#define FLAG_WORLD_MAP_INDIGO_PLATEAU_EXTERIOR                      0
#define FLAG_WORLD_MAP_SAFFRON_CITY                                 0
#define FLAG_WORLD_MAP_ONE_ISLAND                                   FLAG_VISITED_ONE_ISLAND
#define FLAG_WORLD_MAP_TWO_ISLAND                                   FLAG_VISITED_TWO_ISLAND
#define FLAG_WORLD_MAP_THREE_ISLAND                                 FLAG_VISITED_THREE_ISLAND
#define FLAG_WORLD_MAP_FOUR_ISLAND                                  FLAG_VISITED_FOUR_ISLAND
#define FLAG_WORLD_MAP_FIVE_ISLAND                                  FLAG_VISITED_FIVE_ISLAND
#define FLAG_WORLD_MAP_SEVEN_ISLAND                                 FLAG_VISITED_SEVEN_ISLAND
#define FLAG_WORLD_MAP_SIX_ISLAND                                   FLAG_VISITED_SIX_ISLAND
#define FLAG_WORLD_MAP_ROUTE4_POKEMON_CENTER_1F                     0
#define FLAG_WORLD_MAP_ROUTE10_POKEMON_CENTER_1F                    0
#define FLAG_WORLD_MAP_VIRIDIAN_FOREST                              0
#define FLAG_WORLD_MAP_MT_MOON_1F                                   0
#define FLAG_WORLD_MAP_SSANNE_EXTERIOR                              0
#define FLAG_WORLD_MAP_UNDERGROUND_PATH_NORTH_SOUTH_TUNNEL          0
#define FLAG_WORLD_MAP_UNDERGROUND_PATH_EAST_WEST_TUNNEL            0
#define FLAG_WORLD_MAP_DIGLETTS_CAVE_B1F                            0
#define FLAG_WORLD_MAP_VICTORY_ROAD_1F                              0
#define FLAG_WORLD_MAP_ROCKET_HIDEOUT_B1F                           0
#define FLAG_WORLD_MAP_SILPH_CO_1F                                  0
#define FLAG_WORLD_MAP_POKEMON_MANSION_1F                           0
#define FLAG_WORLD_MAP_SAFARI_ZONE_CENTER                           0
#define FLAG_WORLD_MAP_POKEMON_LEAGUE_LORELEIS_ROOM                 0
#define FLAG_WORLD_MAP_ROCK_TUNNEL_1F                               0
#define FLAG_WORLD_MAP_SEAFOAM_ISLANDS_1F                           0
#define FLAG_WORLD_MAP_POKEMON_TOWER_1F                             0
#define FLAG_WORLD_MAP_CERULEAN_CAVE_1F                             0
#define FLAG_WORLD_MAP_POWER_PLANT                                  0
#define FLAG_WORLD_MAP_NAVEL_ROCK_EXTERIOR                          0
#define FLAG_WORLD_MAP_MT_EMBER_EXTERIOR                            0
#define FLAG_WORLD_MAP_THREE_ISLAND_BERRY_FOREST                    0
#define FLAG_WORLD_MAP_FOUR_ISLAND_ICEFALL_CAVE_ENTRANCE            0
#define FLAG_WORLD_MAP_FIVE_ISLAND_ROCKET_WAREHOUSE                 0
#define FLAG_WORLD_MAP_TRAINER_TOWER_LOBBY                          0
#define FLAG_WORLD_MAP_SIX_ISLAND_DOTTED_HOLE_1F                    0
#define FLAG_WORLD_MAP_FIVE_ISLAND_LOST_CAVE_ENTRANCE               0
#define FLAG_WORLD_MAP_SIX_ISLAND_PATTERN_BUSH                      0
#define FLAG_WORLD_MAP_SIX_ISLAND_ALTERING_CAVE                     0
#define FLAG_WORLD_MAP_SEVEN_ISLAND_TANOBY_RUINS_MONEAN_CHAMBER     0
#define FLAG_WORLD_MAP_THREE_ISLAND_DUNSPARCE_TUNNEL                0
#define FLAG_WORLD_MAP_SEVEN_ISLAND_SEVAULT_CANYON_TANOBY_KEY       0
#define FLAG_WORLD_MAP_BIRTH_ISLAND_EXTERIOR                        0

#endif

#if TESTING
#define TESTING_FLAGS_START                     0x5000
#define TESTING_FLAG_SLEEP_CLAUSE               (TESTING_FLAGS_START + 0x0)
#define TESTING_FLAG_INVERSE_BATTLE             (TESTING_FLAGS_START + 0x1)
#define TESTING_FLAG_TRAINER_SLIDES             (TESTING_FLAGS_START + 0x2)
#define TESTING_FLAG_UNUSED_3                   (TESTING_FLAGS_START + 0x3)
#define TESTING_FLAG_UNUSED_4                   (TESTING_FLAGS_START + 0x4)
#define TESTING_FLAG_UNUSED_5                   (TESTING_FLAGS_START + 0x5)
#define TESTING_FLAG_UNUSED_6                   (TESTING_FLAGS_START + 0x6)
#define TESTING_FLAG_UNUSED_7                   (TESTING_FLAGS_START + 0x7)
#endif // TESTING


#endif // GUARD_CONSTANTS_FLAGS_H
