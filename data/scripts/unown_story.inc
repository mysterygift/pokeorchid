UnownStory_EventScript_Call::
# 14 "data/scripts/unown_story.pory"
	lockall
# 15 "data/scripts/unown_story.pory"
	delay 30
# 16 "data/scripts/unown_story.pory"
	playse SE_POKENAV_CALL
# 17 "data/scripts/unown_story.pory"
	waitse
# 18 "data/scripts/unown_story.pory"
	pokenavcall UnownStory_Text_Call
# 19 "data/scripts/unown_story.pory"
	waitmessage
# 20 "data/scripts/unown_story.pory"
	closemessage
# 21 "data/scripts/unown_story.pory"
	playse SE_PIN
# 22 "data/scripts/unown_story.pory"
	msgbox UnownStory_EventScript_Call_Text_0
# 23 "data/scripts/unown_story.pory"
	setflag FLAG_UNOWN_CALL
# 24 "data/scripts/unown_story.pory"
	releaseall
	end


UnownStory_EventScript_CafeCynthia::
# 35 "data/scripts/unown_story.pory"
	msgbox UnownStory_EventScript_CafeCynthia_Text_0
# 36 "data/scripts/unown_story.pory"
	msgbox UnownStory_EventScript_CafeCynthia_Text_1
# 37 "data/scripts/unown_story.pory"
	msgbox UnownStory_EventScript_CafeCynthia_Text_2
# 38 "data/scripts/unown_story.pory"
	closemessage
# 39 "data/scripts/unown_story.pory"
	setflag FLAG_UNOWN_CYNTHIA_JOINED
# 40 "data/scripts/unown_story.pory"
	fadescreenswapbuffers FADE_TO_BLACK
# 41 "data/scripts/unown_story.pory"
	removeobject VAR_LAST_TALKED
# 42 "data/scripts/unown_story.pory"
	setflag FLAG_HIDE_CHANGU_CAFE_CYNTHIA
# 43 "data/scripts/unown_story.pory"
	playse SE_EXIT
# 44 "data/scripts/unown_story.pory"
	delay 30
# 45 "data/scripts/unown_story.pory"
	fadescreenswapbuffers FADE_FROM_BLACK
# 46 "data/scripts/unown_story.pory"
	release
	end


UnownStory_EventScript_RuinsTransition::
# 54 "data/scripts/unown_story.pory"
	goto_if_unset FLAG_UNOWN_CALL, UnownStory_EventScript_RuinsTransition_2
UnownStory_EventScript_RuinsTransition_1:
# 57 "data/scripts/unown_story.pory"
	special Tanoby_CountAwake
# 58 "data/scripts/unown_story.pory"
	goto_if_unset FLAG_UNOWN_CYNTHIA_JOINED, UnownStory_EventScript_RuinsTransition_5
# 58 "data/scripts/unown_story.pory"
	goto_if_set FLAG_RECEIVED_ALPH_KEY, UnownStory_EventScript_RuinsTransition_5
# 58 "data/scripts/unown_story.pory"
	compare VAR_RESULT, 0
	goto_if_ne UnownStory_EventScript_RuinsTransition_5
UnownStory_EventScript_RuinsTransition_4:
	return

UnownStory_EventScript_RuinsTransition_2:
# 55 "data/scripts/unown_story.pory"
	setflag FLAG_TEMP_12
	goto UnownStory_EventScript_RuinsTransition_1

UnownStory_EventScript_RuinsTransition_5:
# 59 "data/scripts/unown_story.pory"
	setflag FLAG_TEMP_13
	goto UnownStory_EventScript_RuinsTransition_4


UnownStory_EventScript_Researcher::
# 65 "data/scripts/unown_story.pory"
	lock
# 66 "data/scripts/unown_story.pory"
	faceplayer
# 67 "data/scripts/unown_story.pory"
	goto_if_set FLAG_RECEIVED_ALPH_KEY, UnownStory_EventScript_Researcher_2
