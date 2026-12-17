RanchShow_EventScript_Judge::
# 7 "data/scripts/ranch_shows.pory"
	lock
# 8 "data/scripts/ranch_shows.pory"
	faceplayer
# 9 "data/scripts/ranch_shows.pory"
	callnative RanchShow_GetHere
# 10 "data/scripts/ranch_shows.pory"
	compare VAR_0x8005, TRUE
	goto_if_eq RanchShow_EventScript_Judge_2
RanchShow_EventScript_Judge_1:
# 15 "data/scripts/ranch_shows.pory"
	compare VAR_RESULT, RANCH_SHOW_STATE_ENTERED
	goto_if_eq RanchShow_EventScript_Judge_5
# 20 "data/scripts/ranch_shows.pory"
	compare VAR_RESULT, RANCH_SHOW_STATE_OVER
	goto_if_eq RanchShow_EventScript_Judge_8
# 25 "data/scripts/ranch_shows.pory"
	compare VAR_0x8006, 0
	goto_if_eq RanchShow_EventScript_Judge_11
# 28 "data/scripts/ranch_shows.pory"
	msgbox RanchShow_EventScript_Judge_Text_4
RanchShow_EventScript_Judge_10:
# 30 "data/scripts/ranch_shows.pory"
	msgbox RanchShow_EventScript_Judge_Text_5, MSGBOX_NO_FIRST
# 31 "data/scripts/ranch_shows.pory"
	compare VAR_RESULT, NO
	goto_if_eq RanchShow_EventScript_Judge_15
# 36 "data/scripts/ranch_shows.pory"
	closemessage
# 37 "data/scripts/ranch_shows.pory"
	fadescreen FADE_TO_BLACK
# 38 "data/scripts/ranch_shows.pory"
	callnative Ranch_OpenShowScreen
# 39 "data/scripts/ranch_shows.pory"
	waitstate
# 40 "data/scripts/ranch_shows.pory"
	lock
# 41 "data/scripts/ranch_shows.pory"
	faceplayer
# 42 "data/scripts/ranch_shows.pory"
	compare VAR_RESULT, RANCH_SCREEN_CHOSE
	goto_if_ne RanchShow_EventScript_Judge_18
# 47 "data/scripts/ranch_shows.pory"
	copyvar VAR_0x800A, VAR_0x8004
# 48 "data/scripts/ranch_shows.pory"
	callnative Ranch_GetNameHere
# 49 "data/scripts/ranch_shows.pory"
	msgbox RanchShow_EventScript_Judge_Text_7
# 50 "data/scripts/ranch_shows.pory"
	closemessage
# 51 "data/scripts/ranch_shows.pory"
	fadescreenswapbuffers FADE_TO_BLACK
# 52 "data/scripts/ranch_shows.pory"
	copyvar VAR_0x8004, VAR_0x800A
# 53 "data/scripts/ranch_shows.pory"
	callnative RanchShow_LineUpHere
# 54 "data/scripts/ranch_shows.pory"
	delay 30
# 55 "data/scripts/ranch_shows.pory"
	applymovement LOCALID_PLAYER, Common_Movement_WalkInPlaceFasterUp
# 56 "data/scripts/ranch_shows.pory"
	applymovement LOCALID_RANCH_JUDGE, Common_Movement_WalkInPlaceFasterUp
# 57 "data/scripts/ranch_shows.pory"
	waitmovement 0
# 58 "data/scripts/ranch_shows.pory"
	fadescreenswapbuffers FADE_FROM_BLACK
# 59 "data/scripts/ranch_shows.pory"
	msgbox RanchShow_EventScript_Judge_Text_8
# 60 "data/scripts/ranch_shows.pory"
	callnative Ranch_GetNameHere
# 61 "data/scripts/ranch_shows.pory"
	playse SE_M_ATTRACT
# 62 "data/scripts/ranch_shows.pory"
	applymovement LOCALID_RANCH_ANIMAL_2, RanchShow_EventScript_Judge_Movement_0
