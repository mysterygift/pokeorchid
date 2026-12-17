NineIsland_MapScripts::
# 2 "data/maps/NineIsland/scripts.pory"
	map_script MAP_SCRIPT_ON_TRANSITION, NineIsland_MapScripts_MAP_SCRIPT_ON_TRANSITION
	.byte 0

NineIsland_MapScripts_MAP_SCRIPT_ON_TRANSITION:
# 3 "data/maps/NineIsland/scripts.pory"
	setflag FLAG_VISITED_NINE_ISLAND
# 4 "data/maps/NineIsland/scripts.pory"
	compare VAR_SEVII_NINE, SEVII_NINE_TICKET
	goto_if_ge NineIsland_MapScripts_MAP_SCRIPT_ON_TRANSITION_1
	return

NineIsland_MapScripts_MAP_SCRIPT_ON_TRANSITION_1:
# 5 "data/maps/NineIsland/scripts.pory"
	setobjectxyperm LOCALID_NINE_TICKET_SELLER, 26, 16
# 6 "data/maps/NineIsland/scripts.pory"
	setobjectmovementtype LOCALID_NINE_TICKET_SELLER, MOVEMENT_TYPE_FACE_LEFT
	return


NineIsland_EventScript_TicketSeller::
# 13 "data/maps/NineIsland/scripts.pory"
	lock
# 14 "data/maps/NineIsland/scripts.pory"
	faceplayer
# 15 "data/maps/NineIsland/scripts.pory"
	compare VAR_SEVII_STORY, SEVII_STORY_QUAKE
	goto_if_ge NineIsland_EventScript_TicketSeller_2
# 20 "data/maps/NineIsland/scripts.pory"
	compare VAR_SEVII_NINE, SEVII_NINE_TICKET
	goto_if_ge NineIsland_EventScript_TicketSeller_5
# 25 "data/maps/NineIsland/scripts.pory"
	goto_if_set FLAG_SEVII_NINE_SWEEPER, NineIsland_EventScript_TicketSeller_8
NineIsland_EventScript_TicketSeller_7:
# 29 "data/maps/NineIsland/scripts.pory"
	msgbox NineIsland_EventScript_TicketSeller_Text_3, MSGBOX_YESNO
# 30 "data/maps/NineIsland/scripts.pory"
	compare VAR_RESULT, NO
	goto_if_eq NineIsland_EventScript_TicketSeller_11
# 35 "data/maps/NineIsland/scripts.pory"
	checkmoney 1500
# 36 "data/maps/NineIsland/scripts.pory"
	compare VAR_RESULT, FALSE
	goto_if_eq NineIsland_EventScript_TicketSeller_14
# 41 "data/maps/NineIsland/scripts.pory"
	removemoney 1500
# 42 "data/maps/NineIsland/scripts.pory"
	playse SE_SHOP
# 43 "data/maps/NineIsland/scripts.pory"
	msgbox NineIsland_EventScript_TicketSeller_Text_6
# 44 "data/maps/NineIsland/scripts.pory"
	goto NineIsland_EventScript_TicketSellerStepAside
	return

NineIsland_EventScript_TicketSeller_2:
# 16 "data/maps/NineIsland/scripts.pory"
	msgbox NineIsland_EventScript_TicketSeller_Text_0
# 17 "data/maps/NineIsland/scripts.pory"
	release
	end

NineIsland_EventScript_TicketSeller_5:
# 21 "data/maps/NineIsland/scripts.pory"
	msgbox NineIsland_EventScript_TicketSeller_Text_1
# 22 "data/maps/NineIsland/scripts.pory"
	release
	end

NineIsland_EventScript_TicketSeller_8:
# 26 "data/maps/NineIsland/scripts.pory"
	msgbox NineIsland_EventScript_TicketSeller_Text_2
# 27 "data/maps/NineIsland/scripts.pory"
	goto NineIsland_EventScript_TicketSellerStepAside
	goto NineIsland_EventScript_TicketSeller_7

NineIsland_EventScript_TicketSeller_11:
# 31 "data/maps/NineIsland/scripts.pory"
	msgbox NineIsland_EventScript_TicketSeller_Text_4
# 32 "data/maps/NineIsland/scripts.pory"
	release
	end

NineIsland_EventScript_TicketSeller_14:
# 37 "data/maps/NineIsland/scripts.pory"
	msgbox NineIsland_EventScript_TicketSeller_Text_5