# 69 "data/scripts/unown_story.pory"
	goto_if_set FLAG_UNOWN_CYNTHIA_JOINED, UnownStory_EventScript_Researcher_3
# 72 "data/scripts/unown_story.pory"
	msgbox UnownStory_EventScript_Researcher_Text_2
UnownStory_EventScript_Researcher_1:
# 74 "data/scripts/unown_story.pory"
	release
	return

UnownStory_EventScript_Researcher_2:
# 68 "data/scripts/unown_story.pory"
	msgbox UnownStory_EventScript_Researcher_Text_0
	goto UnownStory_EventScript_Researcher_1

UnownStory_EventScript_Researcher_3:
# 70 "data/scripts/unown_story.pory"
	msgbox UnownStory_EventScript_Researcher_Text_1
	goto UnownStory_EventScript_Researcher_1


UnownStory_EventScript_RuinsCynthia::
# 78 "data/scripts/unown_story.pory"
	lock
# 79 "data/scripts/unown_story.pory"
	faceplayer
# 80 "data/scripts/unown_story.pory"
	msgbox UnownStory_EventScript_RuinsCynthia_Text_0
# 81 "data/scripts/unown_story.pory"
	release
	return


UnownStory_EventScript_ChamberTransition::
# 88 "data/scripts/unown_story.pory"
	goto_if_unset FLAG_UNOWN_CYNTHIA_JOINED, UnownStory_EventScript_ChamberTransition_2
# 88 "data/scripts/unown_story.pory"
	goto_if_set FLAG_RECEIVED_ALPH_KEY, UnownStory_EventScript_ChamberTransition_2
UnownStory_EventScript_ChamberTransition_1:
	return

UnownStory_EventScript_ChamberTransition_2:
# 89 "data/scripts/unown_story.pory"
	setflag FLAG_TEMP_12
	goto UnownStory_EventScript_ChamberTransition_1


UnownStory_EventScript_ChamberResume::
# 96 "data/scripts/unown_story.pory"
	special Tanoby_CheckWake
# 97 "data/scripts/unown_story.pory"
	compare VAR_RESULT, TRUE
	goto_if_eq UnownStory_EventScript_ChamberResume_2
UnownStory_EventScript_ChamberResume_1:
	return

UnownStory_EventScript_ChamberResume_2:
# 98 "data/scripts/unown_story.pory"
	setvar VAR_TEMP_1, 1
	goto UnownStory_EventScript_ChamberResume_1


UnownStory_EventScript_Wake::
# 105 "data/scripts/unown_story.pory"
	lockall
# 106 "data/scripts/unown_story.pory"
	setvar VAR_TEMP_1, 0
# 107 "data/scripts/unown_story.pory"
	delay 16
# 108 "data/scripts/unown_story.pory"
	playmoncry SPECIES_UNOWN, CRY_MODE_NORMAL
# 109 "data/scripts/unown_story.pory"
	waitmoncry
# 110 "data/scripts/unown_story.pory"
	special Tanoby_SetAwake
# 111 "data/scripts/unown_story.pory"
	fadescreenswapbuffers FADE_TO_WHITE
# 112 "data/scripts/unown_story.pory"
	special Tanoby_DrawChamber
# 113 "data/scripts/unown_story.pory"
	special DrawWholeMapView
# 114 "data/scripts/unown_story.pory"
	fadescreenswapbuffers FADE_FROM_WHITE
# 115 "data/scripts/unown_story.pory"
	playse SE_M_DETECT
# 116 "data/scripts/unown_story.pory"
	waitse
# 117 "data/scripts/unown_story.pory"
	msgbox UnownStory_EventScript_Wake_Text_0
# 118 "data/scripts/unown_story.pory"
	applymovement VAR_0x8004, Common_Movement_FacePlayer
# 119 "data/scripts/unown_story.pory"
	waitmovement 0
# 120 "data/scripts/unown_story.pory"
	special Tanoby_CountAwake
