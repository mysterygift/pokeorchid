MtDrake_4F_MapScripts::
# 2 "data/maps/MtDrake_4F/scripts.pory"
	map_script MAP_SCRIPT_ON_TRANSITION, MtDrake_4F_MapScripts_MAP_SCRIPT_ON_TRANSITION
	.byte 0

MtDrake_4F_MapScripts_MAP_SCRIPT_ON_TRANSITION:
# 3 "data/maps/MtDrake_4F/scripts.pory"
	setflag FLAG_HIDE_DRAKE_3F_BOULDERS
	return


MtDrake_4F_EventScript_Grunt9::
# 10 "data/maps/MtDrake_4F/scripts.pory"
	trainerbattle_single TRAINER_TORRENT_DRAKE_9, MtDrake_4F_Text_Grunt9Intro, MtDrake_4F_Text_Grunt9Defeat
# 11 "data/maps/MtDrake_4F/scripts.pory"
	msgbox MtDrake_4F_Text_Grunt9Post, MSGBOX_AUTOCLOSE
	return


MtDrake_4F_EventScript_Grunt10::
# 27 "data/maps/MtDrake_4F/scripts.pory"
	trainerbattle_single TRAINER_TORRENT_DRAKE_10, MtDrake_4F_Text_Grunt10Intro, MtDrake_4F_Text_Grunt10Defeat
# 28 "data/maps/MtDrake_4F/scripts.pory"
	msgbox MtDrake_4F_Text_Grunt10Post, MSGBOX_AUTOCLOSE
	return


MtDrake_4F_EventScript_Brine::
# 44 "data/maps/MtDrake_4F/scripts.pory"
	trainerbattle_single TRAINER_BRINE, MtDrake_4F_Text_BrineIntro, MtDrake_4F_Text_BrineDefeat
# 45 "data/maps/MtDrake_4F/scripts.pory"
	msgbox MtDrake_4F_Text_BrinePost, MSGBOX_AUTOCLOSE
	return


MtDrake_4F_Text_Grunt9Intro::
# 14 "data/maps/MtDrake_4F/scripts.pory"
	.string "How are you climbing that? We had to\n"
	.string "use ropes!$"

MtDrake_4F_Text_Grunt9Defeat::
# 18 "data/maps/MtDrake_4F/scripts.pory"
	.string "A Sneasler. Nobody gave US a Sneasler.$"

MtDrake_4F_Text_Grunt9Post::
# 22 "data/maps/MtDrake_4F/scripts.pory"
	.string "They said we'd be setting Pokémon free.\n"
	.string "I haven't opened one cage since I\l"
	.string "joined.$"

MtDrake_4F_Text_Grunt10Intro::
# 31 "data/maps/MtDrake_4F/scripts.pory"
	.string "Stop right there! Brine said nobody\n"
	.string "goes up while the boss is fishing.$"

MtDrake_4F_Text_Grunt10Defeat::
# 35 "data/maps/MtDrake_4F/scripts.pory"
	.string "Fishing. Did I say fishing?$"

MtDrake_4F_Text_Grunt10Post::
# 39 "data/maps/MtDrake_4F/scripts.pory"
	.string "Forget I said that. Forget all of it.$"

MtDrake_4F_Text_BrineIntro::
# 48 "data/maps/MtDrake_4F/scripts.pory"
	.string "Brine: {PLAYER}. Shelly had a page on\n"
	.string "you. Archie had two. Both of them\l"
	.string "thought it was about trees.\p"
	.string "I do the accounts, so I know what it's\n"
	.string "about. I get paid when the net comes up.\l"
	.string "Not before.$"

MtDrake_4F_Text_BrineDefeat::
# 52 "data/maps/MtDrake_4F/scripts.pory"
	.string "Brine: That's a loss, then. I'll write it\n"
	.string "down.$"

MtDrake_4F_Text_BrinePost::
# 56 "data/maps/MtDrake_4F/scripts.pory"
	.string "Brine: Go on up. He's expecting you. He's\n"
	.string "been expecting you since you set foot\l"
	.string "in Tiksi.\p"
	.string "Ask him who woke the giants. Then ask\n"
	.string "yourself.$"
