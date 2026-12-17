TiksiTemple_Stair_MapScripts::
	.byte 0


TiksiTemple_Stair_EventScript_Alric::
# 5 "data/maps/TiksiTemple_Stair/scripts.pory"
	lock
# 6 "data/maps/TiksiTemple_Stair/scripts.pory"
	faceplayer
# 7 "data/maps/TiksiTemple_Stair/scripts.pory"
	goto_if_set FLAG_SYS_TIKSI_STORY_CLEAR, TiksiTemple_Stair_EventScript_Alric_2
# 13 "data/maps/TiksiTemple_Stair/scripts.pory"
	msgbox TiksiTemple_Stair_EventScript_Alric_Text_1
# 14 "data/maps/TiksiTemple_Stair/scripts.pory"
	call TiksiTemple_Stair_EventScript_Heal
# 15 "data/maps/TiksiTemple_Stair/scripts.pory"
	msgbox TiksiTemple_Stair_EventScript_Alric_Text_2
# 16 "data/maps/TiksiTemple_Stair/scripts.pory"
	release
	return

TiksiTemple_Stair_EventScript_Alric_2:
# 8 "data/maps/TiksiTemple_Stair/scripts.pory"
	msgbox TiksiTemple_Stair_EventScript_Alric_Text_0
# 9 "data/maps/TiksiTemple_Stair/scripts.pory"
	call TiksiTemple_Stair_EventScript_Heal
# 10 "data/maps/TiksiTemple_Stair/scripts.pory"
	release
	end


TiksiTemple_Stair_EventScript_Heal::
# 20 "data/maps/TiksiTemple_Stair/scripts.pory"
	closemessage
# 21 "data/maps/TiksiTemple_Stair/scripts.pory"
	fadescreenswapbuffers FADE_TO_BLACK
# 22 "data/maps/TiksiTemple_Stair/scripts.pory"
	playfanfare MUS_HEAL
# 23 "data/maps/TiksiTemple_Stair/scripts.pory"
	waitfanfare
# 24 "data/maps/TiksiTemple_Stair/scripts.pory"
	special HealPlayerParty
# 25 "data/maps/TiksiTemple_Stair/scripts.pory"
	fadescreenswapbuffers FADE_FROM_BLACK
# 26 "data/maps/TiksiTemple_Stair/scripts.pory"
	msgbox TiksiTemple_Stair_EventScript_Heal_Text_0
	return


TiksiTemple_Stair_EventScript_Alric_Text_0:
# 8 "data/maps/TiksiTemple_Stair/scripts.pory"
	.string "The water up there is still again,\n"
	.string "Outsider. I went to look. I shouldn't\l"
	.string "have, at my age.\p"
	.string "The giants are awake, and the mountain\n"
	.string "still stands. My grandmother was wrong\l"
	.string "about that. I'd like to have told her.\p"
	.string "Let me see to your Pokémon.$"

TiksiTemple_Stair_EventScript_Alric_Text_1:
# 13 "data/maps/TiksiTemple_Stair/scripts.pory"
	.string "Five giants, Outsider. All five. I never\n"
	.string "thought I'd see this stair again. It was\l"
	.string "here before Tiksi had a name.\p"
	.string "They went up it with ropes and a net. I\n"
	.string "let them. I thought the last giant would\l"
	.string "stop them, and they simply waited for\l"
	.string "you to open the way.$"

TiksiTemple_Stair_EventScript_Alric_Text_2:
# 15 "data/maps/TiksiTemple_Stair/scripts.pory"
	.string "There. I'm too old for the rest of it.\n"
	.string "The stair is broken, so you'll have to\l"
	.string "climb.\p"
	.string "Whatever they've caught up there, it\n"
	.string "doesn't belong in a net.$"

TiksiTemple_Stair_EventScript_Heal_Text_0:
# 26 "data/maps/TiksiTemple_Stair/scripts.pory"
	.string "Alric looked after your Pokémon.\n"
	.string "They're all well again.$"