# 121 "data/scripts/unown_story.pory"
	switch VAR_RESULT
# 122 "data/scripts/unown_story.pory"
	case 1, UnownStory_EventScript_Wake_3
# 123 "data/scripts/unown_story.pory"
	case 2, UnownStory_EventScript_Wake_4
# 124 "data/scripts/unown_story.pory"
	case 3, UnownStory_EventScript_Wake_5
# 125 "data/scripts/unown_story.pory"
	case 4, UnownStory_EventScript_Wake_6
# 126 "data/scripts/unown_story.pory"
	case 5, UnownStory_EventScript_Wake_7
# 127 "data/scripts/unown_story.pory"
	case 6, UnownStory_EventScript_Wake_8
# 129 "data/scripts/unown_story.pory"
	compare VAR_0x8006, TRUE
	goto_if_eq UnownStory_EventScript_Wake_10
# 132 "data/scripts/unown_story.pory"
	msgbox UnownStory_Text_Talk7
UnownStory_EventScript_Wake_1:
# 135 "data/scripts/unown_story.pory"
	releaseall
	end

UnownStory_EventScript_Wake_3:
# 122 "data/scripts/unown_story.pory"
	msgbox UnownStory_Text_Talk1
	goto UnownStory_EventScript_Wake_1

UnownStory_EventScript_Wake_4:
# 123 "data/scripts/unown_story.pory"
	msgbox UnownStory_Text_Talk2
	goto UnownStory_EventScript_Wake_1

UnownStory_EventScript_Wake_5:
# 124 "data/scripts/unown_story.pory"
	msgbox UnownStory_Text_Talk3
	goto UnownStory_EventScript_Wake_1

UnownStory_EventScript_Wake_6:
# 125 "data/scripts/unown_story.pory"
	msgbox UnownStory_Text_Talk4
	goto UnownStory_EventScript_Wake_1

UnownStory_EventScript_Wake_7:
# 126 "data/scripts/unown_story.pory"
	msgbox UnownStory_Text_Talk5
	goto UnownStory_EventScript_Wake_1

UnownStory_EventScript_Wake_8:
# 127 "data/scripts/unown_story.pory"
	msgbox UnownStory_Text_Talk6
	goto UnownStory_EventScript_Wake_1

UnownStory_EventScript_Wake_10:
# 130 "data/scripts/unown_story.pory"
	msgbox UnownStory_Text_Talk7Here
	goto UnownStory_EventScript_Wake_1


UnownStory_EventScript_ChamberCynthia::
# 173 "data/scripts/unown_story.pory"
	lock
# 174 "data/scripts/unown_story.pory"
	faceplayer
# 175 "data/scripts/unown_story.pory"
	special Tanoby_CountAwake
# 176 "data/scripts/unown_story.pory"
	compare VAR_RESULT, 7
	goto_if_eq UnownStory_EventScript_ChamberCynthia_2
# 178 "data/scripts/unown_story.pory"
	compare VAR_0x8005, TRUE
	goto_if_eq UnownStory_EventScript_ChamberCynthia_3
# 181 "data/scripts/unown_story.pory"
	special Tanoby_ChamberLetters
# 182 "data/scripts/unown_story.pory"
	compare VAR_RESULT, 0
	goto_if_eq UnownStory_EventScript_ChamberCynthia_7
# 185 "data/scripts/unown_story.pory"
	msgbox UnownStory_EventScript_ChamberCynthia_Text_3
UnownStory_EventScript_ChamberCynthia_1:
# 188 "data/scripts/unown_story.pory"
	release
	return

UnownStory_EventScript_ChamberCynthia_2:
# 177 "data/scripts/unown_story.pory"
	msgbox UnownStory_EventScript_ChamberCynthia_Text_0
	goto UnownStory_EventScript_ChamberCynthia_1

