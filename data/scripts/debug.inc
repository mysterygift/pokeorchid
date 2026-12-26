Debug_MessageEnd:
	waitmessage
	waitbuttonpress
	releaseall
	end

Debug_ShowFieldMessageStringVar4::
	special ShowFieldMessageStringVar4
	goto Debug_MessageEnd

Debug_CheatStart::
	setflag FLAG_SYS_POKEMON_GET
	setflag FLAG_RESCUED_BIRCH
	setflag FLAG_HIDE_SOUTH_TOSA_RESERVE_BIRCH_ZIGZAGOON_BATTLE
	setflag FLAG_ADVENTURE_STARTED
	clearflag FLAG_HIDE_TOSA_PORT_BIRCHS_LAB_BIRCH
	setflag FLAG_HIDE_SOUTH_TOSA_RESERVE_BIRCH_STARTERS_BAG
	setvar VAR_BIRCH_LAB_STATE, 2
	setvar VAR_SOUTHTOSARESERVE_STATE, 3
	givemon SPECIES_TREECKO, 20, ITEM_NONE
	givemon SPECIES_TORCHIC, 20, ITEM_NONE
	givemon SPECIES_MUDKIP, 20, ITEM_NONE
	givemon SPECIES_WAILMER, 20, ITEM_NONE, move1 = MOVE_SURF, move2 = MOVE_WATERFALL, move3 = MOVE_DIVE, move4 = MOVE_STRENGTH
	givemon SPECIES_TROPIUS, 20, ITEM_NONE, move1 = MOVE_FLY, move2 = MOVE_CUT, move3 = MOVE_ROCK_SMASH, move4 = MOVE_FLASH
	setflag FLAG_SYS_POKEDEX_GET
	special SetUnlockedPokedexFlags
	setflag FLAG_RECEIVED_POKEDEX_FROM_BIRCH
	setvar VAR_CABLE_CLUB_TUTORIAL_STATE, 2
	setflag FLAG_SYS_NATIONAL_DEX
	special EnableNationalPokedex
	setflag FLAG_RECEIVED_RUNNING_SHOES
	setflag FLAG_SYS_B_DASH
	setvar VAR_TOSA_PORT_STATE, 4 @ 4: Received Running Shoes
	setvar VAR_LITTLEROOT_INTRO_STATE, 7 @ 7: Told to go meet rival
	setvar VAR_LITTLEROOT_HOUSES_STATE_BRENDAN, 2 @ 2: Met Rival's Mom (and is corresponding gender)
	setvar VAR_LITTLEROOT_HOUSES_STATE_MAY, 2 @ 2: Met Rival's Mom (and is corresponding gender)
	setvar VAR_LITTLEROOT_RIVAL_STATE, 4 @ 4: Received Pokedex
	setflag FLAG_RECEIVED_BIKE
	additem ITEM_ACRO_BIKE
	setvar VAR_BRINEY_HOUSE_STATE, 1
	setvar VAR_ROUTE116_STATE, 2
	setflag FLAG_HIDE_ROUTE_116_MR_BRINEY
	setflag FLAG_BADGE01_GET
	setflag FLAG_BADGE02_GET
	setflag FLAG_BADGE03_GET
	setflag FLAG_BADGE04_GET
	setflag FLAG_BADGE05_GET
	setflag FLAG_BADGE06_GET
	setflag FLAG_BADGE07_GET
	setflag FLAG_BADGE08_GET
	setflag FLAG_VISITED_TOSA_PORT
	setflag FLAG_VISITED_TELOK_TOWN
	setflag FLAG_VISITED_DEWFORD_TOWN
	setflag FLAG_VISITED_LAVARIDGE_TOWN
	setflag FLAG_VISITED_FALLARBOR_TOWN
	setflag FLAG_VISITED_VERDANTURF_TOWN
	setflag FLAG_VISITED_PACIFIDLOG_TOWN
	setflag FLAG_VISITED_PETALBURG_CITY
	setflag FLAG_VISITED_SLATEPORT_CITY
	setflag FLAG_VISITED_MAUVILLE_CITY
	setflag FLAG_VISITED_RUSTBORO_CITY
	setflag FLAG_VISITED_FORTREE_CITY
	setflag FLAG_VISITED_LILYCOVE_CITY
	setflag FLAG_VISITED_MOSSDEEP_CITY
	setflag FLAG_VISITED_SOOTOPOLIS_CITY
	setflag FLAG_VISITED_EVER_GRANDE_CITY
	setflag FLAG_LANDMARK_POKEMON_LEAGUE
	setflag FLAG_LANDMARK_BATTLE_FRONTIER
	clearflag FLAG_HIDE_BRINEYS_HOUSE_MR_BRINEY
	clearflag FLAG_HIDE_BRINEYS_HOUSE_PEEKO
	release
	end

Debug_CheatStartFrlg::
	setflag FLAG_SYS_POKEMON_GET
	setflag FLAG_PALLET_LADY_NOT_BLOCKING_SIGN
	setflag FLAG_OPENED_START_MENU
	setflag FLAG_VISITED_OAKS_LAB
	setflag FLAG_BEAT_RIVAL_IN_OAKS_LAB
	givemon SPECIES_BULBASAUR, 20, ITEM_NONE
	givemon SPECIES_CHARMANDER, 20, ITEM_NONE
	givemon SPECIES_SQUIRTLE, 20, ITEM_NONE
	givemon SPECIES_PSYDUCK, 20, ITEM_NONE, move1 = MOVE_SURF, move2 = MOVE_WATERFALL, move3 = MOVE_STRENGTH, move4 = MOVE_ROCK_SMASH
	givemon SPECIES_FARFETCHD, 20, ITEM_NONE, move1 = MOVE_FLY, move2 = MOVE_CUT, move3 = MOVE_FLASH, move4 = MOVE_FURY_ATTACK
	clearflag FLAG_HIDE_OAK_IN_HIS_LAB
	setflag FLAG_HIDE_RIVAL_IN_LAB
	setvar VAR_MAP_SCENE_PALLET_TOWN_OAK, 1 @ prevents Oak scene when trying to enter Route 1
	setflag FLAG_SYS_POKEDEX_GET
	special SetUnlockedPokedexFlags
	setvar VAR_MAP_SCENE_PALLET_TOWN_PROFESSOR_OAKS_LAB, 6 @ state after handing in parcel and getting pokedex
	setvar VAR_MAP_SCENE_VIRIDIAN_CITY_MART, 2
	setvar VAR_MAP_SCENE_VIRIDIAN_CITY_OLD_MAN, 1
	setvar VAR_MAP_SCENE_PALLET_TOWN_RIVALS_HOUSE, 1
	setvar VAR_MAP_SCENE_ROUTE22, 1
	setvar VAR_MAP_SCENE_POKEMON_CENTER_TEALA, 1 @ end
	setflag FLAG_SYS_NATIONAL_DEX
	special EnableNationalPokedex
	setflag FLAG_SYS_B_DASH
	setflag FLAG_BADGE01_GET
	setflag FLAG_BADGE02_GET
	setflag FLAG_BADGE03_GET
	setflag FLAG_BADGE04_GET
	setflag FLAG_BADGE05_GET
	setflag FLAG_BADGE06_GET
	setflag FLAG_BADGE07_GET
	setflag FLAG_BADGE08_GET
	setflag FLAG_GOT_BIKE_VOUCHER
	setflag FLAG_GOT_BICYCLE
	additem ITEM_BICYCLE
	setflag FLAG_WORLD_MAP_PALLET_TOWN
	setflag FLAG_WORLD_MAP_VIRIDIAN_CITY
	setflag FLAG_WORLD_MAP_PEWTER_CITY
	setflag FLAG_WORLD_MAP_ROUTE4_POKEMON_CENTER_1F
	setflag FLAG_WORLD_MAP_CERULEAN_CITY
	setflag FLAG_WORLD_MAP_VERMILION_CITY
	setflag FLAG_WORLD_MAP_ROUTE10_POKEMON_CENTER_1F
	setflag FLAG_WORLD_MAP_LAVENDER_TOWN
	setflag FLAG_WORLD_MAP_CELADON_CITY
	setflag FLAG_WORLD_MAP_FUCHSIA_CITY
	setflag FLAG_WORLD_MAP_SAFFRON_CITY
	setflag FLAG_WORLD_MAP_CINNABAR_ISLAND
	setflag FLAG_WORLD_MAP_INDIGO_PLATEAU_EXTERIOR
	setflag FLAG_WORLD_MAP_ONE_ISLAND
	setflag FLAG_WORLD_MAP_TWO_ISLAND
	setflag FLAG_WORLD_MAP_THREE_ISLAND
	setflag FLAG_WORLD_MAP_FOUR_ISLAND
	setflag FLAG_WORLD_MAP_FIVE_ISLAND
	setflag FLAG_WORLD_MAP_SIX_ISLAND
	setflag FLAG_VISITED_EIGHT_ISLAND
	setflag FLAG_VISITED_NINE_ISLAND
	setflag FLAG_WORLD_MAP_SEVEN_ISLAND
	release
	end