# 63 "data/scripts/ranch_shows.pory"
	waitmovement 0
# 64 "data/scripts/ranch_shows.pory"
	msgbox RanchShow_EventScript_Judge_Text_9
# 65 "data/scripts/ranch_shows.pory"
	closemessage
# 66 "data/scripts/ranch_shows.pory"
	delay 20
# 67 "data/scripts/ranch_shows.pory"
	callnative RanchShow_EnterHere
# 68 "data/scripts/ranch_shows.pory"
	copyvar VAR_0x800A, VAR_RESULT
# 69 "data/scripts/ranch_shows.pory"
	switch VAR_0x8005
# 70 "data/scripts/ranch_shows.pory"
	case 5, RanchShow_EventScript_Judge_22
# 72 "data/scripts/ranch_shows.pory"
	case 4, RanchShow_EventScript_Judge_23
# 74 "data/scripts/ranch_shows.pory"
	case 3, RanchShow_EventScript_Judge_24
# 76 "data/scripts/ranch_shows.pory"
	case 2, RanchShow_EventScript_Judge_25
# 79 "data/scripts/ranch_shows.pory"
	msgbox RanchShow_EventScript_Judge_Text_14
RanchShow_EventScript_Judge_20:
# 81 "data/scripts/ranch_shows.pory"
	switch VAR_0x8006
# 82 "data/scripts/ranch_shows.pory"
	case 2, RanchShow_EventScript_Judge_29
# 84 "data/scripts/ranch_shows.pory"
	case 1, RanchShow_EventScript_Judge_30
# 87 "data/scripts/ranch_shows.pory"
	msgbox RanchShow_EventScript_Judge_Text_17
RanchShow_EventScript_Judge_27:
# 89 "data/scripts/ranch_shows.pory"
	compare VAR_0x8007, FALSE
	goto_if_eq RanchShow_EventScript_Judge_33
# 91 "data/scripts/ranch_shows.pory"
	compare VAR_0x8009, TRUE
	goto_if_eq RanchShow_EventScript_Judge_34
RanchShow_EventScript_Judge_32:
# 94 "data/scripts/ranch_shows.pory"
	msgbox RanchShow_EventScript_Judge_Text_20
# 95 "data/scripts/ranch_shows.pory"
	msgbox RanchShow_EventScript_Judge_Text_21
# 96 "data/scripts/ranch_shows.pory"
	message RanchShow_EventScript_Judge_Text_22
# 97 "data/scripts/ranch_shows.pory"
	waitmessage
# 98 "data/scripts/ranch_shows.pory"
	delay 40
# 99 "data/scripts/ranch_shows.pory"
	playse SE_PIN
# 100 "data/scripts/ranch_shows.pory"
	applymovement VAR_0x8008, Common_Movement_ExclamationMark
# 101 "data/scripts/ranch_shows.pory"
	waitmovement 0
# 102 "data/scripts/ranch_shows.pory"
	msgbox RanchShow_EventScript_Judge_Text_23
# 103 "data/scripts/ranch_shows.pory"
	closemessage
# 104 "data/scripts/ranch_shows.pory"
	applymovement VAR_0x8008, RanchShow_EventScript_Judge_Movement_0
# 105 "data/scripts/ranch_shows.pory"
	waitmovement 0
# 106 "data/scripts/ranch_shows.pory"
	switch VAR_0x800A
# 107 "data/scripts/ranch_shows.pory"
	case 0, RanchShow_EventScript_Judge_39
# 111 "data/scripts/ranch_shows.pory"
	case 1, RanchShow_EventScript_Judge_40
# 115 "data/scripts/ranch_shows.pory"
	case 2, RanchShow_EventScript_Judge_41
# 120 "data/scripts/ranch_shows.pory"
	playse SE_SHOP
# 121 "data/scripts/ranch_shows.pory"
	message RanchShow_EventScript_Judge_Text_27
RanchShow_EventScript_Judge_37:
# 123 "data/scripts/ranch_shows.pory"
	waitmessage