# 38 "data/maps/NineIsland/scripts.pory"
	release
	end


NineIsland_EventScript_TicketSellerStepAside::
# 48 "data/maps/NineIsland/scripts.pory"
	closemessage
# 49 "data/maps/NineIsland/scripts.pory"
	applymovement LOCALID_NINE_TICKET_SELLER, NineIsland_Movement_StepAside
# 50 "data/maps/NineIsland/scripts.pory"
	waitmovement 0
# 51 "data/maps/NineIsland/scripts.pory"
	setobjectxyperm LOCALID_NINE_TICKET_SELLER, 26, 16
# 52 "data/maps/NineIsland/scripts.pory"
	setvar VAR_SEVII_NINE, SEVII_NINE_TICKET
# 53 "data/maps/NineIsland/scripts.pory"
	release
	end


# 57 "data/maps/NineIsland/scripts.pory"
NineIsland_Movement_StepAside:
# 58 "data/maps/NineIsland/scripts.pory"
	walk_right
# 59 "data/maps/NineIsland/scripts.pory"
	walk_down
# 60 "data/maps/NineIsland/scripts.pory"
	face_left
	step_end

NineIsland_EventScript_ShrineKeeper::
# 64 "data/maps/NineIsland/scripts.pory"
	lock
# 65 "data/maps/NineIsland/scripts.pory"
	faceplayer
# 66 "data/maps/NineIsland/scripts.pory"
	msgbox NineIsland_EventScript_ShrineKeeper_Text_0
# 67 "data/maps/NineIsland/scripts.pory"
	compare VAR_SEVII_NINE, SEVII_NINE_TICKET
	goto_if_lt NineIsland_EventScript_ShrineKeeper_3
NineIsland_EventScript_ShrineKeeper_1:
# 71 "data/maps/NineIsland/scripts.pory"
	release
	end

NineIsland_EventScript_ShrineKeeper_2:
# 68 "data/maps/NineIsland/scripts.pory"
	msgbox NineIsland_EventScript_ShrineKeeper_Text_1
# 69 "data/maps/NineIsland/scripts.pory"
	setflag FLAG_SEVII_NINE_SWEEPER
	goto NineIsland_EventScript_ShrineKeeper_1

NineIsland_EventScript_ShrineKeeper_3:
# 67 "data/maps/NineIsland/scripts.pory"
	goto_if_unset FLAG_SEVII_NINE_SWEEPER, NineIsland_EventScript_ShrineKeeper_2
	goto NineIsland_EventScript_ShrineKeeper_1


NineIsland_EventScript_Stall::
# 76 "data/maps/NineIsland/scripts.pory"
	lock
# 77 "data/maps/NineIsland/scripts.pory"
	faceplayer
# 78 "data/maps/NineIsland/scripts.pory"
	message NineIsland_EventScript_Stall_Text_0
# 79 "data/maps/NineIsland/scripts.pory"
	waitmessage
# 80 "data/maps/NineIsland/scripts.pory"
	pokemart NineIsland_Stall
# 81 "data/maps/NineIsland/scripts.pory"
	msgbox NineIsland_EventScript_Stall_Text_1
# 82 "data/maps/NineIsland/scripts.pory"
	release
	end


	.align 2
# 86 "data/maps/NineIsland/scripts.pory"
NineIsland_Stall:
# 87 "data/maps/NineIsland/scripts.pory"
	.2byte ITEM_DRAGON_FANG
# 88 "data/maps/NineIsland/scripts.pory"
	.2byte ITEM_DRAGON_GEM
# 89 "data/maps/NineIsland/scripts.pory"
	.2byte ITEM_HABAN_BERRY
	.2byte ITEM_NONE

NineIsland_EventScript_Hiker::
# 93 "data/maps/NineIsland/scripts.pory"
	msgbox NineIsland_EventScript_Hiker_Text_0, MSGBOX_NPC
	return


NineIsland_EventScript_Girl::
# 97 "data/maps/NineIsland/scripts.pory"
	msgbox NineIsland_EventScript_Girl_Text_0, MSGBOX_NPC
	return


NineIsland_EventScript_Boy::
# 101 "data/maps/NineIsland/scripts.pory"
	msgbox NineIsland_EventScript_Boy_Text_0, MSGBOX_NPC
	return


NineIsland_EventScript_Woman::
# 105 "data/maps/NineIsland/scripts.pory"
	msgbox NineIsland_EventScript_Woman_Text_0, MSGBOX_NPC
	return


