ThreeIsland_MapScripts::
# 2 "data/maps/ThreeIsland/scripts.pory"
	map_script MAP_SCRIPT_ON_TRANSITION, ThreeIsland_MapScripts_MAP_SCRIPT_ON_TRANSITION
	.byte 0

ThreeIsland_MapScripts_MAP_SCRIPT_ON_TRANSITION:
# 3 "data/maps/ThreeIsland/scripts.pory"
	setflag FLAG_VISITED_THREE_ISLAND
# 4 "data/maps/ThreeIsland/scripts.pory"
	setflag FLAG_TEMP_12
# 5 "data/maps/ThreeIsland/scripts.pory"
	goto_if_unset FLAG_SEVII_LEAGUE_SIGNED, ThreeIsland_MapScripts_MAP_SCRIPT_ON_TRANSITION_1
# 5 "data/maps/ThreeIsland/scripts.pory"
	compare VAR_SEVII_THREE, SEVII_THREE_GYM_OPEN
	goto_if_ge ThreeIsland_MapScripts_MAP_SCRIPT_ON_TRANSITION_1
	return

ThreeIsland_MapScripts_MAP_SCRIPT_ON_TRANSITION_1:
# 6 "data/maps/ThreeIsland/scripts.pory"
	setflag FLAG_TEMP_11
	return


ThreeIsland_EventScript_AntiBiker1::
# 14 "data/maps/ThreeIsland/scripts.pory"
	lock
# 15 "data/maps/ThreeIsland/scripts.pory"
	faceplayer
# 16 "data/maps/ThreeIsland/scripts.pory"
	goto_if_unset FLAG_SEVII_LEAGUE_SIGNED, ThreeIsland_EventScript_AntiBiker1_2
# 18 "data/maps/ThreeIsland/scripts.pory"
	compare VAR_SEVII_THREE, SEVII_THREE_GYM_OPEN
	goto_if_lt ThreeIsland_EventScript_AntiBiker1_3
# 21 "data/maps/ThreeIsland/scripts.pory"
	goto_if_unset FLAG_SEVII_THREE_THANKS, ThreeIsland_EventScript_AntiBiker1_4
# 28 "data/maps/ThreeIsland/scripts.pory"
	msgbox ThreeIsland_EventScript_AntiBiker1_Text_3
ThreeIsland_EventScript_AntiBiker1_1:
# 30 "data/maps/ThreeIsland/scripts.pory"
	release
	end

ThreeIsland_EventScript_AntiBiker1_2:
# 17 "data/maps/ThreeIsland/scripts.pory"
	msgbox ThreeIsland_EventScript_AntiBiker1_Text_0
	goto ThreeIsland_EventScript_AntiBiker1_1

ThreeIsland_EventScript_AntiBiker1_3:
# 19 "data/maps/ThreeIsland/scripts.pory"
	setvar VAR_SEVII_THREE, SEVII_THREE_ASKED
# 20 "data/maps/ThreeIsland/scripts.pory"
	msgbox ThreeIsland_EventScript_AntiBiker1_Text_1
	goto ThreeIsland_EventScript_AntiBiker1_1

ThreeIsland_EventScript_AntiBiker1_4:
# 22 "data/maps/ThreeIsland/scripts.pory"
	msgbox ThreeIsland_EventScript_AntiBiker1_Text_2
# 23 "data/maps/ThreeIsland/scripts.pory"
	giveitem ITEM_POISON_BARB
# 24 "data/maps/ThreeIsland/scripts.pory"
	compare VAR_RESULT, TRUE
	goto_if_eq ThreeIsland_EventScript_AntiBiker1_9
	goto ThreeIsland_EventScript_AntiBiker1_1

ThreeIsland_EventScript_AntiBiker1_9:
# 25 "data/maps/ThreeIsland/scripts.pory"
	setflag FLAG_SEVII_THREE_THANKS
	goto ThreeIsland_EventScript_AntiBiker1_1


ThreeIsland_EventScript_AntiBiker2::
# 35 "data/maps/ThreeIsland/scripts.pory"
	lock
# 36 "data/maps/ThreeIsland/scripts.pory"
	faceplayer
# 37 "data/maps/ThreeIsland/scripts.pory"
	goto_if_set FLAG_SEVII_LEAGUE_SIGNED, ThreeIsland_EventScript_AntiBiker2_6
