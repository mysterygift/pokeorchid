BattleResort_SyndicateSpa_MapScripts::
	.byte 0


BattleResort_SyndicateSpa_EventScript_Attendant::
# 5 "data/maps/BattleResort_SyndicateSpa/scripts.pory"
	lock
# 6 "data/maps/BattleResort_SyndicateSpa/scripts.pory"
	faceplayer
# 7 "data/maps/BattleResort_SyndicateSpa/scripts.pory"
	goto_if_set FLAG_DAILY_SYNDICATE_SPA, BattleResort_SyndicateSpa_EventScript_Attendant_2
# 12 "data/maps/BattleResort_SyndicateSpa/scripts.pory"
	showmoneybox 0, 0
# 13 "data/maps/BattleResort_SyndicateSpa/scripts.pory"
	msgbox BattleResort_SyndicateSpa_EventScript_Attendant_Text_1, MSGBOX_YESNO
# 14 "data/maps/BattleResort_SyndicateSpa/scripts.pory"
	compare VAR_RESULT, NO
	goto_if_eq BattleResort_SyndicateSpa_EventScript_Attendant_5
BattleResort_SyndicateSpa_EventScript_Attendant_4:
# 17 "data/maps/BattleResort_SyndicateSpa/scripts.pory"
	checkmoney SYNDICATE_PRICE_TREATMENT
# 18 "data/maps/BattleResort_SyndicateSpa/scripts.pory"
	compare VAR_RESULT, FALSE
	goto_if_eq BattleResort_SyndicateSpa_EventScript_Attendant_8
BattleResort_SyndicateSpa_EventScript_Attendant_7:
# 22 "data/maps/BattleResort_SyndicateSpa/scripts.pory"
	msgbox BattleResort_SyndicateSpa_EventScript_Attendant_Text_3
# 23 "data/maps/BattleResort_SyndicateSpa/scripts.pory"
	hidemoneybox
# 24 "data/maps/BattleResort_SyndicateSpa/scripts.pory"
	call BattleResort_Syndicate_EventScript_ChooseMon
# 25 "data/maps/BattleResort_SyndicateSpa/scripts.pory"
	compare VAR_RESULT, FALSE
	goto_if_eq BattleResort_SyndicateSpa_EventScript_Attendant_11
BattleResort_SyndicateSpa_EventScript_Attendant_10:
# 28 "data/maps/BattleResort_SyndicateSpa/scripts.pory"
	compare VAR_0x8007, MAX_FRIENDSHIP
	goto_if_ge BattleResort_SyndicateSpa_EventScript_Attendant_14
BattleResort_SyndicateSpa_EventScript_Attendant_13:
# 32 "data/maps/BattleResort_SyndicateSpa/scripts.pory"
	removemoney SYNDICATE_PRICE_TREATMENT
# 33 "data/maps/BattleResort_SyndicateSpa/scripts.pory"
	setflag FLAG_DAILY_SYNDICATE_SPA
# 34 "data/maps/BattleResort_SyndicateSpa/scripts.pory"
	closemessage
# 35 "data/maps/BattleResort_SyndicateSpa/scripts.pory"
	fadescreenswapbuffers FADE_TO_BLACK
# 36 "data/maps/BattleResort_SyndicateSpa/scripts.pory"
	callnative Syndicate_Treat
# 37 "data/maps/BattleResort_SyndicateSpa/scripts.pory"
	playfanfare MUS_HEAL
# 38 "data/maps/BattleResort_SyndicateSpa/scripts.pory"
	waitfanfare
# 39 "data/maps/BattleResort_SyndicateSpa/scripts.pory"
	fadescreenswapbuffers FADE_FROM_BLACK
# 40 "data/maps/BattleResort_SyndicateSpa/scripts.pory"
	msgbox BattleResort_SyndicateSpa_EventScript_Attendant_Text_5
# 41 "data/maps/BattleResort_SyndicateSpa/scripts.pory"
	release
	end

BattleResort_SyndicateSpa_EventScript_Attendant_2:
# 8 "data/maps/BattleResort_SyndicateSpa/scripts.pory"
	msgbox BattleResort_SyndicateSpa_EventScript_Attendant_Text_0
# 9 "data/maps/BattleResort_SyndicateSpa/scripts.pory"
	release
	end

BattleResort_SyndicateSpa_EventScript_Attendant_5:
# 15 "data/maps/BattleResort_SyndicateSpa/scripts.pory"
	goto BattleResort_SyndicateSpa_EventScript_AttendantBye
	goto BattleResort_SyndicateSpa_EventScript_Attendant_4