NineIsland_EventScript_Camper::
# 109 "data/maps/NineIsland/scripts.pory"
	msgbox NineIsland_EventScript_Camper_Text_0, MSGBOX_NPC
	return


NineIsland_EventScript_OldMan::
# 113 "data/maps/NineIsland/scripts.pory"
	msgbox NineIsland_EventScript_OldMan_Text_0, MSGBOX_NPC
	return


NineIsland_EventScript_OldWoman::
# 117 "data/maps/NineIsland/scripts.pory"
	msgbox NineIsland_EventScript_OldWoman_Text_0, MSGBOX_NPC
	return


NineIsland_EventScript_Pokefan::
# 121 "data/maps/NineIsland/scripts.pory"
	msgbox NineIsland_EventScript_Pokefan_Text_0, MSGBOX_NPC
	return


NineIsland_EventScript_IslandSign::
# 125 "data/maps/NineIsland/scripts.pory"
	msgbox NineIsland_EventScript_IslandSign_Text_0, MSGBOX_SIGN
	return


NineIsland_EventScript_RockSign::
# 129 "data/maps/NineIsland/scripts.pory"
	msgbox NineIsland_EventScript_RockSign_Text_0, MSGBOX_SIGN
	return


NineIsland_EventScript_GuestHouseSign::
# 133 "data/maps/NineIsland/scripts.pory"
	msgbox NineIsland_EventScript_GuestHouseSign_Text_0, MSGBOX_SIGN
	return


NineIsland_EventScript_GymNotice::
# 138 "data/maps/NineIsland/scripts.pory"
	lockall
# 139 "data/maps/NineIsland/scripts.pory"
	msgbox NineIsland_EventScript_GymNotice_Text_0
# 140 "data/maps/NineIsland/scripts.pory"
	releaseall
	end


NineIsland_EventScript_TicketSeller_Text_0:
# 16 "data/maps/NineIsland/scripts.pory"
	.string "After that shake, the Rock's closed\n"
	.string "until further notice. Refunds are at\l"
	.string "Resort Gorgeous.\p"
	.string "I'll let you in, though. You look like you\n"
	.string "know your way.$"

NineIsland_EventScript_TicketSeller_Text_1:
# 21 "data/maps/NineIsland/scripts.pory"
	.string "Enjoy the Rock! Mind the ladders. Mind\n"
	.string "the nests. Don't mind the people with\l"
	.string "the instruments.$"

NineIsland_EventScript_TicketSeller_Text_2:
# 26 "data/maps/NineIsland/scripts.pory"
	.string "Navel Rock, by Grand Table! Tickets\n"
	.string "just in, still warm from the… Oh. You've\l"
	.string "come to sweep the steps?\p"
	.string "…The keeper sent you, didn't she. All\n"
	.string "right, all right. Up you go, and mind you\l"
	.string "do sweep.$"

NineIsland_EventScript_TicketSeller_Text_3:
# 29 "data/maps/NineIsland/scripts.pory"
	.string "Navel Rock, by Grand Table! The tickets\n"
	.string "came this morning.\p"
	.string "Up to Ho-Oh's nest and down to Lugia's,\n"
	.string "¥1,500. Guaranteed nests! Will you buy\l"
	.string "one?$"

NineIsland_EventScript_TicketSeller_Text_4:
# 31 "data/maps/NineIsland/scripts.pory"
	.string "No ticket, no Rock. I'm sorry, but it's\n"
	.string "the rule. Somebody made it this week.$"

NineIsland_EventScript_TicketSeller_Text_5:
# 37 "data/maps/NineIsland/scripts.pory"
	.string "Ah, you're a little short. Come back when\n"
	.string "the till's happier.$"

NineIsland_EventScript_TicketSeller_Text_6:
# 43 "data/maps/NineIsland/scripts.pory"
	.string "Thank you very much! Here's your\n"
	.string "ticket. I'll hold on to it for you. It's\l"
	.string "mostly for show.$"

NineIsland_EventScript_ShrineKeeper_Text_0:
# 66 "data/maps/NineIsland/scripts.pory"
	.string "Welcome to Nine Island. I look after the\n"
	.string "Rock, as my mother did.\p"
	.string "Two great birds nested up there once,\n"
	.string "one at the very top and one at the very\l"
	.string "bottom. That was in her grandmother's\l"
	.string "time.\p"
	.string "They left one evening, together. Nobody\n"
	.string "here frightened them off. We still\l"
	.string "sweep the steps, just in case.$"

