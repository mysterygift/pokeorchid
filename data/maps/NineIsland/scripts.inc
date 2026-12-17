NineIsland_MapScripts::
# 2 "data/maps/NineIsland/scripts.pory"
	map_script MAP_SCRIPT_ON_TRANSITION, NineIsland_MapScripts_MAP_SCRIPT_ON_TRANSITION
	.byte 0

NineIsland_MapScripts_MAP_SCRIPT_ON_TRANSITION:
# 3 "data/maps/NineIsland/scripts.pory"
	setflag FLAG_VISITED_NINE_ISLAND
	return


NineIsland_EventScript_TicketSeller::
# 8 "data/maps/NineIsland/scripts.pory"
	msgbox NineIsland_EventScript_TicketSeller_Text_0, MSGBOX_NPC
	return


NineIsland_EventScript_ShrineKeeper::
# 12 "data/maps/NineIsland/scripts.pory"
	msgbox NineIsland_EventScript_ShrineKeeper_Text_0, MSGBOX_NPC
	return


NineIsland_EventScript_Stall::
# 16 "data/maps/NineIsland/scripts.pory"
	lock
# 17 "data/maps/NineIsland/scripts.pory"
	faceplayer
# 18 "data/maps/NineIsland/scripts.pory"
	message NineIsland_EventScript_Stall_Text_0
# 19 "data/maps/NineIsland/scripts.pory"
	waitmessage
# 20 "data/maps/NineIsland/scripts.pory"
	pokemart NineIsland_Stall
# 21 "data/maps/NineIsland/scripts.pory"
	msgbox NineIsland_EventScript_Stall_Text_1
# 22 "data/maps/NineIsland/scripts.pory"
	release
	end


	.align 2
# 26 "data/maps/NineIsland/scripts.pory"
NineIsland_Stall:
# 27 "data/maps/NineIsland/scripts.pory"
	.2byte ITEM_DRAGON_FANG
# 28 "data/maps/NineIsland/scripts.pory"
	.2byte ITEM_DRAGON_GEM
# 29 "data/maps/NineIsland/scripts.pory"
	.2byte ITEM_HABAN_BERRY
	.2byte ITEM_NONE

NineIsland_EventScript_Hiker::
# 33 "data/maps/NineIsland/scripts.pory"
	msgbox NineIsland_EventScript_Hiker_Text_0, MSGBOX_NPC
	return


NineIsland_EventScript_Girl::
# 37 "data/maps/NineIsland/scripts.pory"
	msgbox NineIsland_EventScript_Girl_Text_0, MSGBOX_NPC
	return


NineIsland_EventScript_Boy::
# 41 "data/maps/NineIsland/scripts.pory"
	msgbox NineIsland_EventScript_Boy_Text_0, MSGBOX_NPC
	return


NineIsland_EventScript_Woman::
# 45 "data/maps/NineIsland/scripts.pory"
	msgbox NineIsland_EventScript_Woman_Text_0, MSGBOX_NPC
	return


NineIsland_EventScript_Camper::
# 49 "data/maps/NineIsland/scripts.pory"
	msgbox NineIsland_EventScript_Camper_Text_0, MSGBOX_NPC
	return


NineIsland_EventScript_OldMan::
# 53 "data/maps/NineIsland/scripts.pory"
	msgbox NineIsland_EventScript_OldMan_Text_0, MSGBOX_NPC
	return


NineIsland_EventScript_OldWoman::
# 57 "data/maps/NineIsland/scripts.pory"
	msgbox NineIsland_EventScript_OldWoman_Text_0, MSGBOX_NPC
	return


NineIsland_EventScript_Pokefan::
# 61 "data/maps/NineIsland/scripts.pory"
	msgbox NineIsland_EventScript_Pokefan_Text_0, MSGBOX_NPC
	return


NineIsland_EventScript_IslandSign::
# 65 "data/maps/NineIsland/scripts.pory"
	msgbox NineIsland_EventScript_IslandSign_Text_0, MSGBOX_SIGN
	return


NineIsland_EventScript_RockSign::
# 69 "data/maps/NineIsland/scripts.pory"
	msgbox NineIsland_EventScript_RockSign_Text_0, MSGBOX_SIGN
	return


NineIsland_EventScript_GuestHouseSign::
# 73 "data/maps/NineIsland/scripts.pory"
	msgbox NineIsland_EventScript_GuestHouseSign_Text_0, MSGBOX_SIGN
	return


NineIsland_EventScript_GymNotice::
# 78 "data/maps/NineIsland/scripts.pory"
	lockall
# 79 "data/maps/NineIsland/scripts.pory"
	msgbox NineIsland_EventScript_GymNotice_Text_0
# 80 "data/maps/NineIsland/scripts.pory"
	releaseall
	end