Debug_FlagsNotSetOverworldConfigMessage::
	message Debug_FlagsNotSetOverworldConfigMessage_Text
	goto Debug_MessageEnd

Debug_FlagsNotSetOverworldConfigMessage_Text:
	.string "Feature unavailable!\n"
	.string "Please define a usable flag in:\l"
	.string "'include/config/overworld.h'!$"

Debug_FlagsNotSetBattleConfigMessage::
	message Debug_FlagsNotSetBattleConfigMessage_Text
	goto Debug_MessageEnd

Debug_FlagsNotSetBattleConfigMessage_Text:
	.string "Feature unavailable!\n"
	.string "Please define a usable flag in:\l"
	.string "'include/config/battle.h'!$"

Debug_VarsNotSetBattleConfigMessage::
	message Debug_VarsNotSetBattleConfigMessage_Text
	goto Debug_MessageEnd

Debug_VarsNotSetBattleConfigMessage_Text:
	.string "Feature unavailable!\n"
	.string "Please define a usable var in:\l"
	.string "'include/config/battle.h'!$"

Debug_BoxFilledMessage::
	message Debug_BoxFilledMessage_Text
	goto Debug_MessageEnd

Debug_BoxFilledMessage_Text:
	.string "Storage boxes filled!$"

Debug_EventScript_CheckEVs::
	lockall
	getpartysize
	goto_if_eq VAR_RESULT, 0, Debug_NoPokemon
	special ChoosePartyMon
	goto_if_ge VAR_0x8004, PARTY_SIZE, Debug_EventScript_CheckEVs_End
	callnative Script_GetChosenMonOffensiveEVs
	msgbox Debug_EventScript_Text_OffensiveEVs, MSGBOX_DEFAULT
	callnative Script_GetChosenMonDefensiveEVs
	msgbox Debug_EventScript_Text_DefensiveEVs, MSGBOX_DEFAULT
Debug_EventScript_CheckEVs_End::
	releaseall
	end

Debug_EventScript_Text_OffensiveEVs:
	.string "ATK EVs: {STR_VAR_1}, SPATK EVs: {STR_VAR_2}, SPEED EVs: {STR_VAR_3}$"

Debug_EventScript_Text_DefensiveEVs:
	.string "HP EVs: {STR_VAR_1}, DEF EVs: {STR_VAR_2}, SPDEF EVs: {STR_VAR_3}$"

Debug_EventScript_CheckIVs::
	lockall
	getpartysize
	goto_if_eq VAR_RESULT, 0, Debug_NoPokemon
	special ChoosePartyMon
	goto_if_ge VAR_0x8004, PARTY_SIZE, Debug_EventScript_CheckIVs_End
	callnative Script_GetChosenMonOffensiveIVs
	msgbox Debug_EventScript_Text_OffensiveIVs, MSGBOX_DEFAULT
	callnative Script_GetChosenMonDefensiveIVs
	msgbox Debug_EventScript_Text_DefensiveIVs, MSGBOX_DEFAULT
Debug_EventScript_CheckIVs_End::
	releaseall
	end

Debug_EventScript_Text_OffensiveIVs:
	.string "ATK IVs: {STR_VAR_1}, SPATK IVs: {STR_VAR_2}, SPEED IVs: {STR_VAR_3}$"

Debug_EventScript_Text_DefensiveIVs:
	.string "HP IVs: {STR_VAR_1}, DEF IVs: {STR_VAR_2}, SPDEF IVs: {STR_VAR_3}$"

Debug_EventScript_CasinoBlackjack::
	lockall
	special PlayBlackjack
	releaseall
	end

Debug_EventScript_CasinoLiarsDice::
	lockall
	special PlayLiarsDice
	releaseall
	end

Debug_EventScript_CasinoLuckyWheel::
	lockall
	special PlayLuckyWheel
	releaseall
	end

Debug_EventScript_Script_1::
	release
	end

Debug_EventScript_Script_2::
	release
	end

Debug_EventScript_Script_3::
	release
	end

Debug_EventScript_Script_4::
	release
	end

Debug_EventScript_Script_5::
	release
	end

Debug_EventScript_Script_6::
	release
	end

Debug_EventScript_Script_7::
	release
	end

Debug_EventScript_Script_8::
	release
	end

@ Orchard Avenue as new, with Larry's badge so the terminal is open
Debug_EventScript_OrchardReset::
	setflag FLAG_BADGE07_GET
	callnative OrchardAvenue_DebugReset
	release
	end

@ One of every shop. Leave and come back to see them.
Debug_EventScript_OrchardOpenAll::
	setflag FLAG_BADGE07_GET
	callnative OrchardAvenue_DebugOpenAll
	release
	end

@ A day passes on the avenue only: takings, trend, sold-out lines, new shoppers if you're there
Debug_EventScript_OrchardNextDay::
	callnative OrchardAvenue_DebugNextDay
	release
	end

Debug_EventScript_OrchardLevelUp::
	callnative OrchardAvenue_DebugLevelUp
	release
	end

@ The ranch before anybody's opened the road, with nobody in the herd. Whoever's there goes for good
Debug_EventScript_RanchReset::
	callnative Ranch_DebugReset
	release
	end

@ The road, with the farm's land clear, and Deng's number. The paddock is still to buy
Debug_EventScript_RanchOpen::
	callnative Ranch_DebugOpen
	startquest QUEST_RANCH_PADDOCK
	release
	end

@ The paddock, with a Pokémon of each sort in every place that's left, and a full feed bin
Debug_EventScript_RanchFill::
	callnative Ranch_DebugFill
	release
	end

@ Feeding, and whatever they make, without the clock
Debug_EventScript_RanchNextDay::
	callnative Ranch_DebugNextDay
	release
	end

@ Whatever Deng's asked for is done. Go and see Deng about it
Debug_EventScript_RanchNextQuest::
	callnative Ranch_DebugNextQuest
	buffernumberstring STR_VAR_1, VAR_RESULT
	msgbox Debug_Text_RanchNextQuest, MSGBOX_DEFAULT
	release
	end

Debug_Text_RanchNextQuest:
	.string "Ranch quest {STR_VAR_1} is done. Talk to Deng.$"

@ On the next step, if there's news and the map allows it
Debug_EventScript_RanchRing::
	callnative Ranch_DebugRing
	release
	end

@ The sixth lesson, the hatchery, two pairs and an egg from each. Whoever was in the herd goes for good
Debug_EventScript_RanchBreed::
	callnative Ranch_DebugBreed
	release
	end

@ On the farm's notice board, if two of the herd get along
Debug_EventScript_RanchOrder::
	callnative Ranch_DebugOrder
	release
	end

@ Through PAK_STORY_*, then none of it. At the third step the receipts are in the Bag; before it, they aren't
Debug_EventScript_PakNextStep::
	addvar VAR_PAK_STORY, 1
	goto_if_le VAR_PAK_STORY, PAK_STORY_HOLON, Debug_EventScript_PakReceipts
	setvar VAR_PAK_STORY, PAK_STORY_NONE
	removeitem ITEM_RECEIPTS
	cleartrainerflag TRAINER_PAK_STORY_DESMOND
	cleartrainerflag TRAINER_PAK_STORY_PRISCILLA
	cleartrainerflag TRAINER_PAK_STORY_LIM
	cleartrainerflag TRAINER_PAK_STORY_SOREN
Debug_EventScript_PakReceipts:
	goto_if_lt VAR_PAK_STORY, PAK_STORY_STAMP, Debug_EventScript_PakSay
	settrainerflag TRAINER_PAK_STORY_DESMOND
	settrainerflag TRAINER_PAK_STORY_PRISCILLA
	settrainerflag TRAINER_PAK_STORY_LIM
	checkitem ITEM_RECEIPTS
	goto_if_eq VAR_RESULT, TRUE, Debug_EventScript_PakSay
	additem ITEM_RECEIPTS
Debug_EventScript_PakSay:
	buffernumberstring STR_VAR_1, VAR_PAK_STORY
	msgbox Debug_Text_PakNextStep, MSGBOX_DEFAULT
	release
	end

Debug_Text_PakNextStep:
	.string "Pak's story is at step {STR_VAR_1}.$"

