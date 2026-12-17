BattleResort_Inn_MapScripts::
	.byte 0


BattleResort_Inn_EventScript_Keeper::
# 5 "data/maps/BattleResort_Inn/scripts.pory"
	lock
# 6 "data/maps/BattleResort_Inn/scripts.pory"
	faceplayer
# 7 "data/maps/BattleResort_Inn/scripts.pory"
	msgbox BattleResort_Inn_EventScript_Keeper_Text_0, MSGBOX_YESNO
# 8 "data/maps/BattleResort_Inn/scripts.pory"
	compare VAR_RESULT, NO
	goto_if_eq BattleResort_Inn_EventScript_Keeper_2
# 13 "data/maps/BattleResort_Inn/scripts.pory"
	closemessage
# 14 "data/maps/BattleResort_Inn/scripts.pory"
	fadescreenswapbuffers FADE_TO_BLACK
# 15 "data/maps/BattleResort_Inn/scripts.pory"
	playfanfare MUS_HEAL
# 16 "data/maps/BattleResort_Inn/scripts.pory"
	waitfanfare
# 17 "data/maps/BattleResort_Inn/scripts.pory"
	special HealPlayerParty
# 18 "data/maps/BattleResort_Inn/scripts.pory"
	fadescreenswapbuffers FADE_FROM_BLACK
# 19 "data/maps/BattleResort_Inn/scripts.pory"
	msgbox BattleResort_Inn_EventScript_Keeper_Text_2
# 20 "data/maps/BattleResort_Inn/scripts.pory"
	release
	return

BattleResort_Inn_EventScript_Keeper_2:
# 9 "data/maps/BattleResort_Inn/scripts.pory"
	msgbox BattleResort_Inn_EventScript_Keeper_Text_1
# 10 "data/maps/BattleResort_Inn/scripts.pory"
	release
	end


BattleResort_Inn_EventScript_Businessman::
# 24 "data/maps/BattleResort_Inn/scripts.pory"
	msgbox BattleResort_Inn_EventScript_Businessman_Text_0, MSGBOX_NPC
	return


BattleResort_Inn_EventScript_Woman::
# 28 "data/maps/BattleResort_Inn/scripts.pory"
	msgbox BattleResort_Inn_EventScript_Woman_Text_0, MSGBOX_NPC
	return


BattleResort_Inn_EventScript_OldMan::
# 32 "data/maps/BattleResort_Inn/scripts.pory"
	msgbox BattleResort_Inn_EventScript_OldMan_Text_0, MSGBOX_NPC
	return


BattleResort_Inn_EventScript_Keeper_Text_0:
# 7 "data/maps/BattleResort_Inn/scripts.pory"
	.string "Welcome to the Cove Inn. We've plenty\n"
	.string "of rooms.\p"
	.string "Would you and your Pokémon like a rest?\n"
	.string "It's on the house.$"

BattleResort_Inn_EventScript_Keeper_Text_1:
# 9 "data/maps/BattleResort_Inn/scripts.pory"
	.string "They'll still be empty later. Come back\n"
	.string "any time.$"

BattleResort_Inn_EventScript_Keeper_Text_2:
# 19 "data/maps/BattleResort_Inn/scripts.pory"
	.string "There! You all look much better. Do tell\n"
	.string "your friends about us. Please.$"

BattleResort_Inn_EventScript_Businessman_Text_0:
# 24 "data/maps/BattleResort_Inn/scripts.pory"
	.string "My letters keep going to the villa by\n"
	.string "mistake. And I keep getting theirs.\p"
	.string "All bills, and every one of them\n"
	.string "enormous.$"

BattleResort_Inn_EventScript_Woman_Text_0:
# 28 "data/maps/BattleResort_Inn/scripts.pory"
	.string "The inn's lovely, but there's nothing to\n"
	.string "do in the evenings. No shows, no shops.\l"
	.string "Somebody ought to do something.$"

BattleResort_Inn_EventScript_OldMan_Text_0:
# 32 "data/maps/BattleResort_Inn/scripts.pory"
	.string "I asked who owns the villa. They gave me\n"
	.string "a free pudding and told me to enjoy my\l"
	.string "stay.$"
