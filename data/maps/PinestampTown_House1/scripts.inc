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
	call PinestampAllotments_EventScript_TycoonTalk
# 17 "data/maps/PinestampTown_House1/scripts.pory"
	call PinestampTown_House1_EventScript_FakeStamp
# 18 "data/maps/PinestampTown_House1/scripts.pory"
	switch VAR_0x8009
# 19 "data/maps/PinestampTown_House1/scripts.pory"
	case 0, PinestampTown_House1_EventScript_Npc1_6
# 20 "data/maps/PinestampTown_House1/scripts.pory"
	case 1, PinestampTown_House1_EventScript_Npc1_7
# 21 "data/maps/PinestampTown_House1/scripts.pory"
	message PinestampTown_House1_EventScript_Npc1_Text_3
PinestampTown_House1_EventScript_Npc1_4:
# 23 "data/maps/PinestampTown_House1/scripts.pory"
	call PinestampAllotments_EventScript_Neighbour
# 24 "data/maps/PinestampTown_House1/scripts.pory"
	compare VAR_RESULT, ALLOTMENT_TALK_STAMPS
	goto_if_eq PinestampTown_House1_EventScript_Npc1_10
PinestampTown_House1_EventScript_Npc1_9:
# 27 "data/maps/PinestampTown_House1/scripts.pory"
	msgbox PinestampTown_House1_EventScript_Npc1_Text_4
# 28 "data/maps/PinestampTown_House1/scripts.pory"
	release
	end

PinestampTown_House1_EventScript_Npc1_2:
# 8 "data/maps/PinestampTown_House1/scripts.pory"
	msgbox PinestampTown_House1_EventScript_Npc1_Text_0
# 9 "data/maps/PinestampTown_House1/scripts.pory"
	release
	end

PinestampTown_House1_EventScript_Npc1_6:
# 19 "data/maps/PinestampTown_House1/scripts.pory"
	message PinestampTown_House1_EventScript_Npc1_Text_1
	goto PinestampTown_House1_EventScript_Npc1_4

PinestampTown_House1_EventScript_Npc1_7:
# 20 "data/maps/PinestampTown_House1/scripts.pory"
	message PinestampTown_House1_EventScript_Npc1_Text_2
	goto PinestampTown_House1_EventScript_Npc1_4

PinestampTown_House1_EventScript_Npc1_10:
# 25 "data/maps/PinestampTown_House1/scripts.pory"
	call PinestampTown_House1_EventScript_StampBook
	goto PinestampTown_House1_EventScript_Npc1_9


PinestampTown_House1_EventScript_FakeStamp:
# 34 "data/maps/PinestampTown_House1/scripts.pory"
	callnative Allotment_CheckNextStep
# 35 "data/maps/PinestampTown_House1/scripts.pory"
	compare VAR_RESULT, ALLOTMENT_STEP_FIND_OUT
	goto_if_ne PinestampTown_House1_EventScript_FakeStamp_2
# 38 "data/maps/PinestampTown_House1/scripts.pory"
	callnative Allotment_GetTycoon
# 39 "data/maps/PinestampTown_House1/scripts.pory"
	compare VAR_0x8005, ALLOTMENT_CONTRACT_SIGNED
	goto_if_eq PinestampTown_House1_EventScript_FakeStamp_5
# 42 "data/maps/PinestampTown_House1/scripts.pory"
	msgbox PinestampTown_House1_EventScript_FakeStamp_Text_0
# 43 "data/maps/PinestampTown_House1/scripts.pory"
	msgbox PinestampTown_House1_EventScript_FakeStamp_Text_1
# 44 "data/maps/PinestampTown_House1/scripts.pory"
	setvar VAR_0x8005, ALLOTMENT_EVIDENCE_TOLD
# 45 "data/maps/PinestampTown_House1/scripts.pory"
	callnative Allotment_FindEvidence
	return

PinestampTown_House1_EventScript_FakeStamp_2:
	return

PinestampTown_House1_EventScript_FakeStamp_5:
	return


PinestampTown_House1_EventScript_StampBook:
# 51 "data/maps/PinestampTown_House1/scripts.pory"
	callnative Allotment_CheckStamps
# 52 "data/maps/PinestampTown_House1/scripts.pory"
	compare VAR_RESULT, ITEM_NONE
	goto_if_eq PinestampTown_House1_EventScript_StampBook_2
PinestampTown_House1_EventScript_StampBook_5:
# 56 "data/maps/PinestampTown_House1/scripts.pory"
	compare VAR_RESULT, ITEM_NONE
	goto_if_ne PinestampTown_House1_EventScript_StampBook_6
	return

PinestampTown_House1_EventScript_StampBook_2:
# 53 "data/maps/PinestampTown_House1/scripts.pory"
	msgbox PinestampTown_House1_EventScript_StampBook_Text_0
	return