@ Through CHOI_STORY_*, then none of it, with everybody ready for another battle
Debug_EventScript_ChoiNextStep::
	addvar VAR_CHOI_STORY, 1
	goto_if_le VAR_CHOI_STORY, CHOI_STORY_EON, Debug_EventScript_ChoiSay
	setvar VAR_CHOI_STORY, CHOI_STORY_NONE
	cleartrainerflag TRAINER_CHOI_STORY_BAKRI
	cleartrainerflag TRAINER_CHOI_STORY_DINESH
	cleartrainerflag TRAINER_CHOI_STORY_OSMAN
	cleartrainerflag TRAINER_TYCOON_CHOI
Debug_EventScript_ChoiSay:
	buffernumberstring STR_VAR_1, VAR_CHOI_STORY
	msgbox Debug_Text_ChoiNextStep, MSGBOX_DEFAULT
	release
	end

Debug_Text_ChoiNextStep:
	.string "Choi's story is at step {STR_VAR_1}.$"

@ Rice cut, met, then forgotten. Leave the map and come back
Debug_EventScript_CarmineNextStep::
	callnative Kitakami_DebugNextStep
	buffernumberstring STR_VAR_1, VAR_RESULT
	msgbox Debug_Text_CarmineNextStep, MSGBOX_DEFAULT
	release
	end

Debug_Text_CarmineNextStep:
	.string "Carmine's story is at step {STR_VAR_1}.\n"
	.string "0: nothing, 1: rice cut, 2: met,\l"
	.string "3: told, 4: the hunt, 5: caught$"

@ Another batch of mochi and another tale, without waiting for the next market
Debug_EventScript_CarmineNextBatch::
	callnative Kitakami_DebugNextBatch
	release
	end

@ Okidogi, Munkidori or Fezandipiti, in turn. It starts the hunt if it hasn't begun
Debug_EventScript_CarmineBringRoamer::
	callnative Kitakami_DebugBringRoamer
	goto_if_eq VAR_RESULT, FALSE, Debug_EventScript_CarmineNoRoamer
	msgbox Debug_Text_CarmineBringRoamer, MSGBOX_DEFAULT
	release
	end

@ For another go on the same day
Debug_EventScript_CarminePecharunt::
	callnative Kitakami_DebugPecharunt
	release
	end

Debug_EventScript_CarmineNoRoamer:
	msgbox Debug_Text_CarmineNoRoamer, MSGBOX_DEFAULT
	release
	end

Debug_Text_CarmineBringRoamer:
	.string "{STR_VAR_1} is on this map.\n"
	.string "Walk in the grass to meet it.$"

Debug_Text_CarmineNoRoamer:
	.string "None of the three is on the run.$"

@ Everything Deng builds, ¥20,000 in the account and somebody in each job
Debug_EventScript_RanchHands::
	callnative Ranch_DebugHands
	release
	end

@ What the hands sell, their wages, the costs and the loan, as if yesterday had been a market day
Debug_EventScript_RanchMarket::
	callnative Ranch_DebugMarket
	release
	end

@ 9 AM on the day of the next show, with a ring to hold it in. Leave the ranch and come back to see it
Debug_EventScript_RanchShow::
	callnative RanchShow_DebugNext
	release
	end

@ Finished, and Champion. Come in by the road to find him
Debug_EventScript_RanchSailor::
	callnative Ranch_DebugSailor
	release
	end

@ Pinestamp at its next level, and round again after Harvest Town. Deng hasn't said so yet. Leave town and come back to see it
Debug_EventScript_TownLevel::
	callnative RanchTown_DebugLevelUp
	msgbox Debug_Text_TownLevel, MSGBOX_DEFAULT
	release
	end

Debug_Text_TownLevel:
	.string "Pinestamp: level {STR_VAR_1}, “{STR_VAR_2}”.$"

@ The street lamps, the school's garden and the public day care
Debug_EventScript_TownProjects::
	callnative RanchTown_DebugProjects
	release
	end

@ The allotments before Uncle Seng's offer. Leave and come back for his scene
Debug_EventScript_AllotmentReset::
	callnative Allotment_DebugReset
	release
	end

@ The bed, the pail and a dozen of every seed
Debug_EventScript_AllotmentSeeds::
	callnative Allotment_DebugSeeds
	release
	end

@ All nine crops in the bed, just sown
Debug_EventScript_AllotmentPlantAll::
	callnative Allotment_DebugPlantAll
	release
	end

@ Every plot moves on a stage
Debug_EventScript_AllotmentGrow::
	callnative Allotment_DebugGrow
	release
	end

@ Seeds, and 12 of everything that can be sold
Debug_EventScript_AllotmentFillStore::
	callnative Allotment_DebugFillStore
	release
	end

@ 6 AM next Wednesday or Saturday. Come into town afterwards: the stalls are set up on arrival
Debug_EventScript_AllotmentNextMarket::
	callnative Allotment_DebugNextMarket
	release
	end

@ The cottage bed can be used straight away
Debug_EventScript_AllotmentTired::
	callnative Allotment_DebugTired
	release
	end

@ The tycoon's old pitch is the player's, and all its shoppers are still to come. Come into town afterwards, on a market day
Debug_EventScript_AllotmentPitch::
	callnative Allotment_DebugPitch
	release
	end

@ The morning of the next harvest festival, with everything it waits for. Come into town afterwards
Debug_EventScript_AllotmentFestival::
	callnative Allotment_DebugFestival
	release
	end

@ The next overgrown piece
Debug_EventScript_AllotmentClearLand::
	callnative Allotment_DebugClearLand
	release
	end

@ The brush and the rockfall, without the scene
Debug_EventScript_AllotmentOpenPath::
	callnative Allotment_DebugOpenPath
	release
	end

@ One more each time, then none again
Debug_EventScript_AllotmentTerrace::
	callnative Allotment_DebugTerrace
	buffernumberstring STR_VAR_1, VAR_RESULT
	msgbox Debug_Text_AllotmentTerrace, MSGBOX_DEFAULT
	release
	end

Debug_Text_AllotmentTerrace:
	.string "Terraces rebuilt: {STR_VAR_1} of 4.$"

@ Every strip that's been planted
Debug_EventScript_AllotmentRice::
	callnative Allotment_DebugRice
	release
	end

@ All seven, and some compost. Leave and come back for the tractor
Debug_EventScript_AllotmentUpgrades::
	callnative Allotment_DebugUpgrades
	release
	end

@ Then talk to Uncle Seng
Debug_EventScript_AllotmentLessons::
	callnative Allotment_DebugLessons
	release
	end

@ One more heart with everybody, and a new day for chats, gifts and treats
Debug_EventScript_AllotmentHearts::
	callnative Allotment_DebugHearts
	release
	end

@ Three new orders on the notice board
Debug_EventScript_AllotmentOrders::
	callnative Allotment_DebugOrders
	release
	end

@ Five bags of each
Debug_EventScript_AllotmentMulch::
	callnative Allotment_DebugMulch
	release
	end

@ A partner in all four stalls, then a co-owner, then out of them all again (which forgets the recipes, too)
Debug_EventScript_AllotmentStakes::
	callnative Allotment_DebugStakes
	release
	end

@ Every recipe, however it's learnt
Debug_EventScript_AllotmentRecipes::
	callnative Allotment_DebugRecipes
	release
	end

@ Everything being made is ready to collect
Debug_EventScript_AllotmentFinishJobs::
	callnative Allotment_DebugFinishJobs
	release
	end

@ The cottage with its kitchen, then the extension as well, then neither. Go in afterwards
Debug_EventScript_AllotmentCottage::
	callnative Allotment_DebugCottage
	release
	end

@ A bit of everything for the cottage
Debug_EventScript_AllotmentFurniture::
	callnative Cottage_DebugFurniture
	release
	end

@ Villa de Pula (docs/orchid/battle_resort.md): the keys, and then the same again takes them back and empties it
Debug_EventScript_VillaKeys::
	callnative Villa_DebugKeys
	release
	end

@ The next time the player comes to the town it has visitors, then the Ribbon Syndicate, then the contests
Debug_EventScript_VillaNextStep::
	callnative Villa_DebugNextStep
	release
	end

