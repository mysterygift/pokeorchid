NineIsland_House4_MapScripts::
	.byte 0


NineIsland_House4_EventScript_Fisher::
# 4 "data/maps/NineIsland_House4/scripts.pory"
	lock
# 5 "data/maps/NineIsland_House4/scripts.pory"
	faceplayer
# 6 "data/maps/NineIsland_House4/scripts.pory"
	goto_if_set FLAG_SEVII_NINE_DRAGON_SCALE, NineIsland_House4_EventScript_Fisher_2
# 11 "data/maps/NineIsland_House4/scripts.pory"
	msgbox NineIsland_House4_EventScript_Fisher_Text_1
# 12 "data/maps/NineIsland_House4/scripts.pory"
	giveitem ITEM_DRAGON_SCALE
# 13 "data/maps/NineIsland_House4/scripts.pory"
	compare VAR_RESULT, FALSE
	goto_if_eq NineIsland_House4_EventScript_Fisher_5
# 18 "data/maps/NineIsland_House4/scripts.pory"
	setflag FLAG_SEVII_NINE_DRAGON_SCALE
# 19 "data/maps/NineIsland_House4/scripts.pory"
	release
	end

NineIsland_House4_EventScript_Fisher_2:
# 7 "data/maps/NineIsland_House4/scripts.pory"
	msgbox NineIsland_House4_EventScript_Fisher_Text_0
# 8 "data/maps/NineIsland_House4/scripts.pory"
	release
	end

NineIsland_House4_EventScript_Fisher_5:
# 14 "data/maps/NineIsland_House4/scripts.pory"
	msgbox NineIsland_House4_EventScript_Fisher_Text_2
# 15 "data/maps/NineIsland_House4/scripts.pory"
	release
	end


NineIsland_House4_EventScript_Fisher_Text_0:
# 7 "data/maps/NineIsland_House4/scripts.pory"
	.string "That Seadra's still out there by the\n"
	.string "rocks. It waves. Well, I wave, and it\l"
	.string "looks.$"

NineIsland_House4_EventScript_Fisher_Text_1:
# 11 "data/maps/NineIsland_House4/scripts.pory"
	.string "Come in, sit down! You've crossed the\n"
	.string "whole archipelago, by the look of you.\p"
	.string "A big old Seadra got in my net last week.\n"
	.string "I let it go, and it left me this. What am\l"
	.string "I going to do with it? You have it.$"

NineIsland_House4_EventScript_Fisher_Text_2:
# 14 "data/maps/NineIsland_House4/scripts.pory"
	.string "No room? I'll keep it on the shelf for\n"
	.string "you.$"
