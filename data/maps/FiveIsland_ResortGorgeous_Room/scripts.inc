FiveIsland_ResortGorgeous_Room_MapScripts::
	.byte 0


FiveIsland_ResortGorgeous_Room_EventScript_Bed::
# 5 "data/maps/FiveIsland_ResortGorgeous_Room/scripts.pory"
	lockall
# 6 "data/maps/FiveIsland_ResortGorgeous_Room/scripts.pory"
	msgbox FiveIsland_ResortGorgeous_Room_EventScript_Bed_Text_0, MSGBOX_YESNO
# 7 "data/maps/FiveIsland_ResortGorgeous_Room/scripts.pory"
	closemessage
# 8 "data/maps/FiveIsland_ResortGorgeous_Room/scripts.pory"
	compare VAR_RESULT, YES
	goto_if_eq FiveIsland_ResortGorgeous_Room_EventScript_Bed_2
FiveIsland_ResortGorgeous_Room_EventScript_Bed_1:
# 16 "data/maps/FiveIsland_ResortGorgeous_Room/scripts.pory"
	releaseall
	end

FiveIsland_ResortGorgeous_Room_EventScript_Bed_2:
# 9 "data/maps/FiveIsland_ResortGorgeous_Room/scripts.pory"
	fadescreenswapbuffers FADE_TO_BLACK
# 10 "data/maps/FiveIsland_ResortGorgeous_Room/scripts.pory"
	special HealPlayerParty
# 11 "data/maps/FiveIsland_ResortGorgeous_Room/scripts.pory"
	playfanfare MUS_HEAL
# 12 "data/maps/FiveIsland_ResortGorgeous_Room/scripts.pory"
	waitfanfare
# 13 "data/maps/FiveIsland_ResortGorgeous_Room/scripts.pory"
	fadescreenswapbuffers FADE_FROM_BLACK
# 14 "data/maps/FiveIsland_ResortGorgeous_Room/scripts.pory"
	msgbox FiveIsland_ResortGorgeous_Room_EventScript_Bed_Text_1
	goto FiveIsland_ResortGorgeous_Room_EventScript_Bed_1


FiveIsland_ResortGorgeous_Room_EventScript_Window::
# 21 "data/maps/FiveIsland_ResortGorgeous_Room/scripts.pory"
	msgbox FiveIsland_ResortGorgeous_Room_EventScript_Window_Text_0, MSGBOX_SIGN
	return


FiveIsland_ResortGorgeous_Room_EventScript_Card::
# 25 "data/maps/FiveIsland_ResortGorgeous_Room/scripts.pory"
	msgbox FiveIsland_ResortGorgeous_Room_EventScript_Card_Text_0, MSGBOX_SIGN
	return


FiveIsland_ResortGorgeous_Room_EventScript_Bed_Text_0:
# 6 "data/maps/FiveIsland_ResortGorgeous_Room/scripts.pory"
	.string "It's a very soft bed, and somebody has\n"
	.string "left a chocolate on the pillow. Have a\l"
	.string "lie-down?$"

FiveIsland_ResortGorgeous_Room_EventScript_Bed_Text_1:
# 14 "data/maps/FiveIsland_ResortGorgeous_Room/scripts.pory"
	.string "You and your Pokémon feel well rested.$"

FiveIsland_ResortGorgeous_Room_EventScript_Window_Text_0:
# 21 "data/maps/FiveIsland_ResortGorgeous_Room/scripts.pory"
	.string "The sea's as flat as a plate, all the way\n"
	.string "to Kanto.$"

FiveIsland_ResortGorgeous_Room_EventScript_Card_Text_0:
# 25 "data/maps/FiveIsland_ResortGorgeous_Room/scripts.pory"
	.string "“With my compliments, partner.”\p"
	.string "On the back, in very small print:\n"
	.string "“Guests may be photographed for our\l"
	.string "brochure.”$"