BattleResort_SyndicateSpa_EventScript_Attendant_8:
# 19 "data/maps/BattleResort_SyndicateSpa/scripts.pory"
	msgbox BattleResort_SyndicateSpa_EventScript_Attendant_Text_2
# 20 "data/maps/BattleResort_SyndicateSpa/scripts.pory"
	goto BattleResort_SyndicateSpa_EventScript_AttendantBye
	goto BattleResort_SyndicateSpa_EventScript_Attendant_7

BattleResort_SyndicateSpa_EventScript_Attendant_11:
# 26 "data/maps/BattleResort_SyndicateSpa/scripts.pory"
	goto BattleResort_SyndicateSpa_EventScript_AttendantBye
	goto BattleResort_SyndicateSpa_EventScript_Attendant_10

BattleResort_SyndicateSpa_EventScript_Attendant_14:
# 29 "data/maps/BattleResort_SyndicateSpa/scripts.pory"
	msgbox BattleResort_SyndicateSpa_EventScript_Attendant_Text_4
# 30 "data/maps/BattleResort_SyndicateSpa/scripts.pory"
	goto BattleResort_SyndicateSpa_EventScript_AttendantBye
	goto BattleResort_SyndicateSpa_EventScript_Attendant_13


BattleResort_SyndicateSpa_EventScript_AttendantBye::
# 46 "data/maps/BattleResort_SyndicateSpa/scripts.pory"
	hidemoneybox
# 47 "data/maps/BattleResort_SyndicateSpa/scripts.pory"
	msgbox BattleResort_SyndicateSpa_EventScript_AttendantBye_Text_0
# 48 "data/maps/BattleResort_SyndicateSpa/scripts.pory"
	release
	end


BattleResort_SyndicateSpa_EventScript_Footprint::
# 53 "data/maps/BattleResort_SyndicateSpa/scripts.pory"
	lock
# 54 "data/maps/BattleResort_SyndicateSpa/scripts.pory"
	faceplayer
# 55 "data/maps/BattleResort_SyndicateSpa/scripts.pory"
	msgbox BattleResort_SyndicateSpa_EventScript_Footprint_Text_0, MSGBOX_YESNO
# 56 "data/maps/BattleResort_SyndicateSpa/scripts.pory"
	compare VAR_RESULT, NO
	goto_if_eq BattleResort_SyndicateSpa_EventScript_Footprint_2
# 60 "data/maps/BattleResort_SyndicateSpa/scripts.pory"
	call BattleResort_Syndicate_EventScript_ChooseMon
# 61 "data/maps/BattleResort_SyndicateSpa/scripts.pory"
	compare VAR_RESULT, FALSE
	goto_if_eq BattleResort_SyndicateSpa_EventScript_Footprint_5
# 65 "data/maps/BattleResort_SyndicateSpa/scripts.pory"
	setvar VAR_0x8005, SYNDICATE_RIBBON_FOOTPRINT
# 66 "data/maps/BattleResort_SyndicateSpa/scripts.pory"
	callnative Syndicate_HasRibbon
# 67 "data/maps/BattleResort_SyndicateSpa/scripts.pory"
	compare VAR_RESULT, TRUE
	goto_if_eq BattleResort_SyndicateSpa_EventScript_Footprint_8
# 72 "data/maps/BattleResort_SyndicateSpa/scripts.pory"
	compare VAR_0x8007, MAX_FRIENDSHIP
	goto_if_lt BattleResort_SyndicateSpa_EventScript_Footprint_11
# 77 "data/maps/BattleResort_SyndicateSpa/scripts.pory"
	msgbox BattleResort_SyndicateSpa_EventScript_Footprint_Text_3
# 78 "data/maps/BattleResort_SyndicateSpa/scripts.pory"
	call BattleResort_Syndicate_EventScript_PinOn
# 79 "data/maps/BattleResort_SyndicateSpa/scripts.pory"
	release
	end

BattleResort_SyndicateSpa_EventScript_Footprint_2:
# 57 "data/maps/BattleResort_SyndicateSpa/scripts.pory"
	release
	end

BattleResort_SyndicateSpa_EventScript_Footprint_5:
# 62 "data/maps/BattleResort_SyndicateSpa/scripts.pory"
	release
	end

BattleResort_SyndicateSpa_EventScript_Footprint_8:
# 68 "data/maps/BattleResort_SyndicateSpa/scripts.pory"
	msgbox BattleResort_SyndicateSpa_EventScript_Footprint_Text_1