@ The tycoon (docs/orchid/pinestamp_tycoon.md): none, the offer, undercutting, the squeeze, the Co-op, gone. Then none again, with
@ everything about him forgotten. The town changes the next time the player comes to it
Debug_EventScript_TycoonAct::
	callnative Allotment_DebugAct
	switch VAR_RESULT
	case ALLOTMENT_ACT_NONE, Debug_EventScript_TycoonAct_None
	case ALLOTMENT_ACT_OFFER, Debug_EventScript_TycoonAct_Offer
	case ALLOTMENT_ACT_UNDERCUT, Debug_EventScript_TycoonAct_Undercut
	case ALLOTMENT_ACT_SQUEEZE, Debug_EventScript_TycoonAct_Squeeze
	case ALLOTMENT_ACT_CO_OP, Debug_EventScript_TycoonAct_CoOp
	msgbox Debug_Text_TycoonAct_Over, MSGBOX_DEFAULT
	release
	end
Debug_EventScript_TycoonAct_None::
	msgbox Debug_Text_TycoonAct_None, MSGBOX_DEFAULT
	release
	end
Debug_EventScript_TycoonAct_Offer::
	msgbox Debug_Text_TycoonAct_Offer, MSGBOX_DEFAULT
	release
	end
Debug_EventScript_TycoonAct_Undercut::
	msgbox Debug_Text_TycoonAct_Undercut, MSGBOX_DEFAULT
	release
	end
Debug_EventScript_TycoonAct_Squeeze::
	msgbox Debug_Text_TycoonAct_Squeeze, MSGBOX_DEFAULT
	release
	end
Debug_EventScript_TycoonAct_CoOp::
	msgbox Debug_Text_TycoonAct_CoOp, MSGBOX_DEFAULT
	release
	end

Debug_Text_TycoonAct_None:
	.string "Act: none. He hasn't come.$"
Debug_Text_TycoonAct_Offer:
	.string "Act 1: the offer.$"
Debug_Text_TycoonAct_Undercut:
	.string "Act 2: undercutting.$"
Debug_Text_TycoonAct_Squeeze:
	.string "Act 3: the squeeze.$"
Debug_Text_TycoonAct_CoOp:
	.string "Act 5: the Co-op, at the next\nmarket.$"
Debug_Text_TycoonAct_Over:
	.string "Over. He's been beaten.$"

@ None, refused, signed, ended
Debug_EventScript_TycoonContract::
	callnative Allotment_DebugContract
	switch VAR_RESULT
	case ALLOTMENT_CONTRACT_NONE, Debug_EventScript_TycoonContract_None
	case ALLOTMENT_CONTRACT_REFUSED, Debug_EventScript_TycoonContract_Refused
	case ALLOTMENT_CONTRACT_SIGNED, Debug_EventScript_TycoonContract_Signed
	msgbox Debug_Text_TycoonContract_Ended, MSGBOX_DEFAULT
	release
	end
Debug_EventScript_TycoonContract_None::
	msgbox Debug_Text_TycoonContract_None, MSGBOX_DEFAULT
	release
	end
Debug_EventScript_TycoonContract_Refused::
	msgbox Debug_Text_TycoonContract_Refused, MSGBOX_DEFAULT
	release
	end
Debug_EventScript_TycoonContract_Signed::
	msgbox Debug_Text_TycoonContract_Signed, MSGBOX_DEFAULT
	release
	end

Debug_Text_TycoonContract_None:
	.string "Contract: not asked yet.$"
Debug_Text_TycoonContract_Refused:
	.string "Contract: refused.$"
Debug_Text_TycoonContract_Signed:
	.string "Contract: signed.$"
Debug_Text_TycoonContract_Ended:
	.string "Contract: ended by the player.$"

@ 25, 50, 75, then 0 again. Only while he's trading
Debug_EventScript_TycoonGrip::
	callnative Allotment_DebugGrip
	buffernumberstring STR_VAR_1, VAR_RESULT
	msgbox Debug_Text_TycoonGrip, MSGBOX_DEFAULT
	release
	end

Debug_Text_TycoonGrip:
	.string "Grip: {STR_VAR_1}$"

@ The casino's back rooms: shut, opened, machines, ledger, Shelly, gone, reopened. Then shut again, with the goons back in it. The
@ maps change the next time the player comes to them
@ Ready to start, then through CHOI_TIKSI_*, then back to ready with everybody up for another battle. Sets what has to come first, too
Debug_EventScript_ChoiTiksiNextStep::
	setflag FLAG_TEAM_TORRENT_FINISHED
	goto_if_lt VAR_CHOI_STORY, CHOI_STORY_EON, Debug_EventScript_ChoiTiksiReady
	addvar VAR_CHOI_TIKSI, 1
	goto_if_lt VAR_CHOI_TIKSI, CHOI_TIKSI_LOG, Debug_EventScript_ChoiTiksiSay
	setflag FLAG_TYCOON_CHOI_FINISHED
	goto_if_le VAR_CHOI_TIKSI, CHOI_TIKSI_AWAKE, Debug_EventScript_ChoiTiksiSay
Debug_EventScript_ChoiTiksiReady:
	setvar VAR_CHOI_STORY, CHOI_STORY_EON
	setvar VAR_CHOI_TIKSI, CHOI_TIKSI_NONE
	clearflag FLAG_TYCOON_CHOI_FINISHED
	cleartrainerflag TRAINER_TYCOON_CHOI_TIKSI
	cleartrainerflag TRAINER_CORWIN
	cleartrainerflag TRAINER_TULLY
	cleartrainerflag TRAINER_AMBROSE
	cleartrainerflag TRAINER_TORRENT_COVE_1
	cleartrainerflag TRAINER_TORRENT_COVE_2
	cleartrainerflag TRAINER_TORRENT_COVE_3
Debug_EventScript_ChoiTiksiSay:
	buffernumberstring STR_VAR_1, VAR_CHOI_TIKSI
	msgbox Debug_Text_ChoiTiksi, MSGBOX_DEFAULT
	release
	end

Debug_Text_ChoiTiksi:
	.string "Choi in Tiksi: step {STR_VAR_1} of 3.$"

Debug_EventScript_JuranCasino::
	callnative JuranCasino_DebugState
	buffernumberstring STR_VAR_1, VAR_RESULT
	msgbox Debug_Text_JuranCasino, MSGBOX_DEFAULT
	release
	end

Debug_Text_JuranCasino:
	.string "Juran casino: step {STR_VAR_1} of 6.$"

Debug_EventScript_AllotmentEmptyStore::
	callnative Allotment_DebugEmptyStore
	release
	end

Debug_EventScript_GiveCut::
	giveitem ITEM_HM01
	release
	end

Debug_CheckSaveBlock::
	callnative CheckSaveBlock1Size
	msgbox Debug_SaveBlock1Size, MSGBOX_DEFAULT
	callnative CheckSaveBlock2Size
	msgbox Debug_SaveBlock2Size, MSGBOX_DEFAULT
	callnative CheckSaveBlock3Size
	msgbox Debug_SaveBlock3Size, MSGBOX_DEFAULT
	callnative CheckPokemonStorageSize
	msgbox Debug_PokemonStorageSize, MSGBOX_DEFAULT
	release
	end

Debug_SaveBlock1Size::
	.string "SaveBlock1 size: {STR_VAR_1}b/{STR_VAR_2}b.\n"
	.string "Free space: {STR_VAR_3}b.$"

Debug_SaveBlock2Size::
	.string "SaveBlock2 size: {STR_VAR_1}b/{STR_VAR_2}b.\n"
	.string "Free space: {STR_VAR_3}b.$"

Debug_SaveBlock3Size::
	.string "SaveBlock3 size: {STR_VAR_1}b/{STR_VAR_2}b.\n"
	.string "Free space: {STR_VAR_3}b.$"

Debug_PokemonStorageSize::
	.string "{PKMN}Storage size: {STR_VAR_1}b/{STR_VAR_2}b.\n"
	.string "Free space: {STR_VAR_3}b.$"

Debug_CheckROMSpace::
	callnative CheckROMSize
	msgbox Debug_ROMSize, MSGBOX_DEFAULT
	release
	end

Debug_ROMSize::
	.string "ROM size: {STR_VAR_1}MB/32MB.\n"
	.string "Free space: {STR_VAR_2}MB.$"

Debug_HatchAnEgg::
	lockall
	getpartysize
	goto_if_eq VAR_RESULT, 0, Debug_NoPokemon
	special ChoosePartyMon
	goto_if_ge VAR_0x8004, PARTY_SIZE, Debug_HatchAnEgg_End
	specialvar VAR_RESULT, ScriptGetPartyMonSpecies
	goto_if_ne VAR_RESULT, SPECIES_EGG, DebugScript_HatchAnEgg_CantForceHatch
	special EggHatch
Debug_HatchAnEgg_End::
	releaseall
	end

Debug_NoPokemon::
	msgbox DebugScript_Text_EmptyParty, MSGBOX_DEFAULT
	releaseall
	end