ThreeIsland_EventScript_AntiBiker2_5:
# 40 "data/maps/ThreeIsland/scripts.pory"
	goto_if_set FLAG_SEVII_BADGE03_GET, ThreeIsland_EventScript_AntiBiker2_3
# 43 "data/maps/ThreeIsland/scripts.pory"
	msgbox ThreeIsland_EventScript_AntiBiker2_Text_2
ThreeIsland_EventScript_AntiBiker2_1:
# 45 "data/maps/ThreeIsland/scripts.pory"
	release
	end

ThreeIsland_EventScript_AntiBiker2_2:
# 38 "data/maps/ThreeIsland/scripts.pory"
	setvar VAR_SEVII_THREE, SEVII_THREE_ASKED
# 39 "data/maps/ThreeIsland/scripts.pory"
	msgbox ThreeIsland_EventScript_AntiBiker2_Text_0
	goto ThreeIsland_EventScript_AntiBiker2_1

ThreeIsland_EventScript_AntiBiker2_3:
# 41 "data/maps/ThreeIsland/scripts.pory"
	msgbox ThreeIsland_EventScript_AntiBiker2_Text_1
	goto ThreeIsland_EventScript_AntiBiker2_1

ThreeIsland_EventScript_AntiBiker2_6:
# 37 "data/maps/ThreeIsland/scripts.pory"
	compare VAR_SEVII_THREE, SEVII_THREE_GYM_OPEN
	goto_if_lt ThreeIsland_EventScript_AntiBiker2_2
	goto ThreeIsland_EventScript_AntiBiker2_5


ThreeIsland_EventScript_BikerA::
# 50 "data/maps/ThreeIsland/scripts.pory"
	lock
# 51 "data/maps/ThreeIsland/scripts.pory"
	faceplayer
# 52 "data/maps/ThreeIsland/scripts.pory"
	msgbox ThreeIsland_EventScript_BikerA_Text_0
# 53 "data/maps/ThreeIsland/scripts.pory"
	call ThreeIsland_EventScript_IsItYou
# 54 "data/maps/ThreeIsland/scripts.pory"
	compare VAR_RESULT, YES
	goto_if_eq ThreeIsland_EventScript_BikerA_2
ThreeIsland_EventScript_BikerA_1:
# 57 "data/maps/ThreeIsland/scripts.pory"
	release
	end

ThreeIsland_EventScript_BikerA_2:
# 55 "data/maps/ThreeIsland/scripts.pory"
	msgbox ThreeIsland_EventScript_BikerA_Text_1
	goto ThreeIsland_EventScript_BikerA_1


ThreeIsland_EventScript_BikerB::
# 62 "data/maps/ThreeIsland/scripts.pory"
	lock
# 63 "data/maps/ThreeIsland/scripts.pory"
	faceplayer
# 64 "data/maps/ThreeIsland/scripts.pory"
	compare VAR_SEVII_THREE, SEVII_THREE_GYM_OPEN
	goto_if_ge ThreeIsland_EventScript_BikerB_2
# 69 "data/maps/ThreeIsland/scripts.pory"
	msgbox ThreeIsland_EventScript_BikerB_Text_1
# 70 "data/maps/ThreeIsland/scripts.pory"
	call ThreeIsland_EventScript_IsItYou
# 71 "data/maps/ThreeIsland/scripts.pory"
	compare VAR_RESULT, YES
	goto_if_eq ThreeIsland_EventScript_BikerB_5
ThreeIsland_EventScript_BikerB_4:
# 74 "data/maps/ThreeIsland/scripts.pory"
	release
	end

ThreeIsland_EventScript_BikerB_2:
# 65 "data/maps/ThreeIsland/scripts.pory"
	msgbox ThreeIsland_EventScript_BikerB_Text_0
# 66 "data/maps/ThreeIsland/scripts.pory"
	release
	end

ThreeIsland_EventScript_BikerB_5:
# 72 "data/maps/ThreeIsland/scripts.pory"
	msgbox ThreeIsland_EventScript_BikerB_Text_2
	goto ThreeIsland_EventScript_BikerB_4


ThreeIsland_EventScript_BikerC::
# 79 "data/maps/ThreeIsland/scripts.pory"
	lock
# 80 "data/maps/ThreeIsland/scripts.pory"
	faceplayer
