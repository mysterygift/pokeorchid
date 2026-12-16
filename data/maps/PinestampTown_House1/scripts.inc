PinestampTown_House1_MapScripts::
	.byte 0


PinestampTown_House1_EventScript_Npc1::
# 4 "data/maps/PinestampTown_House1/scripts.pory"
	lock
# 5 "data/maps/PinestampTown_House1/scripts.pory"
	faceplayer
# 6 "data/maps/PinestampTown_House1/scripts.pory"
	callnative Allotment_GetState
# 7 "data/maps/PinestampTown_House1/scripts.pory"
	compare VAR_RESULT, ALLOTMENT_STATE_STARTED
	goto_if_ne PinestampTown_House1_EventScript_Npc1_2
# 12 "data/maps/PinestampTown_House1/scripts.pory"
	setvar VAR_0x8004, ALLOTMENT_RESIDENT_COLLECTOR
# 13 "data/maps/PinestampTown_House1/scripts.pory"
	callnative Allotment_Chat
# 14 "data/maps/PinestampTown_House1/scripts.pory"
	copyvar VAR_0x8009, VAR_RESULT
# 15 "data/maps/PinestampTown_House1/scripts.pory"
	call PinestampAllotments_EventScript_PerkNews
# 16 "data/maps/PinestampTown_House1/scripts.pory"
	switch VAR_0x8009
# 17 "data/maps/PinestampTown_House1/scripts.pory"
	case 0, PinestampTown_House1_EventScript_Npc1_6
# 18 "data/maps/PinestampTown_House1/scripts.pory"
	case 1, PinestampTown_House1_EventScript_Npc1_7
# 19 "data/maps/PinestampTown_House1/scripts.pory"
	message PinestampTown_House1_EventScript_Npc1_Text_3
PinestampTown_House1_EventScript_Npc1_4:
# 21 "data/maps/PinestampTown_House1/scripts.pory"
	call PinestampAllotments_EventScript_Neighbour
# 22 "data/maps/PinestampTown_House1/scripts.pory"
	compare VAR_RESULT, ALLOTMENT_TALK_STAMPS
	goto_if_eq PinestampTown_House1_EventScript_Npc1_10
PinestampTown_House1_EventScript_Npc1_9:
# 25 "data/maps/PinestampTown_House1/scripts.pory"
	msgbox PinestampTown_House1_EventScript_Npc1_Text_4
# 26 "data/maps/PinestampTown_House1/scripts.pory"
	release
	end

PinestampTown_House1_EventScript_Npc1_2:
# 8 "data/maps/PinestampTown_House1/scripts.pory"
	msgbox PinestampTown_House1_EventScript_Npc1_Text_0
# 9 "data/maps/PinestampTown_House1/scripts.pory"
	release
	end

PinestampTown_House1_EventScript_Npc1_6:
# 17 "data/maps/PinestampTown_House1/scripts.pory"
	message PinestampTown_House1_EventScript_Npc1_Text_1
	goto PinestampTown_House1_EventScript_Npc1_4

PinestampTown_House1_EventScript_Npc1_7:
# 18 "data/maps/PinestampTown_House1/scripts.pory"
	message PinestampTown_House1_EventScript_Npc1_Text_2
	goto PinestampTown_House1_EventScript_Npc1_4

PinestampTown_House1_EventScript_Npc1_10:
# 23 "data/maps/PinestampTown_House1/scripts.pory"
	call PinestampTown_House1_EventScript_StampBook
	goto PinestampTown_House1_EventScript_Npc1_9


PinestampTown_House1_EventScript_StampBook:
# 32 "data/maps/PinestampTown_House1/scripts.pory"
	callnative Allotment_CheckStamps
# 33 "data/maps/PinestampTown_House1/scripts.pory"
	compare VAR_RESULT, ITEM_NONE
	goto_if_eq PinestampTown_House1_EventScript_StampBook_2
PinestampTown_House1_EventScript_StampBook_5:
# 37 "data/maps/PinestampTown_House1/scripts.pory"
	compare VAR_RESULT, ITEM_NONE
	goto_if_ne PinestampTown_House1_EventScript_StampBook_6
	return