# 69 "data/maps/BattleResort_SyndicateSpa/scripts.pory"
	release
	end

BattleResort_SyndicateSpa_EventScript_Footprint_11:
# 73 "data/maps/BattleResort_SyndicateSpa/scripts.pory"
	msgbox BattleResort_SyndicateSpa_EventScript_Footprint_Text_2
# 74 "data/maps/BattleResort_SyndicateSpa/scripts.pory"
	release
	end


BattleResort_SyndicateSpa_EventScript_Chair::
# 84 "data/maps/BattleResort_SyndicateSpa/scripts.pory"
	lock
# 85 "data/maps/BattleResort_SyndicateSpa/scripts.pory"
	faceplayer
# 86 "data/maps/BattleResort_SyndicateSpa/scripts.pory"
	msgbox BattleResort_SyndicateSpa_EventScript_Chair_Text_0, MSGBOX_YESNO
# 87 "data/maps/BattleResort_SyndicateSpa/scripts.pory"
	compare VAR_RESULT, NO
	goto_if_eq BattleResort_SyndicateSpa_EventScript_Chair_2
# 92 "data/maps/BattleResort_SyndicateSpa/scripts.pory"
	call BattleResort_Syndicate_EventScript_ChooseMon
# 93 "data/maps/BattleResort_SyndicateSpa/scripts.pory"
	compare VAR_RESULT, FALSE
	goto_if_eq BattleResort_SyndicateSpa_EventScript_Chair_5
# 97 "data/maps/BattleResort_SyndicateSpa/scripts.pory"
	setvar VAR_0x8005, SYNDICATE_RIBBON_SYNDICATE
# 98 "data/maps/BattleResort_SyndicateSpa/scripts.pory"
	callnative Syndicate_HasRibbon
# 99 "data/maps/BattleResort_SyndicateSpa/scripts.pory"
	compare VAR_RESULT, TRUE
	goto_if_eq BattleResort_SyndicateSpa_EventScript_Chair_8
# 104 "data/maps/BattleResort_SyndicateSpa/scripts.pory"
	compare VAR_0x8006, SYNDICATE_RIBBONS_FOR_TOP
	goto_if_lt BattleResort_SyndicateSpa_EventScript_Chair_11
# 109 "data/maps/BattleResort_SyndicateSpa/scripts.pory"
	msgbox BattleResort_SyndicateSpa_EventScript_Chair_Text_4
# 110 "data/maps/BattleResort_SyndicateSpa/scripts.pory"
	call BattleResort_Syndicate_EventScript_PinOn
# 111 "data/maps/BattleResort_SyndicateSpa/scripts.pory"
	release
	end

BattleResort_SyndicateSpa_EventScript_Chair_2:
# 88 "data/maps/BattleResort_SyndicateSpa/scripts.pory"
	msgbox BattleResort_SyndicateSpa_EventScript_Chair_Text_1
# 89 "data/maps/BattleResort_SyndicateSpa/scripts.pory"
	release
	end

BattleResort_SyndicateSpa_EventScript_Chair_5:
# 94 "data/maps/BattleResort_SyndicateSpa/scripts.pory"
	release
	end

BattleResort_SyndicateSpa_EventScript_Chair_8:
# 100 "data/maps/BattleResort_SyndicateSpa/scripts.pory"
	msgbox BattleResort_SyndicateSpa_EventScript_Chair_Text_2
# 101 "data/maps/BattleResort_SyndicateSpa/scripts.pory"
	release
	end

BattleResort_SyndicateSpa_EventScript_Chair_11:
# 105 "data/maps/BattleResort_SyndicateSpa/scripts.pory"
	msgbox BattleResort_SyndicateSpa_EventScript_Chair_Text_3
# 106 "data/maps/BattleResort_SyndicateSpa/scripts.pory"
	release
	end


BattleResort_SyndicateSpa_EventScript_Azumarill::
# 116 "data/maps/BattleResort_SyndicateSpa/scripts.pory"
	msgbox BattleResort_SyndicateSpa_EventScript_Azumarill_Text_0, MSGBOX_SIGN
	return


BattleResort_SyndicateSpa_EventScript_Attendant_Text_0:
# 8 "data/maps/BattleResort_SyndicateSpa/scripts.pory"
	.string "One treatment a day, I'm afraid. Any\n"
	.string "more and they go wrinkly. See you\l"
	.string "tomorrow!$"