NineIsland_EventScript_TicketSeller_Text_0:
# 8 "data/maps/NineIsland/scripts.pory"
	.string "Navel Rock, by Grand Table! See the\n"
	.string "nests of Ho-Oh and Lugia. Guaranteed\l"
	.string "nests.\p"
	.string "The Rock isn't open today. The tickets\n"
	.string "are still at the printer's. Do come back,\l"
	.string "though. It'll be worth the climb.$"

NineIsland_EventScript_ShrineKeeper_Text_0:
# 12 "data/maps/NineIsland/scripts.pory"
	.string "Welcome to Nine Island. I look after the\n"
	.string "Rock, as my mother did.\p"
	.string "Two great birds nested up there once,\n"
	.string "one at the very top and one at the very\l"
	.string "bottom. That was in her grandmother's\l"
	.string "time.\p"
	.string "They left one evening, together. Nobody\n"
	.string "here frightened them off. We still\l"
	.string "sweep the steps, just in case.$"

NineIsland_EventScript_Stall_Text_0:
# 18 "data/maps/NineIsland/scripts.pory"
	.string "Hello! All this came over on the same\n"
	.string "boat as you.$"

NineIsland_EventScript_Stall_Text_1:
# 21 "data/maps/NineIsland/scripts.pory"
	.string "Thanks! Mind the steps. They're steeper\n"
	.string "with shopping.$"

NineIsland_EventScript_Hiker_Text_0:
# 33 "data/maps/NineIsland/scripts.pory"
	.string "I've climbed Mt. Ember and walked every\n"
	.string "yard of Sevault Canyon. This is the last\l"
	.string "one on my list.\p"
	.string "After that I'll need a new list.$"

NineIsland_EventScript_Girl_Text_0:
# 37 "data/maps/NineIsland/scripts.pory"
	.string "I'm Ho-Oh! I live at the top. He's Lugia,\n"
	.string "so he has to stay at the bottom of the\l"
	.string "stairs.$"

NineIsland_EventScript_Boy_Text_0:
# 41 "data/maps/NineIsland/scripts.pory"
	.string "I'm always Lugia. It's fine. Lugia can\n"
	.string "hold his breath for an hour.\p"
	.string "… … …\p"
	.string "That was practice.$"

NineIsland_EventScript_Woman_Text_0:
# 45 "data/maps/NineIsland/scripts.pory"
	.string "I came for a weekend to see the Rock.\n"
	.string "That was four years ago.\p"
	.string "People kept asking whether I'd like to\n"
	.string "stay for supper, and I kept saying yes.$"

NineIsland_EventScript_Camper_Text_0:
# 49 "data/maps/NineIsland/scripts.pory"
	.string "You're the first person I've seen with\n"
	.string "seven of those Badges! The sailor won't\l"
	.string "bring just anybody, you know. I had to\l"
	.string "promise to wash his boat.$"

NineIsland_EventScript_OldMan_Text_0:
# 53 "data/maps/NineIsland/scripts.pory"
	.string "One to Seven, and then Nine. The fellow\n"
	.string "who made the map counted a sandbank,\l"
	.string "and in the morning it had gone. That's\l"
	.string "all there is to it.$"

NineIsland_EventScript_OldWoman_Text_0:
# 57 "data/maps/NineIsland/scripts.pory"
	.string "Don't you listen to him. There was an\n"
	.string "Eight Island. My aunt had a lovely little\l"
	.string "place there.\p"
	.string "It moved.$"

NineIsland_EventScript_Pokefan_Text_0:
# 61 "data/maps/NineIsland/scripts.pory"
	.string "I'm over from Vermilion City with my\n"
	.string "sister. We'd never have done this\l"
	.string "crossing when we were girls. It was too\l"
	.string "rough.\p"
	.string "Then there was that accident in Hoenn,\n"
	.string "years ago, and now look at it. Like a\l"
	.string "pond!$"

NineIsland_EventScript_IslandSign_Text_0:
# 65 "data/maps/NineIsland/scripts.pory"
	.string "NINE ISLAND\n"
	.string "The village under the Rock.$"

NineIsland_EventScript_RockSign_Text_0:
# 69 "data/maps/NineIsland/scripts.pory"
	.string "NAVEL ROCK\n"
	.string "Mind your head. Mind the birds.$"

NineIsland_EventScript_GuestHouseSign_Text_0:
# 73 "data/maps/NineIsland/scripts.pory"
	.string "Guest houses: one to the right, one up\n"
	.string "the steps.\n"
	.string "Supper's at seven, or whenever you\l"
	.string "arrive.$"

NineIsland_EventScript_GymNotice_Text_0:
# 79 "data/maps/NineIsland/scripts.pory"
	.string "The doors are locked. There's a notice\n"
	.string "on them in a large, bold hand.\p"
	.string "“I am needed on the Rock. The League\n"
	.string "will wait, and so will I. Lance”$"