PinestampTown_House1_EventScript_StampBook_2:
# 34 "data/maps/PinestampTown_House1/scripts.pory"
	msgbox PinestampTown_House1_EventScript_StampBook_Text_0
	return

PinestampTown_House1_EventScript_StampBook_6:
# 38 "data/maps/PinestampTown_House1/scripts.pory"
	copyvar VAR_0x8005, VAR_RESULT
# 39 "data/maps/PinestampTown_House1/scripts.pory"
	msgbox PinestampTown_House1_EventScript_StampBook_Text_1
# 40 "data/maps/PinestampTown_House1/scripts.pory"
	giveitem VAR_0x8005
# 41 "data/maps/PinestampTown_House1/scripts.pory"
	compare VAR_RESULT, FALSE
	goto_if_eq PinestampTown_House1_EventScript_StampBook_9
# 45 "data/maps/PinestampTown_House1/scripts.pory"
	callnative Allotment_TookStampPrize
# 46 "data/maps/PinestampTown_House1/scripts.pory"
	compare VAR_RESULT, TRUE
	goto_if_eq PinestampTown_House1_EventScript_StampBook_12
PinestampTown_House1_EventScript_StampBook_11:
# 49 "data/maps/PinestampTown_House1/scripts.pory"
	callnative Allotment_CheckStamps
	goto PinestampTown_House1_EventScript_StampBook_5

PinestampTown_House1_EventScript_StampBook_9:
# 42 "data/maps/PinestampTown_House1/scripts.pory"
	msgbox PinestampTown_House1_EventScript_StampBook_Text_2
	return

PinestampTown_House1_EventScript_StampBook_12:
# 47 "data/maps/PinestampTown_House1/scripts.pory"
	msgbox PinestampTown_House1_EventScript_StampBook_Text_3
	goto PinestampTown_House1_EventScript_StampBook_11


PinestampTown_House1_EventScript_Npc1_Text_0:
# 8 "data/maps/PinestampTown_House1/scripts.pory"
	.string "I collect stamps! Well… stamp. I've got\n"
	.string "one.$"

PinestampTown_House1_EventScript_Npc1_Text_1:
# 17 "data/maps/PinestampTown_House1/scripts.pory"
	.string "I collect stamps! I've got one, and I\n"
	.string "know everything about it.$"

PinestampTown_House1_EventScript_Npc1_Text_2:
# 18 "data/maps/PinestampTown_House1/scripts.pory"
	.string "Do you think they'd ever make a\n"
	.string "strawberry stamp? I'd want two. One to\l"
	.string "keep and one to lick.$"

PinestampTown_House1_EventScript_Npc1_Text_3:
# 19 "data/maps/PinestampTown_House1/scripts.pory"
	.string "If you find a letter, can I have the\n"
	.string "corner? Just the corner.$"

PinestampTown_House1_EventScript_Npc1_Text_4:
# 25 "data/maps/PinestampTown_House1/scripts.pory"
	.string "Bye! Don't bend anything!$"

PinestampTown_House1_EventScript_StampBook_Text_0:
# 34 "data/maps/PinestampTown_House1/scripts.pory"
	.string "Let's see… Stamps so far:\n"
	.string "{STR_VAR_1}\n"
	.string "The next prize is at {STR_VAR_2}!$"

PinestampTown_House1_EventScript_StampBook_Text_1:
# 39 "data/maps/PinestampTown_House1/scripts.pory"
	.string "Wow, {STR_VAR_2} stamps! That's a\n"
	.string "prize! I looked after it really\l"
	.string "carefully.$"

PinestampTown_House1_EventScript_StampBook_Text_2:
# 42 "data/maps/PinestampTown_House1/scripts.pory"
	.string "Your Bag's full! I'll keep it under my\n"
	.string "pillow.$"

PinestampTown_House1_EventScript_StampBook_Text_3:
# 47 "data/maps/PinestampTown_House1/scripts.pory"
	.string "That's the whole book! I'm going to look\n"
	.string "at it for ever. Here's a new one, so you\l"
	.string "can start again.$"