# 124 "data/scripts/ranch_shows.pory"
	waitbuttonpress
# 125 "data/scripts/ranch_shows.pory"
	closemessage
# 126 "data/scripts/ranch_shows.pory"
	fadescreenswapbuffers FADE_TO_BLACK
# 127 "data/scripts/ranch_shows.pory"
	callnative RanchShow_GoHomeHere
# 128 "data/scripts/ranch_shows.pory"
	delay 20
# 129 "data/scripts/ranch_shows.pory"
	fadescreenswapbuffers FADE_FROM_BLACK
# 130 "data/scripts/ranch_shows.pory"
	faceplayer
# 131 "data/scripts/ranch_shows.pory"
	callnative RanchShow_GetHere
# 132 "data/scripts/ranch_shows.pory"
	compare VAR_0x8005, TRUE
	goto_if_eq RanchShow_EventScript_Judge_44
# 135 "data/scripts/ranch_shows.pory"
	compare VAR_0x800A, 0
	goto_if_eq RanchShow_EventScript_Judge_45
# 138 "data/scripts/ranch_shows.pory"
	msgbox RanchShow_EventScript_Judge_Text_30
RanchShow_EventScript_Judge_43:
# 140 "data/scripts/ranch_shows.pory"
	release
	end

RanchShow_EventScript_Judge_2:
# 11 "data/scripts/ranch_shows.pory"
	msgbox RanchShow_EventScript_Judge_Text_0
# 12 "data/scripts/ranch_shows.pory"
	call RanchShow_EventScript_GiveShield
# 13 "data/scripts/ranch_shows.pory"
	callnative RanchShow_GetHere
	goto RanchShow_EventScript_Judge_1

RanchShow_EventScript_Judge_5:
# 16 "data/scripts/ranch_shows.pory"
	msgbox RanchShow_EventScript_Judge_Text_1
# 17 "data/scripts/ranch_shows.pory"
	release
	end

RanchShow_EventScript_Judge_8:
# 21 "data/scripts/ranch_shows.pory"
	msgbox RanchShow_EventScript_Judge_Text_2
# 22 "data/scripts/ranch_shows.pory"
	release
	end

RanchShow_EventScript_Judge_11:
# 26 "data/scripts/ranch_shows.pory"
	msgbox RanchShow_EventScript_Judge_Text_3
	goto RanchShow_EventScript_Judge_10

RanchShow_EventScript_Judge_15:
# 32 "data/scripts/ranch_shows.pory"
	msgbox RanchShow_EventScript_Judge_Text_6
# 33 "data/scripts/ranch_shows.pory"
	release
	end

RanchShow_EventScript_Judge_18:
# 43 "data/scripts/ranch_shows.pory"
	msgbox RanchShow_EventScript_Judge_Text_6
# 44 "data/scripts/ranch_shows.pory"
	release
	end

RanchShow_EventScript_Judge_22:
# 71 "data/scripts/ranch_shows.pory"
	msgbox RanchShow_EventScript_Judge_Text_10
	goto RanchShow_EventScript_Judge_20

RanchShow_EventScript_Judge_23:
# 73 "data/scripts/ranch_shows.pory"
	msgbox RanchShow_EventScript_Judge_Text_11
	goto RanchShow_EventScript_Judge_20

RanchShow_EventScript_Judge_24:
# 75 "data/scripts/ranch_shows.pory"
	msgbox RanchShow_EventScript_Judge_Text_12
	goto RanchShow_EventScript_Judge_20

RanchShow_EventScript_Judge_25:
# 77 "data/scripts/ranch_shows.pory"
	msgbox RanchShow_EventScript_Judge_Text_13
	goto RanchShow_EventScript_Judge_20

RanchShow_EventScript_Judge_29:
# 83 "data/scripts/ranch_shows.pory"
	msgbox RanchShow_EventScript_Judge_Text_15
	goto RanchShow_EventScript_Judge_27