UnownStory_EventScript_ChamberCynthia_3:
# 179 "data/scripts/unown_story.pory"
	msgbox UnownStory_EventScript_ChamberCynthia_Text_1
	goto UnownStory_EventScript_ChamberCynthia_1

UnownStory_EventScript_ChamberCynthia_7:
# 183 "data/scripts/unown_story.pory"
	msgbox UnownStory_EventScript_ChamberCynthia_Text_2
	goto UnownStory_EventScript_ChamberCynthia_1


UnownStory_EventScript_Call_Text_0:
# 22 "data/scripts/unown_story.pory"
	.string "…The line went dead.$"

UnownStory_EventScript_CafeCynthia_Text_0:
# 35 "data/scripts/unown_story.pory"
	.string "Oh, {PLAYER}. Sorry, I was miles away.\n"
	.string "It's a book about the old ruins out in\l"
	.string "the Sevii Islands.$"

UnownStory_EventScript_CafeCynthia_Text_1:
# 36 "data/scripts/unown_story.pory"
	.string "You told Cynthia about the call from\n"
	.string "Seven Island.\p"
	.string "…\p"
	.string "Cynthia put her book down.$"

UnownStory_EventScript_CafeCynthia_Text_2:
# 37 "data/scripts/unown_story.pory"
	.string "The Unown? All of them, at once?\p"
	.string "Unown don't do anything all at once. Not\n"
	.string "unless something is calling them.\p"
	.string "I'll meet you at Tanoby Ruins. I'd like\n"
	.string "to see this with my own eyes.$"

UnownStory_EventScript_Researcher_Text_0:
# 68 "data/scripts/unown_story.pory"
	.string "The readings dropped to nothing, all at\n"
	.string "once. Not a flicker since.\p"
	.string "The Unown are still in there, mind. They\n"
	.string "just seem… settled.$"

UnownStory_EventScript_Researcher_Text_1:
# 70 "data/scripts/unown_story.pory"
	.string "The readings jump every time somebody\n"
	.string "catches an Unown in there. I wish I knew\l"
	.string "what they were measuring.$"

UnownStory_EventScript_Researcher_Text_2:
# 72 "data/scripts/unown_story.pory"
	.string "You got our call? Sorry it cut out. The\n"
	.string "Unown went past the aerial, and every\l"
	.string "set we had went dead.\p"
	.string "We're no good with Unown. We study the\n"
	.string "stone.$"

UnownStory_EventScript_RuinsCynthia_Text_0:
# 80 "data/scripts/unown_story.pory"
	.string "Cynthia: Seven chambers in a row, and\n"
	.string "the story runs east to west. Edna told\l"
	.string "me.\p"
	.string "The Unown in each one are different. I'd\n"
	.string "start by catching a few, and see what\l"
	.string "the walls make of it.$"

UnownStory_EventScript_Wake_Text_0:
# 117 "data/scripts/unown_story.pory"
	.string "Every niche in the back wall is alight.\n"
	.string "Tablets have come up out of the stone,\l"
	.string "one for each of the Unown that live in\l"
	.string "here.$"

UnownStory_EventScript_ChamberCynthia_Text_0:
# 177 "data/scripts/unown_story.pory"
	.string "Cynthia: The last chamber, at the west\n"
	.string "end. Whatever's waiting, it's waiting for\l"
	.string "us.$"

UnownStory_EventScript_ChamberCynthia_Text_1:
# 179 "data/scripts/unown_story.pory"
	.string "Cynthia: This one's awake. I'd like to\n"
	.string "stay and copy out the tablets, but the\l"
	.string "others are waiting.$"

UnownStory_EventScript_ChamberCynthia_Text_2:
# 183 "data/scripts/unown_story.pory"
	.string "Cynthia: The niches are dark. The Unown\n"
	.string "in here are the ones to ask.$"

UnownStory_EventScript_ChamberCynthia_Text_3:
# 185 "data/scripts/unown_story.pory"
	.string "Cynthia: Some of the niches are lit now.\n"
	.string "Each kind of Unown in this room has a\l"
	.string "light of its own, I think.$"