DebugScript_HatchAnEgg_CantForceHatch::
	msgbox DebugScript_HatchAnEgg_Text_NotAnEgg, MSGBOX_DEFAULT
	releaseall
	end

DebugScript_Text_EmptyParty::
	.string "You have no Pokémon nor Eggs.$"

DebugScript_HatchAnEgg_Text_NotAnEgg::
	.string "That's not a Pokémon Egg.$"

DebugScript_ZeroDaycareMons::
	msgbox DebugText_DaycareNoPokemon, MSGBOX_DEFAULT
	releaseall
	end

DebugScript_OneDaycareMons::
	msgbox DebugText_DaycareOnePokemon, MSGBOX_DEFAULT
	releaseall
	end

DebugScript_DaycareMonsNotCompatible::
	msgbox DebugText_DaycarePokemonNotCompatible, MSGBOX_DEFAULT
	releaseall
	end

DebugText_DaycareNoPokemon:
	.string "You have no Pokémon at Daycare.$"

DebugText_DaycareOnePokemon:
	.string "You have only one Pokémon at Daycare.$"

DebugText_DaycarePokemonNotCompatible:
	.string "Your Pokémon at Daycare can't\nhave babies together!$"

Debug_ShowExpansionVersion::
	callnative BufferExpansionVersion
	msgbox Debug_ExpansionVersion, MSGBOX_DEFAULT
	release
	end

Debug_ExpansionVersion:
	.string "pokeemerald-expansion {STR_VAR_1}$"

Debug_Follower_NPC_Not_Enabled::
	msgbox Debug_Enable_To_Use_Follower_NPCs, MSGBOX_DEFAULT
	release
	end

Debug_Enable_To_Use_Follower_NPCs:
	.string "Feature unavailable.\nSet FNPC_ENABLE_NPC_FOLLOWERS to\lTRUE in 'include/config/follower_npc.h'.$"

Debug_Follower_NPC_Event_Script::
	lock
	facefollowernpc
	msgbox Debug_Follower_NPC_Test_Message, MSGBOX_DEFAULT
	releaseall
	end

Debug_Follower_NPC_Test_Message:
	.string "This is a Follower NPC test.$"

Debug_EventScript_Steven_Multi::
	call MossdeepCity_SpaceCenter_2F_EventScript_ChoosePartyForMultiBattle
	release
	end

Debug_EventScript_WallyTutorial::
	special SavePlayerParty
	special LoadWallyZigzagoon
	special StartWallyTutorialBattle
	special LoadPlayerParty
	release
	end

Debug_BerryPestsDisabled::
	msgbox DebugText_BerryPestsDisabled, MSGBOX_DEFAULT
	release
	end

DebugText_BerryPestsDisabled:
	.string "OW_BERRY_PESTS is disabled.\n"
	.string "Unable to force pests onto berry trees.$"

Debug_BerryWeedsDisabled::
	msgbox DebugText_BerryWeedsDisabled, MSGBOX_DEFAULT
	release
	end

DebugText_BerryWeedsDisabled:
	.string "OW_BERRY_WEEDS is disabled.\n"
	.string "Unable to force weeds onto berry trees.$"

Debug_EventScript_InflictStatus1::
	lockall
	getpartysize
	goto_if_eq VAR_RESULT, 0, Debug_NoPokemon
	dynmultipush Debug_EventScript_InflictStatus1_Text_Single, 0
	dynmultipush Debug_EventScript_InflictStatus1_Text_PartyWide, 1
	dynmultipush Debug_EventScript_InflictStatus1_Text_Close, 2
	dynmultistack 0, 0, FALSE, 3 FALSE, 0, NULL
	switch VAR_RESULT
	case 0, Debug_EventScript_InflictStatus1_Single
	case 1, Debug_EventScript_InflictStatus1_Party
	case 2, Debug_EventScript_InflictStatus1_Close
Debug_EventScript_InflictStatus1_Close:
	releaseall
	end

Debug_EventScript_InflictStatus1_Single:
	special ChoosePartyMon
	goto_if_ge VAR_0x8004, PARTY_SIZE, Debug_EventScript_InflictStatus1_Close
	specialvar VAR_RESULT, ScriptGetPartyMonSpecies
	goto_if_eq VAR_RESULT, SPECIES_EGG, Debug_EventScript_InflictStatus1_Close
	dynmultipush Debug_EventScript_InflictStatus1_Text_Poison, 0
	dynmultipush Debug_EventScript_InflictStatus1_Text_Paralysis, 1
	dynmultipush Debug_EventScript_InflictStatus1_Text_Sleep, 2
	dynmultipush Debug_EventScript_InflictStatus1_Text_Burn, 3
	dynmultipush Debug_EventScript_InflictStatus1_Text_Freeze, 4
	dynmultipush Debug_EventScript_InflictStatus1_Text_Frostbite, 5
	dynmultipush Debug_EventScript_InflictStatus1_Text_Close, 6
	dynmultistack 0, 0, FALSE, 7, FALSE, 0, NULL
	switch VAR_RESULT
	case 0, Debug_EventScript_InflictStatus1_Single_Poison
	case 1, Debug_EventScript_InflictStatus1_Single_Paralysis
	case 2, Debug_EventScript_InflictStatus1_Single_Sleep
	case 3, Debug_EventScript_InflictStatus1_Single_Burn
	case 4, Debug_EventScript_InflictStatus1_Single_Freeze
	case 5, Debug_EventScript_InflictStatus1_Single_Frostbite
	case 6, Debug_EventScript_InflictStatus1_Close
	case MULTI_B_PRESSED, Debug_EventScript_InflictStatus1_Close
	releaseall
	end

Debug_EventScript_KoPokemon::
	special ChoosePartyMon
	goto_if_ge VAR_0x8004, PARTY_SIZE, Debug_EventScript_InflictStatus1_Close
	specialvar VAR_RESULT, ScriptGetPartyMonSpecies
	goto_if_eq VAR_RESULT, SPECIES_EGG, Debug_EventScript_InflictStatus1_Close
	setko VAR_0x8004
	releaseall
	end

Debug_EventScript_SetHiddenNature::
	special ChoosePartyMon
	goto_if_ge VAR_0x8004, PARTY_SIZE, Debug_EventScript_InflictStatus1_Close
	specialvar VAR_RESULT, ScriptGetPartyMonSpecies
	goto_if_eq VAR_RESULT, SPECIES_EGG, Debug_EventScript_InflictStatus1_Close
	dynmultipush Debug_EventScript_ChangeNature_Text_Hardy, 0
	dynmultipush Debug_EventScript_ChangeNature_Text_Lonely, 1
	dynmultipush Debug_EventScript_ChangeNature_Text_Brave, 2
	dynmultipush Debug_EventScript_ChangeNature_Text_Adamant, 3
	dynmultipush Debug_EventScript_ChangeNature_Text_Naughty, 4
	dynmultipush Debug_EventScript_ChangeNature_Text_Bold, 5
	dynmultipush Debug_EventScript_ChangeNature_Text_Docile, 6
	dynmultipush Debug_EventScript_ChangeNature_Text_Relaxed, 7
	dynmultipush Debug_EventScript_ChangeNature_Text_Impish, 8
	dynmultipush Debug_EventScript_ChangeNature_Text_Lax, 9
	dynmultipush Debug_EventScript_ChangeNature_Text_Timid, 10
	dynmultipush Debug_EventScript_ChangeNature_Text_Hasty, 11
	dynmultipush Debug_EventScript_ChangeNature_Text_Serious, 12
	dynmultipush Debug_EventScript_ChangeNature_Text_Jolly, 13
	dynmultipush Debug_EventScript_ChangeNature_Text_Naive, 14
	dynmultipush Debug_EventScript_ChangeNature_Text_Modest, 15
	dynmultipush Debug_EventScript_ChangeNature_Text_Mild, 16
	dynmultipush Debug_EventScript_ChangeNature_Text_Quiet, 17
	dynmultipush Debug_EventScript_ChangeNature_Text_Bashful, 18
	dynmultipush Debug_EventScript_ChangeNature_Text_Rash, 19
	dynmultipush Debug_EventScript_ChangeNature_Text_Calm, 20
	dynmultipush Debug_EventScript_ChangeNature_Text_Gentle, 21
	dynmultipush Debug_EventScript_ChangeNature_Text_Sassy, 22
	dynmultipush Debug_EventScript_ChangeNature_Text_Careful, 23
	dynmultipush Debug_EventScript_ChangeNature_Text_Quirky, 24
	dynmultistack 0, 0, TRUE, 7, FALSE, 0, NULL
	switch VAR_RESULT
	case MULTI_B_PRESSED, Debug_EventScript_InflictStatus1_Close
	special SetHiddenNature
	releaseall
	end