# 81 "data/maps/ThreeIsland/scripts.pory"
	msgbox ThreeIsland_EventScript_BikerC_Text_0
# 82 "data/maps/ThreeIsland/scripts.pory"
	call ThreeIsland_EventScript_IsItYou
# 83 "data/maps/ThreeIsland/scripts.pory"
	compare VAR_RESULT, YES
	goto_if_eq ThreeIsland_EventScript_BikerC_2
ThreeIsland_EventScript_BikerC_1:
# 86 "data/maps/ThreeIsland/scripts.pory"
	release
	end

ThreeIsland_EventScript_BikerC_2:
# 84 "data/maps/ThreeIsland/scripts.pory"
	msgbox ThreeIsland_EventScript_BikerC_Text_1
	goto ThreeIsland_EventScript_BikerC_1


ThreeIsland_EventScript_BikerD::
# 91 "data/maps/ThreeIsland/scripts.pory"
	lock
# 92 "data/maps/ThreeIsland/scripts.pory"
	faceplayer
# 93 "data/maps/ThreeIsland/scripts.pory"
	compare VAR_SEVII_THREE, SEVII_THREE_GYM_OPEN
	goto_if_ge ThreeIsland_EventScript_BikerD_2
# 98 "data/maps/ThreeIsland/scripts.pory"
	msgbox ThreeIsland_EventScript_BikerD_Text_1
# 99 "data/maps/ThreeIsland/scripts.pory"
	call ThreeIsland_EventScript_IsItYou
# 100 "data/maps/ThreeIsland/scripts.pory"
	compare VAR_RESULT, YES
	goto_if_eq ThreeIsland_EventScript_BikerD_5
ThreeIsland_EventScript_BikerD_4:
# 103 "data/maps/ThreeIsland/scripts.pory"
	release
	end

ThreeIsland_EventScript_BikerD_2:
# 94 "data/maps/ThreeIsland/scripts.pory"
	msgbox ThreeIsland_EventScript_BikerD_Text_0
# 95 "data/maps/ThreeIsland/scripts.pory"
	release
	end

ThreeIsland_EventScript_BikerD_5:
# 101 "data/maps/ThreeIsland/scripts.pory"
	msgbox ThreeIsland_EventScript_BikerD_Text_2
	goto ThreeIsland_EventScript_BikerD_4


ThreeIsland_EventScript_BikerE::
# 108 "data/maps/ThreeIsland/scripts.pory"
	lock
# 109 "data/maps/ThreeIsland/scripts.pory"
	faceplayer
# 110 "data/maps/ThreeIsland/scripts.pory"
	msgbox ThreeIsland_EventScript_BikerE_Text_0
# 111 "data/maps/ThreeIsland/scripts.pory"
	call ThreeIsland_EventScript_IsItYou
# 112 "data/maps/ThreeIsland/scripts.pory"
	compare VAR_RESULT, YES
	goto_if_eq ThreeIsland_EventScript_BikerE_2
ThreeIsland_EventScript_BikerE_1:
# 115 "data/maps/ThreeIsland/scripts.pory"
	release
	end

ThreeIsland_EventScript_BikerE_2:
# 113 "data/maps/ThreeIsland/scripts.pory"
	msgbox ThreeIsland_EventScript_BikerE_Text_1
	goto ThreeIsland_EventScript_BikerE_1


ThreeIsland_EventScript_IsItYou::
# 121 "data/maps/ThreeIsland/scripts.pory"
	compare VAR_SEVII_THREE, SEVII_THREE_ASKED
	goto_if_eq ThreeIsland_EventScript_IsItYou_2
# 124 "data/maps/ThreeIsland/scripts.pory"
	setvar VAR_RESULT, NO
ThreeIsland_EventScript_IsItYou_1:
	return

ThreeIsland_EventScript_IsItYou_2:
# 122 "data/maps/ThreeIsland/scripts.pory"
	msgbox ThreeIsland_EventScript_IsItYou_Text_0, MSGBOX_YESNO
	goto ThreeIsland_EventScript_IsItYou_1


ThreeIsland_EventScript_Disguise::
# 130 "data/maps/ThreeIsland/scripts.pory"
	lock
# 131 "data/maps/ThreeIsland/scripts.pory"
	faceplayer
# 132 "data/maps/ThreeIsland/scripts.pory"
	msgbox ThreeIsland_EventScript_Disguise_Text_0