UnownStory_Text_Call::
# 28 "data/scripts/unown_story.pory"
	.string "…Hello? Is this {PLAYER}? This\n"
	.string "is the research team at Tanoby\l"
	.string "Ruins, on Seven Island!\p"
	.string "Something's wrong with the\n"
	.string "Unown. They're all moving at\l"
	.string "once, and our energy readings\l"
	.string "are off the charts.\p"
	.string "We need somebody who knows\n"
	.string "Unown. Somebody said Sinnoh's\l"
	.string "Champion is in Tosa. Could you…\l"
	.string "… …kshhh…$"

UnownStory_Text_Talk1::
# 139 "data/scripts/unown_story.pory"
	.string "Cynthia: …There. Did you see it? The\n"
	.string "whole room took a breath.\p"
	.string "In Johto there's a ruin called Alph, with\n"
	.string "walls covered in these shapes. People\l"
	.string "spent a hundred years reading them as\l"
	.string "words.\p"
	.string "I spent a summer there once, copying\n"
	.string "them out by torchlight. I never did work\l"
	.string "out who they were written for.$"

UnownStory_Text_Talk2::
# 143 "data/scripts/unown_story.pory"
	.string "Cynthia: Solaceon, in Sinnoh, has a ruin\n"
	.string "under a quiet little town. I got lost in\l"
	.string "it for a whole afternoon when I was\l"
	.string "small.\p"
	.string "Every room had Unown in it, and every\n"
	.string "room had different ones. I thought\l"
	.string "they were following me. Now I think they\l"
	.string "were showing me round.$"

UnownStory_Text_Talk3::
# 147 "data/scripts/unown_story.pory"
	.string "Cynthia: There's an old story from\n"
	.string "Johto. A lonely child, and the Unown\l"
	.string "taking what she wished for and making\l"
	.string "it real. Crystal walls, and a whole house\l"
	.string "to wait in.\p"
	.string "It wasn't a kind gift. Wishes aren't\n"
	.string "always.\p"
	.string "I used to think it was only a story.\n"
	.string "Rooms like this one make me less sure.$"

UnownStory_Text_Talk4::
# 151 "data/scripts/unown_story.pory"
	.string "Cynthia: My grandmother lives in\n"
	.string "Celestic Town. She says the Unown are\l"
	.string "older than writing, and people learned\l"
	.string "their letters by copying them, not the\l"
	.string "other way round.\p"
	.string "I've spent half my life trying to prove\n"
	.string "her wrong. I haven't managed it yet.$"

UnownStory_Text_Talk5::
# 155 "data/scripts/unown_story.pory"
	.string "Cynthia: You get used to the quiet in\n"
	.string "places like this. Then, after a few\l"
	.string "years, you notice that it isn't quiet at\l"
	.string "all.\p"
	.string "Listen. They're humming. All seven\n"
	.string "rooms, I think, a little out of step.$"

UnownStory_Text_Talk6::
# 159 "data/scripts/unown_story.pory"
	.string "Cynthia: Sinnoh's oldest story is about\n"
	.string "the one who was there before\l"
	.string "everything else. It shaped the world,\l"
	.string "and then it went to sleep.\p"
	.string "Wherever that story is carved, there\n"
	.string "are Unown nearby. I've never once found\l"
	.string "it without them.\p"
	.string "One chamber to go.$"

UnownStory_Text_Talk7::
# 163 "data/scripts/unown_story.pory"
	.string "Cynthia: That's all seven. Feel that?\n"
	.string "It's coming from the west end, from the\l"
	.string "last chamber.\p"
	.string "Something down there has opened.$"

UnownStory_Text_Talk7Here::
# 167 "data/scripts/unown_story.pory"
	.string "Cynthia: That's all seven. And look,\n"
	.string "{PLAYER}. The middle slab. It's gone\l"
	.string "down into the floor.\p"
	.string "There are steps under it.$"
