Casino_EventScript_NotYet:
# 6 "data/scripts/juran_casino_games.pory"
	callnative JuranCasino_GetState
# 7 "data/scripts/juran_casino_games.pory"
	compare VAR_RESULT, JURAN_CASINO_REOPENED
	goto_if_lt Casino_EventScript_NotYet_2
	return

Casino_EventScript_NotYet_2:
# 8 "data/scripts/juran_casino_games.pory"
	msgbox Casino_EventScript_NotYet_Text_0
# 9 "data/scripts/juran_casino_games.pory"
	releaseall
	end


Casino_EventScript_Blackjack::
# 16 "data/scripts/juran_casino_games.pory"
	lockall
# 17 "data/scripts/juran_casino_games.pory"
	call Casino_EventScript_NotYet
# 18 "data/scripts/juran_casino_games.pory"
	msgbox Casino_EventScript_Blackjack_Text_0
# 19 "data/scripts/juran_casino_games.pory"
	releaseall
	end


Casino_EventScript_LiarsDice::
# 24 "data/scripts/juran_casino_games.pory"
	lockall
# 25 "data/scripts/juran_casino_games.pory"
	call Casino_EventScript_NotYet
# 26 "data/scripts/juran_casino_games.pory"
	msgbox Casino_EventScript_LiarsDice_Text_0
# 27 "data/scripts/juran_casino_games.pory"
	releaseall
	end


Casino_EventScript_LuckyWheel::
# 32 "data/scripts/juran_casino_games.pory"
	lockall
# 33 "data/scripts/juran_casino_games.pory"
	call Casino_EventScript_NotYet
# 34 "data/scripts/juran_casino_games.pory"
	msgbox Casino_EventScript_LuckyWheel_Text_0
# 35 "data/scripts/juran_casino_games.pory"
	releaseall
	end


Casino_EventScript_CoinClerk::
# 41 "data/scripts/juran_casino_games.pory"
	msgbox Casino_EventScript_CoinClerk_Text_0, MSGBOX_NPC
	return


Casino_EventScript_PrizeClerk::
# 46 "data/scripts/juran_casino_games.pory"
	msgbox Casino_EventScript_PrizeClerk_Text_0, MSGBOX_NPC
	return


Casino_EventScript_OldManScene::
# 50 "data/scripts/juran_casino_games.pory"
	msgbox Casino_EventScript_OldManScene_Text_0, MSGBOX_NPC
	return


Casino_EventScript_NotYet_Text_0:
# 8 "data/scripts/juran_casino_games.pory"
	.string "The tables are all taken, by people who\n"
	.string "can't seem to lose.$"

Casino_EventScript_Blackjack_Text_0:
# 18 "data/scripts/juran_casino_games.pory"
	.string "Blackjack! The cards are still being\n"
	.string "shuffled. Come back soon.$"

Casino_EventScript_LiarsDice_Text_0:
# 26 "data/scripts/juran_casino_games.pory"
	.string "Big and Small! The dice are on their way.\n"
	.string "Come back soon.$"

Casino_EventScript_LuckyWheel_Text_0:
# 34 "data/scripts/juran_casino_games.pory"
	.string "The lucky wheel! It's only just been\n"
	.string "oiled. Come back soon.$"

Casino_EventScript_CoinClerk_Text_0:
# 41 "data/scripts/juran_casino_games.pory"
	.string "Coins are sold at this window. We're\n"
	.string "waiting for them to be delivered!$"

Casino_EventScript_PrizeClerk_Text_0:
# 46 "data/scripts/juran_casino_games.pory"
	.string "Prizes are at this window. They're still\n"
	.string "being unpacked!$"

Casino_EventScript_OldManScene_Text_0:
# 50 "data/scripts/juran_casino_games.pory"
	.string "I haven't set foot in here for forty\n"
	.string "years. They've changed the carpet!$"