Debug_EventScript_SetAbility::
	special ChoosePartyMon
	callnative DebugNative_GetAbilityNames
	dynmultipush gStringVar1, 0
	dynmultipush gStringVar2, 1
	dynmultipush gStringVar3, 2
	dynmultistack 0, 0, FALSE, 3 FALSE, 0, NULL
	switch VAR_RESULT
	case MULTI_B_PRESSED, Debug_EventScript_SetAbilityClose
	special SetAbility
Debug_EventScript_SetAbilityClose:
	releaseall
	end

Debug_EventScript_SetFriendship::
	special ChoosePartyMon
	callnative DebugNative_Party_SetFriendship
	releaseall
	end

Debug_EventScript_GivePokerus::
	special ChoosePartyMon
	callnative DebugNative_Party_SetPokerus
	releaseall
	end

Debug_EventScript_InflictStatus1_Single_Poison:
	setstatus1 STATUS1_POISON, VAR_0x8004
	releaseall
	end

Debug_EventScript_InflictStatus1_Single_Paralysis:
	setstatus1 STATUS1_PARALYSIS, VAR_0x8004
	releaseall
	end

Debug_EventScript_InflictStatus1_Single_Sleep:
	setstatus1 STATUS1_SLEEP, VAR_0x8004
	releaseall
	end

Debug_EventScript_InflictStatus1_Single_Burn:
	setstatus1 STATUS1_BURN, VAR_0x8004
	releaseall
	end

Debug_EventScript_InflictStatus1_Single_Freeze:
	setstatus1 STATUS1_FREEZE, VAR_0x8004
	releaseall
	end

Debug_EventScript_InflictStatus1_Single_Frostbite:
	setstatus1 STATUS1_FROSTBITE, VAR_0x8004
	releaseall
	end

Debug_EventScript_InflictStatus1_Party:
	dynmultipush Debug_EventScript_InflictStatus1_Text_Poison, 0
	dynmultipush Debug_EventScript_InflictStatus1_Text_Paralysis, 1
	dynmultipush Debug_EventScript_InflictStatus1_Text_Sleep, 2
	dynmultipush Debug_EventScript_InflictStatus1_Text_Burn, 3
	dynmultipush Debug_EventScript_InflictStatus1_Text_Freeze, 4
	dynmultipush Debug_EventScript_InflictStatus1_Text_Frostbite, 5
	dynmultipush Debug_EventScript_InflictStatus1_Text_Close, 6
	dynmultistack 0, 0, FALSE, 7, FALSE, 0, NULL
	switch VAR_RESULT
	case 0, Debug_EventScript_InflictStatus1_Party_Poison
	case 1, Debug_EventScript_InflictStatus1_Party_Paralysis
	case 2, Debug_EventScript_InflictStatus1_Party_Sleep
	case 3, Debug_EventScript_InflictStatus1_Party_Burn
	case 4, Debug_EventScript_InflictStatus1_Party_Freeze
	case 5, Debug_EventScript_InflictStatus1_Party_Frostbite
	case 6, Debug_EventScript_InflictStatus1_Close
	case MULTI_B_PRESSED, Debug_EventScript_InflictStatus1_Close
	releaseall
	end

Debug_EventScript_InflictStatus1_Party_Poison:
	setstatus1 STATUS1_POISON, PARTY_SIZE
	releaseall
	end

Debug_EventScript_InflictStatus1_Party_Paralysis:
	setstatus1 STATUS1_PARALYSIS, PARTY_SIZE
	releaseall
	end

Debug_EventScript_InflictStatus1_Party_Sleep:
	setstatus1 STATUS1_SLEEP, PARTY_SIZE
	releaseall
	end

Debug_EventScript_InflictStatus1_Party_Burn:
	setstatus1 STATUS1_BURN, PARTY_SIZE
	releaseall
	end

Debug_EventScript_InflictStatus1_Party_Freeze:
	setstatus1 STATUS1_FREEZE, PARTY_SIZE
	releaseall
	end

Debug_EventScript_InflictStatus1_Party_Frostbite:
	setstatus1 STATUS1_FROSTBITE, PARTY_SIZE
	releaseall
	end

Debug_EventScript_InflictStatus1_Text_Single:
	.string "Single$"

Debug_EventScript_InflictStatus1_Text_PartyWide:
	.string "Party-wide$"

Debug_EventScript_InflictStatus1_Text_Close:
	.string "Close$"

Debug_EventScript_InflictStatus1_Text_Poison:
	.string "Poison$"

Debug_EventScript_InflictStatus1_Text_Paralysis:
	.string "Paralysis$"

Debug_EventScript_InflictStatus1_Text_Sleep:
	.string "Sleep$"

Debug_EventScript_InflictStatus1_Text_Burn:
	.string "Burn$"

Debug_EventScript_InflictStatus1_Text_Freeze:
	.string "Freeze$"

Debug_EventScript_InflictStatus1_Text_Frostbite:
	.string "Frostbite$"

Debug_EventScript_InflictStatus1_Text_KO:
	.string "KO$"

Debug_EventScript_ChangeNature_Text_Hardy:
	.string "Hardy$"
Debug_EventScript_ChangeNature_Text_Lonely:
	.string "Lonely$"
Debug_EventScript_ChangeNature_Text_Brave:
	.string "Brave$"
Debug_EventScript_ChangeNature_Text_Adamant:
	.string "Adamant$"
Debug_EventScript_ChangeNature_Text_Naughty:
	.string "Naughty$"
Debug_EventScript_ChangeNature_Text_Bold:
	.string "Bold$"
Debug_EventScript_ChangeNature_Text_Docile:
	.string "Docile$"
Debug_EventScript_ChangeNature_Text_Relaxed:
	.string "Relaxed$"
Debug_EventScript_ChangeNature_Text_Impish:
	.string "Impish$"
Debug_EventScript_ChangeNature_Text_Lax:
	.string "Lax$"
Debug_EventScript_ChangeNature_Text_Timid:
	.string "Timid$"
Debug_EventScript_ChangeNature_Text_Hasty:
	.string "Hasty$"
Debug_EventScript_ChangeNature_Text_Serious:
	.string "Serious$"
Debug_EventScript_ChangeNature_Text_Jolly:
	.string "Jolly$"
Debug_EventScript_ChangeNature_Text_Naive:
	.string "Naive$"
Debug_EventScript_ChangeNature_Text_Modest:
	.string "Modest$"
Debug_EventScript_ChangeNature_Text_Mild:
	.string "Mild$"
Debug_EventScript_ChangeNature_Text_Quiet:
	.string "Quiet$"
Debug_EventScript_ChangeNature_Text_Bashful:
	.string "Bashful$"
Debug_EventScript_ChangeNature_Text_Rash:
	.string "Rash$"
Debug_EventScript_ChangeNature_Text_Calm:
	.string "Calm$"
Debug_EventScript_ChangeNature_Text_Gentle:
	.string "Gentle$"
Debug_EventScript_ChangeNature_Text_Sassy:
	.string "Sassy$"
Debug_EventScript_ChangeNature_Text_Careful:
	.string "Careful$"
Debug_EventScript_ChangeNature_Text_Quirky:
	.string "Quirky$"

Debug_EventScript_EWRAMCounters::
	callnative CheckEWRAMCounters
	msgbox Debug_EventScript_EWRAMCounters_Text, MSGBOX_DEFAULT
	release
	end

Debug_EventScript_EWRAMCounters_Text::
	.string "Follower Steps: {STR_VAR_1}.\n"
	.string "Fishing Chain: {STR_VAR_2}.$"

Debug_EventScript_FontTest_Text_1::
	.string "{FONT_SMALL_NARROWER}"                 @ Edit this to test your font
	.string "Angel Adept Blind Bodice Clique\n"
	.string "Coast Dunce Docile Enact Eosin\l"
	.string "Furlong Focal Gnome Gondola Human\l"
	.string "Hoist Inlet Iodine Justin Jocose\l"
	.string "Knoll Koala Linden Loads Milliner\l"
	.string "Modal Number Nodule Onset Oddball\l"
	.string "Pneumo Poncho Quanta Qophs Rhone\l"
	.string "Roman Snout Sodium Tundra Tocsin\l"
	.string "Uncle Udder Vulcan Vocal Whale\l"
	.string "Woman Xmas Xenon Yunnan Young\l"
	.string "Zloty Zodiac.$"