# 133 "data/maps/ThreeIsland/scripts.pory"
	call ThreeIsland_EventScript_IsItYou
# 134 "data/maps/ThreeIsland/scripts.pory"
	compare VAR_RESULT, NO
	goto_if_eq ThreeIsland_EventScript_Disguise_2
# 139 "data/maps/ThreeIsland/scripts.pory"
	msgbox ThreeIsland_EventScript_Disguise_Text_2
# 140 "data/maps/ThreeIsland/scripts.pory"
	closemessage
# 141 "data/maps/ThreeIsland/scripts.pory"
	playse SE_M_SAND_ATTACK
# 142 "data/maps/ThreeIsland/scripts.pory"
	fadescreenswapbuffers FADE_TO_WHITE
# 143 "data/maps/ThreeIsland/scripts.pory"
	removeobject LOCALID_THREE_ISLAND_DISGUISE
# 144 "data/maps/ThreeIsland/scripts.pory"
	clearflag FLAG_TEMP_12
# 145 "data/maps/ThreeIsland/scripts.pory"
	addobject LOCALID_THREE_ISLAND_JANINE
# 146 "data/maps/ThreeIsland/scripts.pory"
	delay 16
# 147 "data/maps/ThreeIsland/scripts.pory"
	fadescreenswapbuffers FADE_FROM_WHITE
# 148 "data/maps/ThreeIsland/scripts.pory"
	applymovement LOCALID_THREE_ISLAND_JANINE, Common_Movement_FacePlayer
# 149 "data/maps/ThreeIsland/scripts.pory"
	applymovement LOCALID_THREE_ISLAND_DINO, Common_Movement_ExclamationMark
# 150 "data/maps/ThreeIsland/scripts.pory"
	applymovement LOCALID_THREE_ISLAND_DENZ, Common_Movement_ExclamationMark
# 151 "data/maps/ThreeIsland/scripts.pory"
	waitmovement 0
# 152 "data/maps/ThreeIsland/scripts.pory"
	msgbox ThreeIsland_EventScript_Disguise_Text_3
# 153 "data/maps/ThreeIsland/scripts.pory"
	msgbox ThreeIsland_EventScript_Disguise_Text_4
# 154 "data/maps/ThreeIsland/scripts.pory"
	msgbox ThreeIsland_EventScript_Disguise_Text_5
# 155 "data/maps/ThreeIsland/scripts.pory"
	msgbox ThreeIsland_EventScript_Disguise_Text_6
# 156 "data/maps/ThreeIsland/scripts.pory"
	closemessage
# 157 "data/maps/ThreeIsland/scripts.pory"
	trainerbattle_no_intro TRAINER_DINO, ThreeIsland_Text_DinoDefeat
# 158 "data/maps/ThreeIsland/scripts.pory"
	applymovement LOCALID_THREE_ISLAND_DENZ, Common_Movement_FacePlayer
# 159 "data/maps/ThreeIsland/scripts.pory"
	waitmovement 0
# 160 "data/maps/ThreeIsland/scripts.pory"
	msgbox ThreeIsland_EventScript_Disguise_Text_7
# 161 "data/maps/ThreeIsland/scripts.pory"
	closemessage
# 162 "data/maps/ThreeIsland/scripts.pory"
	trainerbattle_no_intro TRAINER_DENZ, ThreeIsland_Text_DenzDefeat
# 163 "data/maps/ThreeIsland/scripts.pory"
	applymovement LOCALID_THREE_ISLAND_JANINE, ThreeIsland_Movement_JanineNods
# 164 "data/maps/ThreeIsland/scripts.pory"
	waitmovement 0
# 165 "data/maps/ThreeIsland/scripts.pory"
	msgbox ThreeIsland_EventScript_Disguise_Text_8
# 166 "data/maps/ThreeIsland/scripts.pory"
	msgbox ThreeIsland_EventScript_Disguise_Text_9
# 167 "data/maps/ThreeIsland/scripts.pory"
	msgbox ThreeIsland_EventScript_Disguise_Text_10
# 168 "data/maps/ThreeIsland/scripts.pory"
	msgbox ThreeIsland_EventScript_Disguise_Text_11
# 169 "data/maps/ThreeIsland/scripts.pory"
	msgbox ThreeIsland_EventScript_Disguise_Text_12