RanchShow_EventScript_Judge_30:
# 85 "data/scripts/ranch_shows.pory"
	msgbox RanchShow_EventScript_Judge_Text_16
	goto RanchShow_EventScript_Judge_27

RanchShow_EventScript_Judge_33:
# 90 "data/scripts/ranch_shows.pory"
	msgbox RanchShow_EventScript_Judge_Text_18
	goto RanchShow_EventScript_Judge_32

RanchShow_EventScript_Judge_34:
# 92 "data/scripts/ranch_shows.pory"
	msgbox RanchShow_EventScript_Judge_Text_19
	goto RanchShow_EventScript_Judge_32

RanchShow_EventScript_Judge_39:
# 108 "data/scripts/ranch_shows.pory"
	playfanfare MUS_OBTAIN_BADGE
# 109 "data/scripts/ranch_shows.pory"
	message RanchShow_EventScript_Judge_Text_24
# 110 "data/scripts/ranch_shows.pory"
	waitfanfare
	goto RanchShow_EventScript_Judge_37

RanchShow_EventScript_Judge_40:
# 112 "data/scripts/ranch_shows.pory"
	playfanfare MUS_OBTAIN_ITEM
# 113 "data/scripts/ranch_shows.pory"
	message RanchShow_EventScript_Judge_Text_25
# 114 "data/scripts/ranch_shows.pory"
	waitfanfare
	goto RanchShow_EventScript_Judge_37

RanchShow_EventScript_Judge_41:
# 116 "data/scripts/ranch_shows.pory"
	playfanfare MUS_OBTAIN_ITEM
# 117 "data/scripts/ranch_shows.pory"
	message RanchShow_EventScript_Judge_Text_26
# 118 "data/scripts/ranch_shows.pory"
	waitfanfare
	goto RanchShow_EventScript_Judge_37

RanchShow_EventScript_Judge_44:
# 133 "data/scripts/ranch_shows.pory"
	msgbox RanchShow_EventScript_Judge_Text_28
# 134 "data/scripts/ranch_shows.pory"
	call RanchShow_EventScript_GiveShield
	goto RanchShow_EventScript_Judge_43

RanchShow_EventScript_Judge_45:
# 136 "data/scripts/ranch_shows.pory"
	msgbox RanchShow_EventScript_Judge_Text_29
	goto RanchShow_EventScript_Judge_43


RanchShow_EventScript_GiveShield:
# 145 "data/scripts/ranch_shows.pory"
	givedecoration DECOR_SILVER_SHIELD
# 146 "data/scripts/ranch_shows.pory"
	compare VAR_RESULT, TRUE
	goto_if_eq RanchShow_EventScript_GiveShield_2
# 150 "data/scripts/ranch_shows.pory"
	msgbox RanchShow_EventScript_GiveShield_Text_1
RanchShow_EventScript_GiveShield_1:
	return

RanchShow_EventScript_GiveShield_2:
# 147 "data/scripts/ranch_shows.pory"
	callnative RanchShow_GaveShield
# 148 "data/scripts/ranch_shows.pory"
	msgbox RanchShow_EventScript_GiveShield_Text_0
	goto RanchShow_EventScript_GiveShield_1


RanchShow_EventScript_Visitor1::
# 156 "data/scripts/ranch_shows.pory"
	msgbox RanchShow_EventScript_Visitor1_Text_0, MSGBOX_NPC
	end


RanchShow_EventScript_Visitor2::
# 161 "data/scripts/ranch_shows.pory"
	msgbox RanchShow_EventScript_Visitor2_Text_0, MSGBOX_NPC
	end


RanchShow_EventScript_Visitor3::
# 166 "data/scripts/ranch_shows.pory"
	msgbox RanchShow_EventScript_Visitor3_Text_0, MSGBOX_NPC
	end


RanchShow_EventScript_Visitor4::
# 171 "data/scripts/ranch_shows.pory"
	msgbox RanchShow_EventScript_Visitor4_Text_0, MSGBOX_NPC
	end