NineIsland_EventScript_ShrineKeeper_Text_1:
# 68 "data/maps/NineIsland/scripts.pory"
	.string "Tickets! For the Rock! My mother would\n"
	.string "have laughed until she cried.\p"
	.string "Tell that young man you've come to\n"
	.string "sweep the steps. Everyone who sweeps\l"
	.string "goes up for nothing. It's always been\l"
	.string "the rule.$"

NineIsland_EventScript_Stall_Text_0:
# 78 "data/maps/NineIsland/scripts.pory"
	.string "Hello! All this came over on the same\n"
	.string "boat as you.$"

NineIsland_EventScript_Stall_Text_1:
# 81 "data/maps/NineIsland/scripts.pory"
	.string "Thanks! Mind the steps. They're steeper\n"
	.string "with shopping.$"

NineIsland_EventScript_Hiker_Text_0:
# 93 "data/maps/NineIsland/scripts.pory"
	.string "I've climbed Mt. Ember and walked every\n"
	.string "yard of Sevault Canyon. This is the last\l"
	.string "one on my list.\p"
	.string "After that I'll need a new list.$"

NineIsland_EventScript_Girl_Text_0:
# 97 "data/maps/NineIsland/scripts.pory"
	.string "I'm Ho-Oh! I live at the top. He's Lugia,\n"
	.string "so he has to stay at the bottom of the\l"
	.string "stairs.$"

NineIsland_EventScript_Boy_Text_0:
# 101 "data/maps/NineIsland/scripts.pory"
	.string "I'm always Lugia. It's fine. Lugia can\n"
	.string "hold his breath for an hour.\p"
	.string "… … …\p"
	.string "That was practice.$"

NineIsland_EventScript_Woman_Text_0:
# 105 "data/maps/NineIsland/scripts.pory"
	.string "I came for a weekend to see the Rock.\n"
	.string "That was four years ago.\p"
	.string "People kept asking whether I'd like to\n"
	.string "stay for supper, and I kept saying yes.$"

NineIsland_EventScript_Camper_Text_0:
# 109 "data/maps/NineIsland/scripts.pory"
	.string "You're the first person I've seen with\n"
	.string "seven of those Badges! The sailor won't\l"
	.string "bring just anybody, you know. I had to\l"
	.string "promise to wash his boat.$"

NineIsland_EventScript_OldMan_Text_0:
# 113 "data/maps/NineIsland/scripts.pory"
	.string "One to Seven, and then Nine. The fellow\n"
	.string "who made the map counted a sandbank,\l"
	.string "and in the morning it had gone. That's\l"
	.string "all there is to it.$"

NineIsland_EventScript_OldWoman_Text_0:
# 117 "data/maps/NineIsland/scripts.pory"
	.string "Don't you listen to him. There was an\n"
	.string "Eight Island. My aunt had a lovely little\l"
	.string "place there.\p"
	.string "It moved.$"

NineIsland_EventScript_Pokefan_Text_0:
# 121 "data/maps/NineIsland/scripts.pory"
	.string "I'm over from Vermilion City with my\n"
	.string "sister. We'd never have done this\l"
	.string "crossing when we were girls. It was too\l"
	.string "rough.\p"
	.string "Then there was that accident in Hoenn,\n"
	.string "years ago, and now look at it. Like a\l"
	.string "pond!$"

NineIsland_EventScript_IslandSign_Text_0:
# 125 "data/maps/NineIsland/scripts.pory"
	.string "NINE ISLAND\n"
	.string "The village under the Rock.$"

NineIsland_EventScript_RockSign_Text_0:
# 129 "data/maps/NineIsland/scripts.pory"
	.string "NAVEL ROCK\n"
	.string "Mind your head. Mind the birds.$"

NineIsland_EventScript_GuestHouseSign_Text_0:
# 133 "data/maps/NineIsland/scripts.pory"
	.string "Guest houses: one to the right, one up\n"
	.string "the steps.\n"
	.string "Supper's at seven, or whenever you\l"
	.string "arrive.$"

NineIsland_EventScript_GymNotice_Text_0:
# 139 "data/maps/NineIsland/scripts.pory"
	.string "The doors are locked. There's a notice\n"
	.string "on them in a large, bold hand.\p"
	.string "“I am needed on the Rock. The League\n"
	.string "will wait, and so will I. Lance”$"