# 170 "data/maps/ThreeIsland/scripts.pory"
	msgbox ThreeIsland_EventScript_Disguise_Text_13
# 171 "data/maps/ThreeIsland/scripts.pory"
	applymovement LOCALID_THREE_ISLAND_JANINE, Common_Movement_FacePlayer
# 172 "data/maps/ThreeIsland/scripts.pory"
	waitmovement 0
# 173 "data/maps/ThreeIsland/scripts.pory"
	msgbox ThreeIsland_EventScript_Disguise_Text_14
# 174 "data/maps/ThreeIsland/scripts.pory"
	closemessage
# 175 "data/maps/ThreeIsland/scripts.pory"
	playse SE_M_JUMP_KICK
# 176 "data/maps/ThreeIsland/scripts.pory"
	applymovement LOCALID_THREE_ISLAND_JANINE, ThreeIsland_Movement_Leap
# 177 "data/maps/ThreeIsland/scripts.pory"
	waitmovement 0
# 178 "data/maps/ThreeIsland/scripts.pory"
	removeobject LOCALID_THREE_ISLAND_JANINE
# 179 "data/maps/ThreeIsland/scripts.pory"
	setflag FLAG_TEMP_11
# 180 "data/maps/ThreeIsland/scripts.pory"
	setflag FLAG_TEMP_12
# 181 "data/maps/ThreeIsland/scripts.pory"
	setvar VAR_SEVII_THREE, SEVII_THREE_GYM_OPEN
# 182 "data/maps/ThreeIsland/scripts.pory"
	release
	end

ThreeIsland_EventScript_Disguise_2:
# 135 "data/maps/ThreeIsland/scripts.pory"
	msgbox ThreeIsland_EventScript_Disguise_Text_1
# 136 "data/maps/ThreeIsland/scripts.pory"
	release
	end


ThreeIsland_EventScript_JanineOnRoad::
	end


# 198 "data/maps/ThreeIsland/scripts.pory"
ThreeIsland_Movement_JanineNods:
# 199 "data/maps/ThreeIsland/scripts.pory"
	walk_in_place_up
# 200 "data/maps/ThreeIsland/scripts.pory"
	delay_8
	step_end

# 203 "data/maps/ThreeIsland/scripts.pory"
ThreeIsland_Movement_Leap:
# 204 "data/maps/ThreeIsland/scripts.pory"
	jump_2_up
# 205 "data/maps/ThreeIsland/scripts.pory"
	set_invisible
	step_end

ThreeIsland_EventScript_GymNotice::
# 210 "data/maps/ThreeIsland/scripts.pory"
	lockall
# 211 "data/maps/ThreeIsland/scripts.pory"
	msgbox ThreeIsland_EventScript_GymNotice_Text_0
# 212 "data/maps/ThreeIsland/scripts.pory"
	goto_if_set FLAG_SEVII_LEAGUE_SIGNED, ThreeIsland_EventScript_GymNotice_2
ThreeIsland_EventScript_GymNotice_1:
# 215 "data/maps/ThreeIsland/scripts.pory"
	releaseall
	end

ThreeIsland_EventScript_GymNotice_2:
# 213 "data/maps/ThreeIsland/scripts.pory"
	setvar VAR_SEVII_THREE, SEVII_THREE_ASKED
	goto ThreeIsland_EventScript_GymNotice_1


ThreeIsland_EventScript_Woman::
# 220 "data/maps/ThreeIsland/scripts.pory"
	compare VAR_SEVII_THREE, SEVII_THREE_GYM_OPEN
	goto_if_ge ThreeIsland_EventScript_Woman_1
# 223 "data/maps/ThreeIsland/scripts.pory"
	msgbox ThreeIsland_EventScript_Woman_Text_1, MSGBOX_NPC
	return

ThreeIsland_EventScript_Woman_1:
# 221 "data/maps/ThreeIsland/scripts.pory"
	msgbox ThreeIsland_EventScript_Woman_Text_0, MSGBOX_NPC
	return


ThreeIsland_EventScript_LittleBoy::
# 228 "data/maps/ThreeIsland/scripts.pory"
	msgbox ThreeIsland_EventScript_LittleBoy_Text_0, MSGBOX_NPC
	return


ThreeIsland_EventScript_Doduo::
# 232 "data/maps/ThreeIsland/scripts.pory"
	lock