RanchShow_EventScript_Sign::
# 177 "data/scripts/ranch_shows.pory"
	callnative RanchShow_GetNextHere
# 178 "data/scripts/ranch_shows.pory"
	switch VAR_RESULT
# 179 "data/scripts/ranch_shows.pory"
	case 0, RanchShow_EventScript_Sign_3
# 181 "data/scripts/ranch_shows.pory"
	case 1, RanchShow_EventScript_Sign_4
# 184 "data/scripts/ranch_shows.pory"
	msgbox RanchShow_EventScript_Sign_Text_2
RanchShow_EventScript_Sign_1:
	return

RanchShow_EventScript_Sign_3:
# 180 "data/scripts/ranch_shows.pory"
	msgbox RanchShow_EventScript_Sign_Text_0
	goto RanchShow_EventScript_Sign_1

RanchShow_EventScript_Sign_4:
# 182 "data/scripts/ranch_shows.pory"
	msgbox RanchShow_EventScript_Sign_Text_1
	goto RanchShow_EventScript_Sign_1


RanchShow_EventScript_Board::
# 191 "data/scripts/ranch_shows.pory"
	callnative RanchShow_GetNextHere
# 192 "data/scripts/ranch_shows.pory"
	compare VAR_RESULT, RANCH_NONE
	goto_if_eq RanchShow_EventScript_Board_2
# 195 "data/scripts/ranch_shows.pory"
	compare VAR_RESULT, 0
	goto_if_eq RanchShow_EventScript_Board_5
# 197 "data/scripts/ranch_shows.pory"
	compare VAR_RESULT, 1
	goto_if_eq RanchShow_EventScript_Board_6
# 200 "data/scripts/ranch_shows.pory"
	msgbox RanchShow_EventScript_Board_Text_2
RanchShow_EventScript_Board_4:
	return

RanchShow_EventScript_Board_2:
	return

RanchShow_EventScript_Board_5:
# 196 "data/scripts/ranch_shows.pory"
	msgbox RanchShow_EventScript_Board_Text_0
	goto RanchShow_EventScript_Board_4

RanchShow_EventScript_Board_6:
# 198 "data/scripts/ranch_shows.pory"
	msgbox RanchShow_EventScript_Board_Text_1
	goto RanchShow_EventScript_Board_4


# 62 "data/scripts/ranch_shows.pory"
RanchShow_EventScript_Judge_Movement_0:
# 62 "data/scripts/ranch_shows.pory"
	jump_in_place_down
# 62 "data/scripts/ranch_shows.pory"
	jump_in_place_down
	step_end

RanchShow_EventScript_Judge_Text_0:
# 11 "data/scripts/ranch_shows.pory"
	.string "I've still got your shield here! It's a\n"
	.string "good job I don't travel light.$"

RanchShow_EventScript_Judge_Text_1:
# 16 "data/scripts/ranch_shows.pory"
	.string "One entry each, I'm afraid. But what a\n"
	.string "turnout! We'll be back two weeks from\l"
	.string "today.$"

RanchShow_EventScript_Judge_Text_2:
# 21 "data/scripts/ranch_shows.pory"
	.string "That's it for today, I'm afraid! I've got\n"
	.string "a train to catch, and straw in my shoes.$"

RanchShow_EventScript_Judge_Text_3:
# 26 "data/scripts/ranch_shows.pory"
	.string "Welcome to the Pinestamp Show! I judge\n"
	.string "Contests, as a rule. All ribbons and\l"
	.string "bright lights. It's lovely to get some\l"
	.string "mud on my shoes.\p"
	.string "I'm looking for quality, and for\n"
	.string "somebody who's obviously well looked\l"
	.string "after. A good brushing never hurts,\l"
	.string "either.$"

RanchShow_EventScript_Judge_Text_4:
# 28 "data/scripts/ranch_shows.pory"
	.string "Welcome back to the Pinestamp Show!\n"
	.string "Word's got round about you, you know.\l"
	.string "They've all been practising.$"

