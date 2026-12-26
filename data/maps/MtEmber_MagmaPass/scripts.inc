MtEmber_MagmaPass_MapScripts::
	.byte 0


MtEmber_MagmaPass_EventScript_MaxieScene::
# 5 "data/maps/MtEmber_MagmaPass/scripts.pory"
	goto_if_set FLAG_SEVII_MAXIE_GONE, MtEmber_MagmaPass_EventScript_MaxieScene_2
# 8 "data/maps/MtEmber_MagmaPass/scripts.pory"
	lockall
# 9 "data/maps/MtEmber_MagmaPass/scripts.pory"
	msgbox MtEmber_MagmaPass_EventScript_MaxieScene_Text_0
# 10 "data/maps/MtEmber_MagmaPass/scripts.pory"
	closemessage
# 11 "data/maps/MtEmber_MagmaPass/scripts.pory"
	turnobject LOCALID_MAGMA_PASS_MAXIE, DIR_SOUTH
# 12 "data/maps/MtEmber_MagmaPass/scripts.pory"
	playse SE_PIN
# 13 "data/maps/MtEmber_MagmaPass/scripts.pory"
	applymovement LOCALID_MAGMA_PASS_MAXIE, Common_Movement_ExclamationMark
# 14 "data/maps/MtEmber_MagmaPass/scripts.pory"
	waitmovement 0
# 15 "data/maps/MtEmber_MagmaPass/scripts.pory"
	msgbox MtEmber_MagmaPass_EventScript_MaxieScene_Text_1
# 16 "data/maps/MtEmber_MagmaPass/scripts.pory"
	closemessage
# 17 "data/maps/MtEmber_MagmaPass/scripts.pory"
	applymovement LOCALID_MAGMA_PASS_MAXIE, MtEmber_MagmaPass_Movement_MaxieLeaves
# 18 "data/maps/MtEmber_MagmaPass/scripts.pory"
	waitmovement 0
# 19 "data/maps/MtEmber_MagmaPass/scripts.pory"
	removeobject LOCALID_MAGMA_PASS_MAXIE
# 20 "data/maps/MtEmber_MagmaPass/scripts.pory"
	setflag FLAG_SEVII_MAXIE_GONE
# 21 "data/maps/MtEmber_MagmaPass/scripts.pory"
	releaseall
	return

MtEmber_MagmaPass_EventScript_MaxieScene_2:
	end


# 24 "data/maps/MtEmber_MagmaPass/scripts.pory"
MtEmber_MagmaPass_Movement_MaxieLeaves:
# 25 "data/maps/MtEmber_MagmaPass/scripts.pory"
	walk_left
# 25 "data/maps/MtEmber_MagmaPass/scripts.pory"
	walk_left
# 25 "data/maps/MtEmber_MagmaPass/scripts.pory"
	walk_left
# 25 "data/maps/MtEmber_MagmaPass/scripts.pory"
	walk_left
# 25 "data/maps/MtEmber_MagmaPass/scripts.pory"
	walk_left
# 25 "data/maps/MtEmber_MagmaPass/scripts.pory"
	walk_left
# 25 "data/maps/MtEmber_MagmaPass/scripts.pory"
	walk_left
# 25 "data/maps/MtEmber_MagmaPass/scripts.pory"
	walk_left
# 26 "data/maps/MtEmber_MagmaPass/scripts.pory"
	walk_down
# 26 "data/maps/MtEmber_MagmaPass/scripts.pory"
	walk_down
# 26 "data/maps/MtEmber_MagmaPass/scripts.pory"
	walk_down
	step_end

MtEmber_MagmaPass_EventScript_MaxieScene_Text_0:
# 9 "data/maps/MtEmber_MagmaPass/scripts.pory"
	.string "Maxie: The land meets the lava here, and\n"
	.string "neither gives an inch. I used to find\l"
	.string "that a comfort.\p"
	.string "That child... Hoenn's Champion now, they\n"
	.string "tell me. I stood in front of them so sure\l"
	.string "I knew what the world needed, and they\l"
	.string "told me I was wrong.\p"
	.string "They were right, of course. It took me a\n"
	.string "long while to say so.\p"
	.string "And Archie... Where have you got to, old\n"
	.string "rival? I half expected to find you down\l"
	.string "here, chasing the same dream from the\l"
	.string "other side.$"

MtEmber_MagmaPass_EventScript_MaxieScene_Text_1:
# 15 "data/maps/MtEmber_MagmaPass/scripts.pory"
	.string "Maxie: Ah. Forgive me, I didn't hear you\n"
	.string "come in. I was talking to the rock, I'm\l"
	.string "afraid.\p"
	.string "Excuse me.$"