# 233 "data/maps/ThreeIsland/scripts.pory"
	faceplayer
# 234 "data/maps/ThreeIsland/scripts.pory"
	waitse
# 235 "data/maps/ThreeIsland/scripts.pory"
	playmoncry SPECIES_DODUO, CRY_MODE_NORMAL
# 236 "data/maps/ThreeIsland/scripts.pory"
	msgbox ThreeIsland_EventScript_Doduo_Text_0
# 237 "data/maps/ThreeIsland/scripts.pory"
	waitmoncry
# 238 "data/maps/ThreeIsland/scripts.pory"
	release
	return


ThreeIsland_EventScript_Biker6::
# 242 "data/maps/ThreeIsland/scripts.pory"
	msgbox ThreeIsland_EventScript_Biker6_Text_0, MSGBOX_NPC
	return


ThreeIsland_EventScript_IslandSign::
# 246 "data/maps/ThreeIsland/scripts.pory"
	msgbox ThreeIsland_EventScript_IslandSign_Text_0, MSGBOX_SIGN
	return


ThreeIsland_EventScript_AntiBiker1_Text_0:
# 17 "data/maps/ThreeIsland/scripts.pory"
	.string "We used to have a bit of trouble with\n"
	.string "that lot. Then Janine gave them all\l"
	.string "jobs. They mend the fences, they carry\l"
	.string "the shopping. One of them does my mum's\l"
	.string "garden!$"

ThreeIsland_EventScript_AntiBiker1_Text_1:
# 20 "data/maps/ThreeIsland/scripts.pory"
	.string "Are you here for the Gym? You won't find\n"
	.string "Janine in it. She's out here with the\l"
	.string "bikers.\p"
	.string "Some of them have been going out at\n"
	.string "night again, and she wants to know\l"
	.string "who's paying. So she's dressed up as one\l"
	.string "of them!\p"
	.string "There were five bikers in this road last\n"
	.string "week. Count them now.\p"
	.string "Which one's her? I honestly couldn't\n"
	.string "tell you. But she's never told a joke in\l"
	.string "her life, if that helps.$"

ThreeIsland_EventScript_AntiBiker1_Text_2:
# 22 "data/maps/ThreeIsland/scripts.pory"
	.string "You found her! I was standing right\n"
	.string "here and I still missed it.\p"
	.string "The whole street got a full night's\n"
	.string "sleep. No engines! We had a whip-round,\l"
	.string "and this is for you.$"

ThreeIsland_EventScript_AntiBiker1_Text_3:
# 28 "data/maps/ThreeIsland/scripts.pory"
	.string "It's so quiet at night now that I can\n"
	.string "hear the sea. I'd forgotten you could.$"

ThreeIsland_EventScript_AntiBiker2_Text_0:
# 39 "data/maps/ThreeIsland/scripts.pory"
	.string "Janine's out there somewhere, in a\n"
	.string "leather jacket. Have a chat with each\l"
	.string "of them. I bet you anything she says\l"
	.string "“good day”.$"

ThreeIsland_EventScript_AntiBiker2_Text_1:
# 41 "data/maps/ThreeIsland/scripts.pory"
	.string "You've got our Badge! Janine doesn't\n"
	.string "hand those out to just anyone. Well\l"
	.string "done!$"

ThreeIsland_EventScript_AntiBiker2_Text_2:
# 43 "data/maps/ThreeIsland/scripts.pory"
	.string "They look frightening, but they're soft\n"
	.string "as butter. The big one knits.$"

ThreeIsland_EventScript_BikerA_Text_0:
# 52 "data/maps/ThreeIsland/scripts.pory"
	.string "All right? Nice weather for it. I've got\n"
	.string "a fence to mend at ten, and a birthday\l"
	.string "cake to drop off at eleven. Busy, busy!$"

ThreeIsland_EventScript_BikerA_Text_1:
# 55 "data/maps/ThreeIsland/scripts.pory"
	.string "Me? Janine? Hahaha! Oi, lads, they think\n"
	.string "I'm Janine! I'm flattered, mate. I've got\l"
	.string "a beard under here.$"

ThreeIsland_EventScript_BikerB_Text_0:
# 65 "data/maps/ThreeIsland/scripts.pory"
	.string "No more nights for me. Janine's got me\n"
	.string "painting the harbour railings. It's all\l"
	.string "right, actually. You get to choose the\l"
	.string "colour.$"