Debug_EventScript_FontTest_Text_2::
	.string "{FONT_SMALL_NARROWER}"                 @ Edit this to test your font
	.string "Angel angel adept for the nuance loads\n"
	.string "of the arena cocoa and quaalude. Blind\l"
	.string "blind bodice for the submit oboe of the\l"
	.string "club snob and abbot. Clique clique\l"
	.string "coast for the pouch loco of the franc\l"
	.string "assoc and accede. Dunce dunce docile\l"
	.string "for the loudness mastodon of the\l"
	.string "loud statehood and huddle.$"

Debug_EventScript_FontTest_Text_3::
	.string "{FONT_SMALL_NARROWER}"                 @ Edit this to test your font
	.string "Enact enact eosin for the quench coed\n"
	.string "of the pique canoe and bleep. Furlong\l"
	.string "furlong focal for the genuflect\l"
	.string "profound of the motif aloof and offers.\l"
	.string "Gnome gnome gondola for the impugn\l"
	.string "logos of the unplug analog and smuggle.\l"
	.string "Human human hoist for the buddhist\l"
	.string "alcohol of the riyadh caliph and\l"
	.string "bathhouse.$"

Debug_EventScript_FontTest_Text_4::
	.string "{FONT_SMALL_NARROWER}"                 @ Edit this to test your font
	.string "Inlet inlet iodine for the quince\n"
	.string "champion of the ennui scampi and shiite.\l"
	.string "Justin justin jocose for the djibouti\l"
	.string "sojourn of the oranj raj and hajjis.\l"
	.string "Knoll knoll koala for the banknote\l"
	.string "lookout of the dybbuk outlook and\l"
	.string "trekked. Linden linden loads for the\l"
	.string "ulna monolog of the consul menthol and\l"
	.string "shallot.$"

Debug_EventScript_FontTest_Text_5::
	.string "{FONT_SMALL_NARROWER}"                 @ Edit this to test your font
	.string "Milliner milliner modal for the alumna\n"
	.string "solomon of the album custom and summon.\l"
	.string "Number number nodule for the unmade\l"
	.string "economic of the shotgun bison and\l"
	.string "tunnel. Onset onset oddball for the\l"
	.string "abandon podium of the antiquo tempo\l"
	.string "and moonlit. Pneumo pneumo poncho for\l"
	.string "the dauphin opossum of the holdup\l"
	.string "bishop and supplies.$"

Debug_EventScript_FontTest_Text_6::
	.string "{FONT_SMALL_NARROWER}"                 @ Edit this to test your font
	.string "Quanta quanta qophs for the inquest\n"
	.string "sheqel of the cinq coq and suqqu. Rhone\l"
	.string "rhone roman for the burnt porous of the\l"
	.string "lemur clamor and carrot. Snout snout\l"
	.string "sodium for the ensnare bosom of the\l"
	.string "genus pathos and missing. Tundra\l"
	.string "tundra tocsin for the nutmeg isotope\l"
	.string "of the peasant ingot and ottoman.$"

Debug_EventScript_FontTest_Text_7::
	.string "{FONT_SMALL_NARROWER}"                 @ Edit this to test your font
	.string "Uncle uncle udder for the dunes cloud\n"
	.string "of the hindu thou and continuum. Vulcan\l"
	.string "vulcan vocal for the alluvial ovoid of\l"
	.string "the yugoslav chekhov and revved. Whale\l"
	.string "whale woman for the meanwhile blowout\l"
	.string "of the forepaw meadow and glowworm.\l"
	.string "Xmas xmas xenon for the bauxite\l"
	.string "doxology of the tableaux equinox and\l"
	.string "exxon.$"

Debug_EventScript_FontTest_Text_8::
	.string "{FONT_SMALL_NARROWER}"                 @ Edit this to test your font
	.string "Yunnan yunnan young for the dynamo\n"
	.string "coyote of the obloquy employ and\l"
	.string "sayyid. Zloty zloty zodiac for the gizmo\l"
	.string "ozone of the franz laissez and buzzing.$"


Debug_EventScript_FontTest_Text_9::                 @ Special thanks to Nintendo for this nice pangram to test other glyphs
	.string "{FONT_SMALL_NARROWER}"                 @ Edit this to test your font
	.string "42 × 138 = 5796.\n"
	.string "Mr Jock, TV quiz PhD: bags 20% fewer\l"
	.string "lynx at a café; voilà, they're “worth”\l"
	.string "♂1/♀1 = ¥1. That's 10 + 9 - 8 = 11\l"
	.string "Nintendo GBA can connect to a Nintendo\l"
	.string "GameCube console! He claimed-though I don't\l"
	.string "believe him-to have done so in an eyes-shut\l"
	.string "state…?$"

Debug_PrintFontTest::
	msgbox Debug_EventScript_FontTest_Text_1, MSGBOX_DEFAULT
	msgbox Debug_EventScript_FontTest_Text_2, MSGBOX_DEFAULT
	msgbox Debug_EventScript_FontTest_Text_3, MSGBOX_DEFAULT
	msgbox Debug_EventScript_FontTest_Text_4, MSGBOX_DEFAULT
	msgbox Debug_EventScript_FontTest_Text_5, MSGBOX_DEFAULT
	msgbox Debug_EventScript_FontTest_Text_6, MSGBOX_DEFAULT
	msgbox Debug_EventScript_FontTest_Text_7, MSGBOX_DEFAULT
	msgbox Debug_EventScript_FontTest_Text_8, MSGBOX_DEFAULT
	msgbox Debug_EventScript_FontTest_Text_9, MSGBOX_DEFAULT
	releaseall
	end

Debug_EventScript_FontTest::
	lockall
	goto Debug_PrintFontTest
@	goto_if_eq VAR_RESULT, 0, Debug_NoPokemon
@	dynmultipush Debug_EventScript_InflictStatus1_Text_Single, 0
@	dynmultipush Debug_EventScript_InflictStatus1_Text_PartyWide, 1
@	dynmultipush Debug_EventScript_InflictStatus1_Text_Close, 2
@	dynmultistack 0, 0, FALSE, 3 FALSE, 0, NULL
@	switch VAR_RESULT
@	case 0, Debug_EventScript_InflictStatus1_Single
@	case 1, Debug_EventScript_InflictStatus1_Party
@	case 2, Debug_EventScript_InflictStatus1_Close
@Debug_EventScript_InflictStatus1_Close:
@	releaseall
@	end

Debug_EventScript_TellTheTime::
	callnative DebugMenu_CalculateTime
	msgbox Debug_EventScript_TellTheTime_Text_0, MSGBOX_DEFAULT
	releaseall
	end

Debug_EventScript_PrintTimeOfDay::
	callnative DebugMenu_CalculateTimeOfDay
	msgbox DebugEventScript_PrintWeekday_Text_0, MSGBOX_DEFAULT
	releaseall
	end

Debug_EventScript_FakeRTCNotEnabled::
	msgbox Debug_EventScript_FakeRTCNotEnabled_Text_0, MSGBOX_DEFAULT
	releaseall
	end

Debug_EventScript_FakeRTCNotEnabled_Text_0:
	.string "You currently do not have Fake RTC\nenabled. Please enable it in include/\lconfig/overworld.h$"


Debug_EventScript_TellTheTime_Text_0:
	.string "Time and date:\n"
	.string "{STR_VAR_1}, {STR_VAR_2}:{STR_VAR_3}$"

DebugEventScript_PrintWeekday_Text_0:
	.string "Time of day: {STR_VAR_1}$"

@ Orchid: debug menu Frontier Brain battle. VAR_0x8004 = facility, VAR_0x8005 = TRUE for gold.
Debug_EventScript_BrainBattle::
	lockall
	getpartysize
	goto_if_eq VAR_RESULT, 0, Debug_NoPokemon
	special SavePlayerParty
	callnative OrchidFacility_DebugSetupBrain
	goto_if_eq VAR_RESULT, FACILITY_BATTLE_FACTORY, Debug_EventScript_BrainBattleFactory
	dofacilitytrainerbattle FACILITY_BATTLE_TOWER
	waitstate
	goto Debug_EventScript_BrainBattleEnd
Debug_EventScript_BrainBattleFactory::
	dofacilitytrainerbattle FACILITY_BATTLE_FACTORY
	waitstate
Debug_EventScript_BrainBattleEnd::
	special LoadPlayerParty
	callnative OrchidFacility_DebugEndBrain
	special HealPlayerParty
	releaseall
	end

