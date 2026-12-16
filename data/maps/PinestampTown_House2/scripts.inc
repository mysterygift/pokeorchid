PinestampTown_House2_MapScripts::
# 2 "data/maps/PinestampTown_House2/scripts.pory"
	map_script MAP_SCRIPT_ON_TRANSITION, PinestampTown_House2_MapScripts_MAP_SCRIPT_ON_TRANSITION
	.byte 0

PinestampTown_House2_MapScripts_MAP_SCRIPT_ON_TRANSITION:
# 3 "data/maps/PinestampTown_House2/scripts.pory"
	call PinestampTown_EventScript_CheckMarket
	return


PinestampTown_House2_EventScript_Npc1::
# 8 "data/maps/PinestampTown_House2/scripts.pory"
	lock
# 9 "data/maps/PinestampTown_House2/scripts.pory"
	faceplayer
# 10 "data/maps/PinestampTown_House2/scripts.pory"
	callnative Allotment_GetState
# 11 "data/maps/PinestampTown_House2/scripts.pory"
	compare VAR_RESULT, ALLOTMENT_STATE_STARTED
	goto_if_ne PinestampTown_House2_EventScript_Npc1_2
# 16 "data/maps/PinestampTown_House2/scripts.pory"
	setvar VAR_0x8004, ALLOTMENT_RESIDENT_FAMILY
# 17 "data/maps/PinestampTown_House2/scripts.pory"
	callnative Allotment_Chat
# 18 "data/maps/PinestampTown_House2/scripts.pory"
	copyvar VAR_0x8009, VAR_RESULT
# 19 "data/maps/PinestampTown_House2/scripts.pory"
	call PinestampAllotments_EventScript_PerkNews
# 20 "data/maps/PinestampTown_House2/scripts.pory"
	call PinestampAllotments_EventScript_TycoonTalk
# 21 "data/maps/PinestampTown_House2/scripts.pory"
	callnative Allotment_GetTycoon
# 22 "data/maps/PinestampTown_House2/scripts.pory"
	compare VAR_RESULT, ALLOTMENT_ACT_SQUEEZE
	goto_if_eq PinestampTown_House2_EventScript_Npc1_5
PinestampTown_House2_EventScript_Npc1_4:
# 25 "data/maps/PinestampTown_House2/scripts.pory"
	switch VAR_0x8009
# 26 "data/maps/PinestampTown_House2/scripts.pory"
	case 0, PinestampTown_House2_EventScript_Npc1_9
# 27 "data/maps/PinestampTown_House2/scripts.pory"
	case 1, PinestampTown_House2_EventScript_Npc1_10
# 28 "data/maps/PinestampTown_House2/scripts.pory"
	case 3, PinestampTown_House2_EventScript_Npc1_11
# 29 "data/maps/PinestampTown_House2/scripts.pory"
	message PinestampTown_House2_EventScript_Npc1_Text_3
PinestampTown_House2_EventScript_Npc1_7:
# 31 "data/maps/PinestampTown_House2/scripts.pory"
	call PinestampAllotments_EventScript_Neighbour
# 32 "data/maps/PinestampTown_House2/scripts.pory"
	msgbox PinestampTown_House2_EventScript_Npc1_Text_4
# 33 "data/maps/PinestampTown_House2/scripts.pory"
	release
	end

PinestampTown_House2_EventScript_Npc1_2:
# 12 "data/maps/PinestampTown_House2/scripts.pory"
	msgbox PinestampTown_House2_EventScript_Npc1_Text_0
# 13 "data/maps/PinestampTown_House2/scripts.pory"
	release
	end

PinestampTown_House2_EventScript_Npc1_5:
# 23 "data/maps/PinestampTown_House2/scripts.pory"
	setvar VAR_0x8009, 3
	goto PinestampTown_House2_EventScript_Npc1_4

PinestampTown_House2_EventScript_Npc1_9:
# 26 "data/maps/PinestampTown_House2/scripts.pory"
	message PinestampTown_House2_EventScript_Npc1_Text_0
	goto PinestampTown_House2_EventScript_Npc1_7

PinestampTown_House2_EventScript_Npc1_10:
# 27 "data/maps/PinestampTown_House2/scripts.pory"
	message PinestampTown_House2_EventScript_Npc1_Text_1
	goto PinestampTown_House2_EventScript_Npc1_7

PinestampTown_House2_EventScript_Npc1_11:
# 28 "data/maps/PinestampTown_House2/scripts.pory"
	message PinestampTown_House2_EventScript_Npc1_Text_2
	goto PinestampTown_House2_EventScript_Npc1_7


PinestampTown_House2_EventScript_Npc1_Text_0:
# 12 "data/maps/PinestampTown_House2/scripts.pory"
	.string "My family has lived in Pinestamp for\n"
	.string "five generations. It's never changed,\l"
	.string "and that suits me fine.$"

PinestampTown_House2_EventScript_Npc1_Text_1:
# 27 "data/maps/PinestampTown_House2/scripts.pory"
	.string "There were beds all along that road\n"
	.string "when I was a girl. It does me good to see\l"
	.string "somebody out there again.$"

PinestampTown_House2_EventScript_Npc1_Text_2:
# 28 "data/maps/PinestampTown_House2/scripts.pory"
	.string "He's made an offer for the allotments\n"
	.string "now. All of them. The council's thinking\l"
	.string "it over, and I don't care for the way it\l"
	.string "thinks.$"

PinestampTown_House2_EventScript_Npc1_Text_3:
# 29 "data/maps/PinestampTown_House2/scripts.pory"
	.string "Eleven of us for dinner tonight. I'd\n"
	.string "need a whole box of vegetables, and\l"
	.string "I've got one carrot.$"

PinestampTown_House2_EventScript_Npc1_Text_4:
# 32 "data/maps/PinestampTown_House2/scripts.pory"
	.string "Come again. Mind the step, it's older\n"
	.string "than I am.$"