ThreeIsland_EventScript_BikerB_Text_1:
# 69 "data/maps/ThreeIsland/scripts.pory"
	.string "What? I wasn't anywhere last night.\n"
	.string "Who's been saying I was somewhere?$"

ThreeIsland_EventScript_BikerB_Text_2:
# 72 "data/maps/ThreeIsland/scripts.pory"
	.string "Janine? Where? Is she here? She's not\n"
	.string "here, is she?\p"
	.string "Don't do that to me!$"

ThreeIsland_EventScript_BikerC_Text_0:
# 81 "data/maps/ThreeIsland/scripts.pory"
	.string "I'm knitting a scarf for my Koffing. It\n"
	.string "keeps going up into the air before I can\l"
	.string "get the length.$"

ThreeIsland_EventScript_BikerC_Text_1:
# 84 "data/maps/ThreeIsland/scripts.pory"
	.string "Ha! Janine can't knit. I tried to teach\n"
	.string "her. She said it was “too many loose\l"
	.string "ends”.$"

ThreeIsland_EventScript_BikerD_Text_0:
# 94 "data/maps/ThreeIsland/scripts.pory"
	.string "I never liked those crates. You'd feel\n"
	.string "them in your teeth. Even the Muk\l"
	.string "wouldn't sit near them.$"

ThreeIsland_EventScript_BikerD_Text_1:
# 98 "data/maps/ThreeIsland/scripts.pory"
	.string "Nice bike, isn't she? Brand new. Cost a\n"
	.string "packet. I, er, saved up.$"

ThreeIsland_EventScript_BikerD_Text_2:
# 101 "data/maps/ThreeIsland/scripts.pory"
	.string "Nah, mate. Janine would've asked to see\n"
	.string "the receipt.$"

ThreeIsland_EventScript_BikerE_Text_0:
# 110 "data/maps/ThreeIsland/scripts.pory"
	.string "You seen that new one, with the shiny\n"
	.string "boots? Doesn't say much. I told my best\l"
	.string "joke, the one about the Snorlax and the\l"
	.string "ferry. Not a flicker!$"

ThreeIsland_EventScript_BikerE_Text_1:
# 113 "data/maps/ThreeIsland/scripts.pory"
	.string "Me? Get away! I fell off my bike at the\n"
	.string "weekend, and Janine's never fallen off\l"
	.string "anything.$"

ThreeIsland_EventScript_IsItYou_Text_0:
# 122 "data/maps/ThreeIsland/scripts.pory"
	.string "Ask whether this is Janine?$"

ThreeIsland_EventScript_Disguise_Text_0:
# 132 "data/maps/ThreeIsland/scripts.pory"
	.string "Good day. I ride a motorcycle. I enjoy\n"
	.string "the wind, and the noise.$"

ThreeIsland_EventScript_Disguise_Text_1:
# 135 "data/maps/ThreeIsland/scripts.pory"
	.string "Please move along. I am loitering.$"

ThreeIsland_EventScript_Disguise_Text_2:
# 139 "data/maps/ThreeIsland/scripts.pory"
	.string "…\p"
	.string "What gave me away? Was it the boots?\p"
	.string "Very well.$"

ThreeIsland_EventScript_Disguise_Text_3:
# 152 "data/maps/ThreeIsland/scripts.pory"
	.string "I am Janine. Nine days I've stood in this\n"
	.string "road, and nobody looked twice. You have\l"
	.string "good eyes.$"

ThreeIsland_EventScript_Disguise_Text_4:
# 153 "data/maps/ThreeIsland/scripts.pory"
	.string "Janine?! We're done for! Denz, scatter!$"

ThreeIsland_EventScript_Disguise_Text_5:
# 154 "data/maps/ThreeIsland/scripts.pory"
	.string "No. You will stay exactly where you are.\p"
	.string "Champion, these two drive at night. The\n"
	.string "others don't. Would you keep them busy\l"
	.string "for me? I'd do it myself, but this jacket\l"
	.string "doesn't bend.$"

ThreeIsland_EventScript_Disguise_Text_6:
# 155 "data/maps/ThreeIsland/scripts.pory"
	.string "You want busy? I'll give you busy!$"

