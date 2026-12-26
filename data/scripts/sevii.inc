@ Sevii Islands shared scripts (dev_scripts/voyages/sevii/build_sevii.py)

Sevii_EventScript_End::
	end

@ VAR_0x8004 = boat local id, VAR_0x8005 = sailor local id
SeviiFerry_EventScript_Board::
	msgbox SeviiFerry_Text_AllAboard, MSGBOX_DEFAULT
	closemessage
	applymovement VAR_0x8005, Common_Movement_WalkInPlaceFasterDown
	waitmovement 0
	delay 20
	removeobject VAR_0x8005
	call Common_EventScript_FerryDepartIsland
	return

@ VAR_RESULT: whether the sailor goes to Nine Island, which takes the other seven Badges. He says so once
SeviiFerry_EventScript_CheckNine::
	goto_if_unset FLAG_SEVII_BADGE01_GET, SeviiFerry_EventScript_NotNine
	goto_if_unset FLAG_SEVII_BADGE02_GET, SeviiFerry_EventScript_NotNine
	goto_if_unset FLAG_SEVII_BADGE03_GET, SeviiFerry_EventScript_NotNine
	goto_if_unset FLAG_SEVII_BADGE04_GET, SeviiFerry_EventScript_NotNine
	goto_if_unset FLAG_SEVII_BADGE05_GET, SeviiFerry_EventScript_NotNine
	goto_if_unset FLAG_SEVII_BADGE06_GET, SeviiFerry_EventScript_NotNine
	goto_if_unset FLAG_SEVII_BADGE07_GET, SeviiFerry_EventScript_NotNine
	goto_if_set FLAG_SEVII_NINE_FERRY, SeviiFerry_EventScript_Nine
	msgbox SeviiFerry_Text_NineOffer, MSGBOX_DEFAULT
	setflag FLAG_SEVII_NINE_FERRY
SeviiFerry_EventScript_Nine::
	setvar VAR_RESULT, TRUE
	return

SeviiFerry_EventScript_NotNine::
	setvar VAR_RESULT, FALSE
	return

@ Eight Island: once the Navel Cup is won (docs/orchid/eight_island.md, section 1)
SeviiFerry_EventScript_CheckEight::
	goto_if_unset FLAG_SEVII_CUP_WON, SeviiFerry_EventScript_NotNine
	goto_if_set FLAG_SEVII_EIGHT_FERRY, SeviiFerry_EventScript_Nine
	msgbox SeviiFerry_Text_EightOffer, MSGBOX_DEFAULT
	setflag FLAG_SEVII_EIGHT_FERRY
	goto SeviiFerry_EventScript_Nine

@ The old sailor from Wavebreak Town, who brought you here (Voyage_EventScript_Sailor in voyages.inc). He and his boat are at every harbour.
SeviiFerry_Text_WhereTo:
	.string "The old boat's ready when you are.\n"
	.string "Which island will it be?$"

SeviiFerry_Text_AllAboard:
	.string "Hop in and hold on tight.\n"
	.string "It's calm water all the way.$"

SeviiFerry_Text_Stay:
	.string "Fair winds, then. I'll be here.$"

SeviiFerry_Text_OneIsland:
	.string "ONE ISLAND$"

SeviiFerry_Text_TwoIsland:
	.string "TWO ISLAND$"

SeviiFerry_Text_ThreeIsland:
	.string "THREE ISLE PORT$"

SeviiFerry_Text_FourIsland:
	.string "FOUR ISLAND$"

SeviiFerry_Text_FiveIsland:
	.string "FIVE ISLAND$"

SeviiFerry_Text_SixIsland:
	.string "SIX ISLAND$"

SeviiFerry_Text_SevenIsland:
	.string "SEVEN ISLAND$"

SeviiFerry_Text_NineIsland:
	.string "NINE ISLAND$"

SeviiFerry_Text_EightIsland:
	.string "EIGHT ISLAND$"

@ SeviiFerry_Text_EightOffer is in data/maps/EightIsland/scripts.pory

SeviiFerry_Text_NineOffer:
	.string "Seven Badges, is it? Well, now.\n"
	.string "Then there's one more island for you.\p"
	.string "It's a longer crossing, so I don't\n"
	.string "offer it to everyone. Nine Island.\p"
	.string "And before you ask, there's no Eight.\n"
	.string "I've looked.$"

SeviiFerry_Text_Stay_Option:
	.string "STAY HERE$"

@ Two Island market stall: rare goods at CONFIG stall_price_multiplier x their price
TwoIsland_EventScript_Clerk::
	lock
	faceplayer
	message SeviiStall_Text_Welcome
	waitmessage
	setvar VAR_SHOP_PRICE_MULTIPLIER, 3
	pokemart SeviiStall_Items
	setvar VAR_SHOP_PRICE_MULTIPLIER, 0
	msgbox SeviiStall_Text_Bye, MSGBOX_DEFAULT
	release
	end

	.align 2
SeviiStall_Items:
	.2byte ITEM_ABILITY_CAPSULE
	.2byte ITEM_ABILITY_PATCH
	.2byte ITEM_BOTTLE_CAP
	.2byte ITEM_PP_MAX
	.2byte ITEM_RARE_CANDY
	.2byte ITEM_EXP_CANDY_XL
	.2byte ITEM_LUCKY_EGG
	.2byte ITEM_DESTINY_KNOT
	.2byte ITEM_ADAMANT_MINT
	.2byte ITEM_JOLLY_MINT
	.2byte ITEM_MODEST_MINT
	.2byte ITEM_TIMID_MINT
	.2byte ITEM_LINKING_CORD
	.2byte ITEM_DUSK_STONE
	.2byte ITEM_SHINY_STONE
	.2byte ITEM_DAWN_STONE
	.2byte ITEM_ICE_STONE
	.2byte ITEM_RAZOR_CLAW
	.2byte ITEM_RAZOR_FANG
	.2byte ITEM_KINGS_ROCK
	.2byte ITEM_METAL_COAT
	.2byte ITEM_PRISM_SCALE
	.2byte ITEM_PROTECTOR
	.2byte ITEM_ELECTIRIZER
	.2byte ITEM_MAGMARIZER
	.2byte ITEM_REAPER_CLOTH
	.2byte ITEM_DUBIOUS_DISC
	.2byte ITEM_UPGRADE
	.2byte ITEM_DRAGON_SCALE
	pokemartlistend

SeviiStall_Text_Welcome:
	.string "Welcome to the market stall!\n"
	.string "Rare goods from every island!$"

SeviiStall_Text_Bye:
	.string "Rare goods don't come cheap.\n"
	.string "Come again!$"

	.align 2
SeviiMart_Items:
	.2byte ITEM_ULTRA_BALL
	.2byte ITEM_GREAT_BALL
	.2byte ITEM_FULL_RESTORE
	.2byte ITEM_MAX_POTION
	.2byte ITEM_HYPER_POTION
	.2byte ITEM_REVIVE
	.2byte ITEM_FULL_HEAL
	.2byte ITEM_MAX_REPEL
	.2byte ITEM_ESCAPE_ROPE
	.2byte ITEM_X_ATTACK
	pokemartlistend

OneIsland_KindleRoad_EmberSpa_EventScript_SpaHeal::
	lockall
	fadescreen FADE_TO_WHITE
	special HealPlayerParty
	fadescreen FADE_FROM_WHITE
	msgbox SeviiSpa_Text_Healed, MSGBOX_DEFAULT
	setvar VAR_TEMP_1, 1
	releaseall
	end

SeviiSpa_Text_Healed:
	.string "The hot spring water soothed your\n"
	.string "POKéMON. They look refreshed!$"