PinestampTown_House1_EventScript_StampBook_6:
# 57 "data/maps/PinestampTown_House1/scripts.pory"
	copyvar VAR_0x8005, VAR_RESULT
# 58 "data/maps/PinestampTown_House1/scripts.pory"
	msgbox PinestampTown_House1_EventScript_StampBook_Text_1
# 59 "data/maps/PinestampTown_House1/scripts.pory"
	giveitem VAR_0x8005
# 60 "data/maps/PinestampTown_House1/scripts.pory"
	compare VAR_RESULT, FALSE
	goto_if_eq PinestampTown_House1_EventScript_StampBook_9
# 64 "data/maps/PinestampTown_House1/scripts.pory"
	callnative Allotment_TookStampPrize
# 65 "data/maps/PinestampTown_House1/scripts.pory"
	compare VAR_RESULT, TRUE
	goto_if_eq PinestampTown_House1_EventScript_StampBook_12
PinestampTown_House1_EventScript_StampBook_11:
# 68 "data/maps/PinestampTown_House1/scripts.pory"
	callnative Allotment_CheckStamps
	goto PinestampTown_House1_EventScript_StampBook_5

PinestampTown_House1_EventScript_StampBook_9:
# 61 "data/maps/PinestampTown_House1/scripts.pory"
	msgbox PinestampTown_House1_EventScript_StampBook_Text_2
	return

PinestampTown_House1_EventScript_StampBook_12:
# 66 "data/maps/PinestampTown_House1/scripts.pory"
	msgbox PinestampTown_House1_EventScript_StampBook_Text_3
	goto PinestampTown_House1_EventScript_StampBook_11


PinestampTown_House1_EventScript_Npc1_Text_0:
# 8 "data/maps/PinestampTown_House1/scripts.pory"
	.string "I collect stamps! Well… stamp. I've got\n"
	.string "one.$"

PinestampTown_House1_EventScript_Npc1_Text_1:
# 19 "data/maps/PinestampTown_House1/scripts.pory"
	.string "I collect stamps! I've got one, and I\n"
	.string "know everything about it.$"

PinestampTown_House1_EventScript_Npc1_Text_2:
# 20 "data/maps/PinestampTown_House1/scripts.pory"
	.string "Do you think they'd ever make a\n"
	.string "strawberry stamp? I'd want two. One to\l"
	.string "keep and one to lick.$"

PinestampTown_House1_EventScript_Npc1_Text_3:
# 21 "data/maps/PinestampTown_House1/scripts.pory"
	.string "If you find a letter, can I have the\n"
	.string "corner? Just the corner.$"

PinestampTown_House1_EventScript_Npc1_Text_4:
# 27 "data/maps/PinestampTown_House1/scripts.pory"
	.string "Bye! Don't bend anything!$"

PinestampTown_House1_EventScript_FakeStamp_Text_0:
# 42 "data/maps/PinestampTown_House1/scripts.pory"
	.string "I've got to show you something! It's\n"
	.string "the stamps on that tycoon's crates.\l"
	.string "“Grown in Pinestamp.”\p"
	.string "A real stamp's always a bit wobbly,\n"
	.string "because somebody's hand did it. These\l"
	.string "are all exactly the same. They're\l"
	.string "printed!$"

PinestampTown_House1_EventScript_FakeStamp_Text_1:
# 43 "data/maps/PinestampTown_House1/scripts.pory"
	.string "So I peeled one off, and there was\n"
	.string "another label underneath! It had an\l"
	.string "aeroplane on it, and it said “Changu\l"
	.string "Airport”.\p"
	.string "Somebody ought to look at the crates\n"
	.string "by the trucks there. I would, but I'm\l"
	.string "not allowed past the pine trees.$"

PinestampTown_House1_EventScript_StampBook_Text_0:
# 53 "data/maps/PinestampTown_House1/scripts.pory"
	.string "Let's see… Stamps so far:\n"
	.string "{STR_VAR_1}\n"
	.string "The next prize is at {STR_VAR_2}!$"

PinestampTown_House1_EventScript_StampBook_Text_1:
# 58 "data/maps/PinestampTown_House1/scripts.pory"
	.string "Wow, {STR_VAR_2} stamps! That's a\n"
	.string "prize! I looked after it really\l"
	.string "carefully.$"

PinestampTown_House1_EventScript_StampBook_Text_2:
# 61 "data/maps/PinestampTown_House1/scripts.pory"
	.string "Your Bag's full! I'll keep it under my\n"
	.string "pillow.$"

PinestampTown_House1_EventScript_StampBook_Text_3:
# 66 "data/maps/PinestampTown_House1/scripts.pory"
	.string "That's the whole book! I'm going to look\n"
	.string "at it for ever. Here's a new one, so you\l"
	.string "can start again.$"