ThreeIsland_EventScript_Disguise_Text_7:
# 160 "data/maps/ThreeIsland/scripts.pory"
	.string "Look, I've got payments to make on this\n"
	.string "bike! Sorry about this!$"

ThreeIsland_EventScript_Disguise_Text_8:
# 165 "data/maps/ThreeIsland/scripts.pory"
	.string "Now. Who pays you?$"

ThreeIsland_EventScript_Disguise_Text_9:
# 166 "data/maps/ThreeIsland/scripts.pory"
	.string "I don't know his name! He's a man from\n"
	.string "the resort, on Five Island. Nice suit.\l"
	.string "Cash in an envelope.\p"
	.string "We meet a boat at the old port, we take\n"
	.string "the crates across, and that's it,\l"
	.string "honest!$"

ThreeIsland_EventScript_Disguise_Text_10:
# 167 "data/maps/ThreeIsland/scripts.pory"
	.string "And what is in the crates?$"

ThreeIsland_EventScript_Disguise_Text_11:
# 168 "data/maps/ThreeIsland/scripts.pory"
	.string "He said not to ask. They're heavy, and\n"
	.string "they hum. It's one long note, and it\l"
	.string "never stops. You can feel it in your\l"
	.string "teeth.$"

ThreeIsland_EventScript_Disguise_Text_12:
# 169 "data/maps/ThreeIsland/scripts.pory"
	.string "They hum…\p"
	.string "The box in my Gym does that. It's very\n"
	.string "quiet. You have to stand beside it at\l"
	.string "night.\p"
	.string "You two will hand back the money and\n"
	.string "paint the harbour railings. All of them.$"

ThreeIsland_EventScript_Disguise_Text_13:
# 170 "data/maps/ThreeIsland/scripts.pory"
	.string "Yes, Janine. Sorry, Janine.$"

ThreeIsland_EventScript_Disguise_Text_14:
# 173 "data/maps/ThreeIsland/scripts.pory"
	.string "Thank you, Champion. I've been away\n"
	.string "from my garden for too long. Come to the\l"
	.string "Gym when you're ready.\p"
	.string "You found me once. I wonder whether you\n"
	.string "can do it again.$"

ThreeIsland_EventScript_GymNotice_Text_0:
# 211 "data/maps/ThreeIsland/scripts.pory"
	.string "There's a card on the door. The writing\n"
	.string "is very neat.\p"
	.string "“Out on business. Back when it is\n"
	.string "finished. Do not ask what it is. Janine”\p"
	.string "Under that, somebody else has written,\n"
	.string "“Ask the lads by the road!”$"

ThreeIsland_EventScript_Woman_Text_0:
# 221 "data/maps/ThreeIsland/scripts.pory"
	.string "One of the bikers carried my shopping\n"
	.string "up from the harbour, and wouldn't take a\l"
	.string "thing for it. Wasn't that kind?$"

ThreeIsland_EventScript_Woman_Text_1:
# 223 "data/maps/ThreeIsland/scripts.pory"
	.string "A biker gang used to bother us here. Now\n"
	.string "they carry our shopping! Although I did\l"
	.string "hear engines again last night, long\l"
	.string "after midnight…$"

ThreeIsland_EventScript_LittleBoy_Text_0:
# 228 "data/maps/ThreeIsland/scripts.pory"
	.string "Doduo can run from here to Bond Bridge\n"
	.string "while I count to ten. I count quite\l"
	.string "slowly.$"

ThreeIsland_EventScript_Doduo_Text_0:
# 236 "data/maps/ThreeIsland/scripts.pory"
	.string "Doduo: Gwaa gwaa!$"

ThreeIsland_EventScript_Biker6_Text_0:
# 242 "data/maps/ThreeIsland/scripts.pory"
	.string "The roads on Three Island are short, so\n"
	.string "we ride in circles. You get very good at\l"
	.string "turning left.$"

ThreeIsland_EventScript_IslandSign_Text_0:
# 246 "data/maps/ThreeIsland/scripts.pory"
	.string "Three Island\n"
	.string "Kin Island. Bond Bridge to the west.$"

ThreeIsland_Text_DinoDefeat::
# 190 "data/maps/ThreeIsland/scripts.pory"
	.string "That's me off the road!$"

ThreeIsland_Text_DenzDefeat::
# 194 "data/maps/ThreeIsland/scripts.pory"
	.string "There goes the bike!$"