@ The Sevii League (docs/orchid/sevii.md). The next Badge in the order of the islands
Debug_EventScript_SeviiNextBadge::
	call_if_unset FLAG_SEVII_LEAGUE_SIGNED, Debug_EventScript_SeviiSign
	goto_if_unset FLAG_SEVII_BADGE01_GET, Debug_EventScript_SeviiBadge1
	goto_if_unset FLAG_SEVII_BADGE02_GET, Debug_EventScript_SeviiBadge2
	goto_if_unset FLAG_SEVII_BADGE03_GET, Debug_EventScript_SeviiBadge3
	goto_if_unset FLAG_SEVII_BADGE04_GET, Debug_EventScript_SeviiBadge4
	goto_if_unset FLAG_SEVII_BADGE05_GET, Debug_EventScript_SeviiBadge5
	goto_if_unset FLAG_SEVII_BADGE06_GET, Debug_EventScript_SeviiBadge6
	goto_if_unset FLAG_SEVII_BADGE07_GET, Debug_EventScript_SeviiBadge7
	goto_if_unset FLAG_SEVII_BADGE08_GET, Debug_EventScript_SeviiBadge8
	msgbox Debug_Text_SeviiBadgesAll, MSGBOX_DEFAULT
	release
	end

Debug_EventScript_SeviiBadge1:
	setflag FLAG_SEVII_BADGE01_GET
	setvar VAR_0x8004, 1
	goto Debug_EventScript_SeviiSayBadge

Debug_EventScript_SeviiBadge2:
	setflag FLAG_SEVII_BADGE02_GET
	setvar VAR_0x8004, 2
	goto Debug_EventScript_SeviiSayBadge

Debug_EventScript_SeviiBadge3:
	setflag FLAG_SEVII_BADGE03_GET
	setvar VAR_0x8004, 3
	goto Debug_EventScript_SeviiSayBadge

Debug_EventScript_SeviiBadge4:
	setflag FLAG_SEVII_BADGE04_GET
	setvar VAR_0x8004, 4
	goto Debug_EventScript_SeviiSayBadge

Debug_EventScript_SeviiBadge5:
	setflag FLAG_SEVII_BADGE05_GET
	setvar VAR_0x8004, 5
	goto Debug_EventScript_SeviiSayBadge

Debug_EventScript_SeviiBadge6:
	setflag FLAG_SEVII_BADGE06_GET
	setvar VAR_0x8004, 6
	goto Debug_EventScript_SeviiSayBadge

Debug_EventScript_SeviiBadge7:
	setflag FLAG_SEVII_BADGE07_GET
	setvar VAR_0x8004, 7
	goto Debug_EventScript_SeviiSayBadge

Debug_EventScript_SeviiBadge8:
	setflag FLAG_SEVII_BADGE08_GET
	setvar VAR_0x8004, 8
	goto Debug_EventScript_SeviiSayBadge

Debug_EventScript_SeviiSayBadge:
	buffernumberstring STR_VAR_1, VAR_0x8004
	msgbox Debug_Text_SeviiBadges, MSGBOX_DEFAULT
	release
	end

@ Every island's story as far as its Leader coming home: each phase adds its own line
Debug_EventScript_SeviiOpenGyms::
	call_if_unset FLAG_SEVII_LEAGUE_SIGNED, Debug_EventScript_SeviiSign
	setflag FLAG_SEVII_HIDE_CELIO_CENTER
	call_if_lt VAR_SEVII_ONE, SEVII_ONE_GYM_OPEN, Debug_EventScript_SeviiOpenOne
	call_if_lt VAR_SEVII_TWO, SEVII_TWO_GYM_OPEN, Debug_EventScript_SeviiOpenTwo
	call_if_lt VAR_SEVII_THREE, SEVII_THREE_GYM_OPEN, Debug_EventScript_SeviiOpenThree
	call_if_lt VAR_SEVII_FOUR, SEVII_FOUR_GYM_OPEN, Debug_EventScript_SeviiOpenFour
	call_if_lt VAR_SEVII_FIVE, SEVII_FIVE_GYM_OPEN, Debug_EventScript_SeviiOpenFive
	call_if_lt VAR_SEVII_SIX, SEVII_SIX_GYM_OPEN, Debug_EventScript_SeviiOpenSix
	call_if_lt VAR_SEVII_SEVEN, SEVII_SEVEN_GYM_OPEN, Debug_EventScript_SeviiOpenSeven
	call_if_lt VAR_SEVII_NINE, SEVII_NINE_GYM_OPEN, Debug_EventScript_SeviiOpenNine
	msgbox Debug_Text_SeviiOpenGyms, MSGBOX_DEFAULT
	closemessage
	releaseall
	end

Debug_EventScript_SeviiOpenOne:
	setvar VAR_SEVII_ONE, SEVII_ONE_GYM_OPEN
	return

Debug_EventScript_SeviiOpenTwo:
	setvar VAR_SEVII_TWO, SEVII_TWO_GYM_OPEN
	return

Debug_EventScript_SeviiOpenThree:
	setvar VAR_SEVII_THREE, SEVII_THREE_GYM_OPEN
	return

Debug_EventScript_SeviiOpenFour:
	setvar VAR_SEVII_FOUR, SEVII_FOUR_GYM_OPEN
	return

Debug_EventScript_SeviiOpenFive:
	setvar VAR_SEVII_FIVE, SEVII_FIVE_GYM_OPEN
	return

Debug_EventScript_SeviiOpenSix:
	setvar VAR_SEVII_SIX, SEVII_SIX_GYM_OPEN
	return

Debug_EventScript_SeviiOpenSeven:
	setvar VAR_SEVII_SEVEN, SEVII_SEVEN_GYM_OPEN
	return

Debug_EventScript_SeviiOpenNine::
	setvar VAR_SEVII_NINE, SEVII_NINE_GYM_OPEN
	setflag FLAG_SEVII_NINE_LANCE_LEFT
	return

Debug_Text_SeviiOpenGyms:
	.string "Every Leader the story has so far\n"
	.string "is back in their Gym.$"

Debug_EventScript_SeviiAllBadges::
	goto_if_set FLAG_SEVII_BADGE08_GET, Debug_EventScript_SeviiNoBadges
	call Debug_EventScript_SeviiSign
	setflag FLAG_SEVII_BADGE01_GET
	setflag FLAG_SEVII_BADGE02_GET
	setflag FLAG_SEVII_BADGE03_GET
	setflag FLAG_SEVII_BADGE04_GET
	setflag FLAG_SEVII_BADGE05_GET
	setflag FLAG_SEVII_BADGE06_GET
	setflag FLAG_SEVII_BADGE07_GET
	setflag FLAG_SEVII_BADGE08_GET
	msgbox Debug_Text_SeviiBadgesAll, MSGBOX_DEFAULT
	release
	end

Debug_EventScript_SeviiNoBadges:
	clearflag FLAG_SEVII_BADGE01_GET
	clearflag FLAG_SEVII_BADGE02_GET
	clearflag FLAG_SEVII_BADGE03_GET
	clearflag FLAG_SEVII_BADGE04_GET
	clearflag FLAG_SEVII_BADGE05_GET
	clearflag FLAG_SEVII_BADGE06_GET
	clearflag FLAG_SEVII_BADGE07_GET
	clearflag FLAG_SEVII_BADGE08_GET
	msgbox Debug_Text_SeviiBadgesNone, MSGBOX_DEFAULT
	release
	end

Debug_EventScript_SeviiSign:
	setflag FLAG_SEVII_LEAGUE_SIGNED
	goto_if_gt VAR_SEVII_STORY, SEVII_STORY_NONE, Debug_EventScript_SeviiSigned
	setvar VAR_SEVII_STORY, SEVII_STORY_SIGNED
Debug_EventScript_SeviiSigned:
	return

@ Signed, or not yet
Debug_EventScript_SeviiBook::
	goto_if_set FLAG_SEVII_LEAGUE_SIGNED, Debug_EventScript_SeviiUnsign
	call Debug_EventScript_SeviiSign
	msgbox Debug_Text_SeviiSigned, MSGBOX_DEFAULT
	release
	end

Debug_EventScript_SeviiUnsign:
	clearflag FLAG_SEVII_LEAGUE_SIGNED
	setvar VAR_SEVII_STORY, SEVII_STORY_NONE
	msgbox Debug_Text_SeviiUnsigned, MSGBOX_DEFAULT
	release
	end

Debug_Text_SeviiBadges:
	.string "Sevii Badges: {STR_VAR_1} of 8.$"

Debug_Text_SeviiBadgesAll:
	.string "All eight Sevii Badges.$"

Debug_Text_SeviiBadgesNone:
	.string "No Sevii Badges.$"

Debug_Text_SeviiSigned:
	.string "The League's book is signed.$"

Debug_Text_SeviiUnsigned:
	.string "The League's book isn't signed, and the\n"
	.string "story's back at the start.$"
