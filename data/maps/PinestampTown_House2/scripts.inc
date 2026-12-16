PinestampTown_House2_MapScripts::
	.byte 0


PinestampTown_House2_EventScript_Npc1::
# 4 "data/maps/PinestampTown_House2/scripts.pory"
	lock
# 5 "data/maps/PinestampTown_House2/scripts.pory"
	faceplayer
# 6 "data/maps/PinestampTown_House2/scripts.pory"
	callnative Allotment_GetState
# 7 "data/maps/PinestampTown_House2/scripts.pory"
	compare VAR_RESULT, ALLOTMENT_STATE_STARTED
	goto_if_ne PinestampTown_House2_EventScript_Npc1_2
# 12 "data/maps/PinestampTown_House2/scripts.pory"
	setvar VAR_0x8004, ALLOTMENT_RESIDENT_FAMILY
# 13 "data/maps/PinestampTown_House2/scripts.pory"
	callnative Allotment_Chat
# 14 "data/maps/PinestampTown_House2/scripts.pory"
	copyvar VAR_0x8009, VAR_RESULT
# 15 "data/maps/PinestampTown_House2/scripts.pory"
	call PinestampAllotments_EventScript_PerkNews
# 16 "data/maps/PinestampTown_House2/scripts.pory"
	switch VAR_0x8009
# 17 "data/maps/PinestampTown_House2/scripts.pory"
	case 0, PinestampTown_House2_EventScript_Npc1_6
# 18 "data/maps/PinestampTown_House2/scripts.pory"
	case 1, PinestampTown_House2_EventScript_Npc1_7
# 19 "data/maps/PinestampTown_House2/scripts.pory"
	message PinestampTown_House2_EventScript_Npc1_Text_2
PinestampTown_House2_EventScript_Npc1_4:
# 21 "data/maps/PinestampTown_House2/scripts.pory"
	call PinestampAllotments_EventScript_Neighbour
# 22 "data/maps/PinestampTown_House2/scripts.pory"
	msgbox PinestampTown_House2_EventScript_Npc1_Text_3
# 23 "data/maps/PinestampTown_House2/scripts.pory"
	release
	end

PinestampTown_House2_EventScript_Npc1_2:
# 8 "data/maps/PinestampTown_House2/scripts.pory"
	msgbox PinestampTown_House2_EventScript_Npc1_Text_0
# 9 "data/maps/PinestampTown_House2/scripts.pory"
	release
	end

PinestampTown_House2_EventScript_Npc1_6:
# 17 "data/maps/PinestampTown_House2/scripts.pory"
	message PinestampTown_House2_EventScript_Npc1_Text_0
	goto PinestampTown_House2_EventScript_Npc1_4

PinestampTown_House2_EventScript_Npc1_7:
# 18 "data/maps/PinestampTown_House2/scripts.pory"
	message PinestampTown_House2_EventScript_Npc1_Text_1
	goto PinestampTown_House2_EventScript_Npc1_4


PinestampTown_House2_EventScript_Npc1_Text_0:
# 8 "data/maps/PinestampTown_House2/scripts.pory"
	.string "My family has lived in Pinestamp for\n"
	.string "five generations. It's never changed,\l"
	.string "and that suits me fine.$"

PinestampTown_House2_EventScript_Npc1_Text_1:
# 18 "data/maps/PinestampTown_House2/scripts.pory"
	.string "There were beds all along that road\n"
	.string "when I was a girl. It does me good to see\l"
	.string "somebody out there again.$"

PinestampTown_House2_EventScript_Npc1_Text_2:
# 19 "data/maps/PinestampTown_House2/scripts.pory"
	.string "Eleven of us for dinner tonight. I'd\n"
	.string "need a whole box of vegetables, and\l"
	.string "I've got one carrot.$"

PinestampTown_House2_EventScript_Npc1_Text_3:
# 22 "data/maps/PinestampTown_House2/scripts.pory"
	.string "Come again. Mind the step, it's older\n"
	.string "than I am.$"