RanchShow_EventScript_Judge_Text_5:
# 30 "data/scripts/ranch_shows.pory"
	.string "Have you got somebody to enter? It's\n"
	.string "free, and there's a prize for everybody.$"

RanchShow_EventScript_Judge_Text_6:
# 32 "data/scripts/ranch_shows.pory"
	.string "We're here until eight, if you change\n"
	.string "your mind.$"

RanchShow_EventScript_Judge_Text_7:
# 49 "data/scripts/ranch_shows.pory"
	.string "{STR_VAR_1}, is it? Splendid! Take\n"
	.string "your places, everybody!$"

RanchShow_EventScript_Judge_Text_8:
# 59 "data/scripts/ranch_shows.pory"
	.string "From all over Tosa, we have…\p{STR_VAR_1},\n{STR_VAR_2},\land {STR_VAR_3}!$"

RanchShow_EventScript_Judge_Text_9:
# 64 "data/scripts/ranch_shows.pory"
	.string "And our hosts today are Pinestamp\n"
	.string "Ranch! Please give a big hand to\l"
	.string "{STR_VAR_1}!$"

RanchShow_EventScript_Judge_Text_10:
# 71 "data/scripts/ranch_shows.pory"
	.string "Five stars. I've been doing this for\n"
	.string "thirty years, and I could count the\l"
	.string "others on one hand.$"

RanchShow_EventScript_Judge_Text_11:
# 73 "data/scripts/ranch_shows.pory"
	.string "Four stars, if I'm any judge. And I am.\n"
	.string "That's a very fine animal.$"

RanchShow_EventScript_Judge_Text_12:
# 75 "data/scripts/ranch_shows.pory"
	.string "Three stars. Good and solid. You can see\n"
	.string "somebody's thought about this.$"

RanchShow_EventScript_Judge_Text_13:
# 77 "data/scripts/ranch_shows.pory"
	.string "Two stars. There's something there, and\n"
	.string "it'll only get better.$"

RanchShow_EventScript_Judge_Text_14:
# 79 "data/scripts/ranch_shows.pory"
	.string "One star. But it's holding its head up,\n"
	.string "and I do like that.$"

RanchShow_EventScript_Judge_Text_15:
# 83 "data/scripts/ranch_shows.pory"
	.string "It hasn't taken its eyes off you since\n"
	.string "you came in.$"

RanchShow_EventScript_Judge_Text_16:
# 85 "data/scripts/ranch_shows.pory"
	.string "It seems fond of you, too.$"

RanchShow_EventScript_Judge_Text_17:
# 87 "data/scripts/ranch_shows.pory"
	.string "It keeps looking about for the way out,\n"
	.string "mind. It doesn't know you very well yet,\l"
	.string "does it?$"

RanchShow_EventScript_Judge_Text_18:
# 90 "data/scripts/ranch_shows.pory"
	.string "There's half a hedge in its coat,\n"
	.string "though. Where's your brush?$"

RanchShow_EventScript_Judge_Text_19:
# 92 "data/scripts/ranch_shows.pory"
	.string "And look at the way it stands there!\n"
	.string "Some of them are just born for this.$"

RanchShow_EventScript_Judge_Text_20:
# 94 "data/scripts/ranch_shows.pory"
	.string "The results! In third place…\p{STR_VAR_3}!$"

RanchShow_EventScript_Judge_Text_21:
# 95 "data/scripts/ranch_shows.pory"
	.string "In second place…\p{STR_VAR_2}!$"

RanchShow_EventScript_Judge_Text_22:
# 96 "data/scripts/ranch_shows.pory"
	.string "And first prize goes to…$"

RanchShow_EventScript_Judge_Text_23:
# 102 "data/scripts/ranch_shows.pory"
	.string "{STR_VAR_1}!$"

RanchShow_EventScript_Judge_Text_24:
# 109 "data/scripts/ranch_shows.pory"
	.string "{PLAYER} came first, and won ¥8,000!$"