BattleResort_SyndicateSpa_EventScript_Attendant_Text_1:
# 13 "data/maps/BattleResort_SyndicateSpa/scripts.pory"
	.string "Would one of your Pokémon like a\n"
	.string "treatment? Hot towels, sea salt and a\l"
	.string "good long scrub. They love you for it.\p"
	.string "It's ¥8,000.$"

BattleResort_SyndicateSpa_EventScript_Attendant_Text_2:
# 19 "data/maps/BattleResort_SyndicateSpa/scripts.pory"
	.string "Oh, I'm sorry. The salt's imported.$"

BattleResort_SyndicateSpa_EventScript_Attendant_Text_3:
# 22 "data/maps/BattleResort_SyndicateSpa/scripts.pory"
	.string "Who's having it?$"

BattleResort_SyndicateSpa_EventScript_Attendant_Text_4:
# 29 "data/maps/BattleResort_SyndicateSpa/scripts.pory"
	.string "{STR_VAR_1} couldn't be any fonder\n"
	.string "of you. Keep your money!$"

BattleResort_SyndicateSpa_EventScript_Attendant_Text_5:
# 40 "data/maps/BattleResort_SyndicateSpa/scripts.pory"
	.string "There! {STR_VAR_1} is glowing, and it\n"
	.string "can't stop looking at you.$"

BattleResort_SyndicateSpa_EventScript_AttendantBye_Text_0:
# 47 "data/maps/BattleResort_SyndicateSpa/scripts.pory"
	.string "Do enjoy the garden.$"

BattleResort_SyndicateSpa_EventScript_Footprint_Text_0:
# 55 "data/maps/BattleResort_SyndicateSpa/scripts.pory"
	.string "I only ever look at footprints. If a\n"
	.string "Pokémon truly loves somebody, its\l"
	.string "prints walk right beside theirs.\p"
	.string "Would you like me to look at one of\n"
	.string "yours?$"

BattleResort_SyndicateSpa_EventScript_Footprint_Text_1:
# 68 "data/maps/BattleResort_SyndicateSpa/scripts.pory"
	.string "{STR_VAR_1} has its Footprint\n"
	.string "Ribbon, and those prints are still as\l"
	.string "close as ever.$"

BattleResort_SyndicateSpa_EventScript_Footprint_Text_2:
# 73 "data/maps/BattleResort_SyndicateSpa/scripts.pory"
	.string "{STR_VAR_1}'s prints wander off a\n"
	.string "little, just there. Give it time. And\l"
	.string "towels.$"

BattleResort_SyndicateSpa_EventScript_Footprint_Text_3:
# 77 "data/maps/BattleResort_SyndicateSpa/scripts.pory"
	.string "Oh, look! Side by side, the whole way.\n"
	.string "{STR_VAR_1} has to have this.$"

BattleResort_SyndicateSpa_EventScript_Chair_Text_0:
# 86 "data/maps/BattleResort_SyndicateSpa/scripts.pory"
	.string "{PLAYER}, our favourite neighbour!\n"
	.string "None of this would be here without your\l"
	.string "party.\p"
	.string "Our own ribbon is for a Pokémon who has\n"
	.string "ten already. Is there one you'd like me\l"
	.string "to see?$"

BattleResort_SyndicateSpa_EventScript_Chair_Text_1:
# 88 "data/maps/BattleResort_SyndicateSpa/scripts.pory"
	.string "Then come and look at the water.$"

BattleResort_SyndicateSpa_EventScript_Chair_Text_2:
# 100 "data/maps/BattleResort_SyndicateSpa/scripts.pory"
	.string "{STR_VAR_1} is one of us for life. It\n"
	.string "may have the good chair.$"

BattleResort_SyndicateSpa_EventScript_Chair_Text_3:
# 105 "data/maps/BattleResort_SyndicateSpa/scripts.pory"
	.string "{STR_VAR_1}'s ribbons:\n"
	.string "{STR_VAR_3}\p"
	.string "A very promising start! We begin at ten.$"

BattleResort_SyndicateSpa_EventScript_Chair_Text_4:
# 109 "data/maps/BattleResort_SyndicateSpa/scripts.pory"
	.string "Ten ribbons! Stand up straight,\n"
	.string "{STR_VAR_1}. This is the only one\l"
	.string "that matters.$"

BattleResort_SyndicateSpa_EventScript_Azumarill_Text_0:
# 116 "data/maps/BattleResort_SyndicateSpa/scripts.pory"
	.string "It's far too comfortable to look up.$"