RanchShow_EventScript_Judge_Text_25:
# 113 "data/scripts/ranch_shows.pory"
	.string "{PLAYER} came second, and won ¥4,000!$"

RanchShow_EventScript_Judge_Text_26:
# 117 "data/scripts/ranch_shows.pory"
	.string "{PLAYER} came third, and won ¥2,000!$"

RanchShow_EventScript_Judge_Text_27:
# 121 "data/scripts/ranch_shows.pory"
	.string "{PLAYER} came fourth, and won ¥500\n"
	.string "and a pat on the back.$"

RanchShow_EventScript_Judge_Text_28:
# 133 "data/scripts/ranch_shows.pory"
	.string "Your first win! Then you'd better have\n"
	.string "this, as well. It's for the wall.$"

RanchShow_EventScript_Judge_Text_29:
# 136 "data/scripts/ranch_shows.pory"
	.string "Well done! The others will want another\n"
	.string "go at you. Two weeks from today?$"

RanchShow_EventScript_Judge_Text_30:
# 138 "data/scripts/ranch_shows.pory"
	.string "Feed it well, keep brushing it, and bring\n"
	.string "it back! There's another show two weeks\l"
	.string "from today.$"

RanchShow_EventScript_GiveShield_Text_0:
# 148 "data/scripts/ranch_shows.pory"
	.string "It looks best over a fireplace. Failing\n"
	.string "that, over a hole.$"

RanchShow_EventScript_GiveShield_Text_1:
# 150 "data/scripts/ranch_shows.pory"
	.string "You haven't got room for it at home? I'll\n"
	.string "bring it again next time, then. Come and\l"
	.string "find me.$"

RanchShow_EventScript_Visitor1_Text_0:
# 156 "data/scripts/ranch_shows.pory"
	.string "I only came for the walk. Now I've got\n"
	.string "opinions about Miltank.$"

RanchShow_EventScript_Visitor2_Text_0:
# 161 "data/scripts/ranch_shows.pory"
	.string "I want the fluffy one to win! Which\n"
	.string "one's the fluffy one?$"

RanchShow_EventScript_Visitor3_Text_0:
# 166 "data/scripts/ranch_shows.pory"
	.string "There was a show here every fortnight\n"
	.string "when I was a boy. I came second with a\l"
	.string "Skiddo, once. It ate the rosette.$"

RanchShow_EventScript_Visitor4_Text_0:
# 171 "data/scripts/ranch_shows.pory"
	.string "The others get better every time\n"
	.string "somebody beats them. That's what my\l"
	.string "dad says. He's one of the others.$"

RanchShow_EventScript_Sign_Text_0:
# 180 "data/scripts/ranch_shows.pory"
	.string "“THE PINESTAMP SHOW\n"
	.string "Today, 6 AM to 8 PM! Ask the judge.”$"

RanchShow_EventScript_Sign_Text_1:
# 182 "data/scripts/ranch_shows.pory"
	.string "“THE PINESTAMP SHOW\n"
	.string "Tomorrow, 6 AM to 8 PM!”$"

RanchShow_EventScript_Sign_Text_2:
# 184 "data/scripts/ranch_shows.pory"
	.string "“THE PINESTAMP SHOW\n"
	.string "Days to the next one: {STR_VAR_1}”$"

RanchShow_EventScript_Board_Text_0:
# 196 "data/scripts/ranch_shows.pory"
	.string "“THE PINESTAMP SHOW!\n"
	.string "At the ranch today, until 8 PM.”$"

RanchShow_EventScript_Board_Text_1:
# 198 "data/scripts/ranch_shows.pory"
	.string "“THE PINESTAMP SHOW!\n"
	.string "At the ranch tomorrow, from 6 AM.”$"

RanchShow_EventScript_Board_Text_2:
# 200 "data/scripts/ranch_shows.pory"
	.string "“THE PINESTAMP SHOW!\n"
	.string "Days to go: {STR_VAR_1}”$"
