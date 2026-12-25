JuranCasino_EventScript_Cassia::
# 8 "data/scripts/cassia_table.pory"
	lock
# 9 "data/scripts/cassia_table.pory"
	faceplayer
# 10 "data/scripts/cassia_table.pory"
	goto_if_set FLAG_CASSIA_TABLE_CLEARED, JuranCasino_EventScript_Cassia_2
# 13 "data/scripts/cassia_table.pory"
	msgbox JuranCasino_EventScript_Cassia_Text_1
JuranCasino_EventScript_Cassia_1:
# 15 "data/scripts/cassia_table.pory"
	msgbox JuranCasino_EventScript_Cassia_Text_2, MSGBOX_YESNO
# 16 "data/scripts/cassia_table.pory"
	compare VAR_RESULT, NO
	goto_if_eq JuranCasino_EventScript_Cassia_6
# 21 "data/scripts/cassia_table.pory"
	msgbox JuranCasino_EventScript_Cassia_Text_4
# 22 "data/scripts/cassia_table.pory"
	closemessage
# 23 "data/scripts/cassia_table.pory"
	special HealPlayerParty
# 24 "data/scripts/cassia_table.pory"
	setflag FLAG_NO_WHITEOUT
# 25 "data/scripts/cassia_table.pory"
	setvar VAR_0x8004, FALSE
# 26 "data/scripts/cassia_table.pory"
	special Tarot_StartRun
# 28 "data/scripts/cassia_table.pory"
	msgbox JuranCasino_EventScript_Cassia_Text_5
# 29 "data/scripts/cassia_table.pory"
	call JuranCasino_EventScript_TarotDeal
# 30 "data/scripts/cassia_table.pory"
	cleartrainerflag TRAINER_CROUPIER_VINCE
# 31 "data/scripts/cassia_table.pory"
	trainerbattle_no_intro TRAINER_CROUPIER_VINCE, JuranCasino_Text_VinceDefeat
# 32 "data/scripts/cassia_table.pory"
	specialvar VAR_RESULT, GetBattleOutcome
# 33 "data/scripts/cassia_table.pory"
	compare VAR_RESULT, B_OUTCOME_WON
	goto_if_ne JuranCasino_EventScript_Cassia_9
JuranCasino_EventScript_Cassia_8:
# 36 "data/scripts/cassia_table.pory"
	setvar VAR_0x8008, 100
# 37 "data/scripts/cassia_table.pory"
	call JuranCasino_EventScript_TableWin
# 39 "data/scripts/cassia_table.pory"
	msgbox JuranCasino_EventScript_Cassia_Text_6
# 40 "data/scripts/cassia_table.pory"
	call JuranCasino_EventScript_TarotDeal
# 41 "data/scripts/cassia_table.pory"
	cleartrainerflag TRAINER_CROUPIER_MAE
# 42 "data/scripts/cassia_table.pory"
	trainerbattle_no_intro TRAINER_CROUPIER_MAE, JuranCasino_Text_MaeDefeat
# 43 "data/scripts/cassia_table.pory"
	specialvar VAR_RESULT, GetBattleOutcome
# 44 "data/scripts/cassia_table.pory"
	compare VAR_RESULT, B_OUTCOME_WON
	goto_if_ne JuranCasino_EventScript_Cassia_12
JuranCasino_EventScript_Cassia_11:
# 47 "data/scripts/cassia_table.pory"
	setvar VAR_0x8008, 150
# 48 "data/scripts/cassia_table.pory"
	call JuranCasino_EventScript_TableWin
# 50 "data/scripts/cassia_table.pory"
	msgbox JuranCasino_EventScript_Cassia_Text_7
# 51 "data/scripts/cassia_table.pory"
	call JuranCasino_EventScript_TarotDeal
# 52 "data/scripts/cassia_table.pory"
	cleartrainerflag TRAINER_CROUPIER_IRIS
# 53 "data/scripts/cassia_table.pory"
	trainerbattle_no_intro TRAINER_CROUPIER_IRIS, JuranCasino_Text_IrisDefeat
# 54 "data/scripts/cassia_table.pory"
	specialvar VAR_RESULT, GetBattleOutcome
# 55 "data/scripts/cassia_table.pory"
	compare VAR_RESULT, B_OUTCOME_WON
	goto_if_ne JuranCasino_EventScript_Cassia_15
JuranCasino_EventScript_Cassia_14:
# 58 "data/scripts/cassia_table.pory"
	setvar VAR_0x8008, 200
# 59 "data/scripts/cassia_table.pory"
	call JuranCasino_EventScript_TableWin
# 62 "data/scripts/cassia_table.pory"
	msgbox JuranCasino_EventScript_Cassia_Text_8
# 63 "data/scripts/cassia_table.pory"
	setvar VAR_0x8004, TRUE
# 64 "data/scripts/cassia_table.pory"
	special Tarot_StartRun
# 65 "data/scripts/cassia_table.pory"
	call JuranCasino_EventScript_TarotDeal
# 66 "data/scripts/cassia_table.pory"
	cleartrainerflag TRAINER_CASSIA
# 67 "data/scripts/cassia_table.pory"
	trainerbattle_no_intro TRAINER_CASSIA, JuranCasino_Text_CassiaDefeat
# 68 "data/scripts/cassia_table.pory"
	specialvar VAR_RESULT, GetBattleOutcome
# 69 "data/scripts/cassia_table.pory"
	compare VAR_RESULT, B_OUTCOME_WON
	goto_if_ne JuranCasino_EventScript_Cassia_18
JuranCasino_EventScript_Cassia_17:
# 72 "data/scripts/cassia_table.pory"
	special Tarot_EndRun
# 73 "data/scripts/cassia_table.pory"
	clearflag FLAG_NO_WHITEOUT
# 74 "data/scripts/cassia_table.pory"
	special HealPlayerParty
# 75 "data/scripts/cassia_table.pory"
	setvar VAR_0x8008, 500
# 76 "data/scripts/cassia_table.pory"
	call JuranCasino_EventScript_TableWin
# 77 "data/scripts/cassia_table.pory"
	goto_if_unset FLAG_CASSIA_TABLE_CLEARED, JuranCasino_EventScript_Cassia_21
# 83 "data/scripts/cassia_table.pory"
	msgbox JuranCasino_EventScript_Cassia_Text_11
JuranCasino_EventScript_Cassia_20:
# 85 "data/scripts/cassia_table.pory"
	release
	end

JuranCasino_EventScript_Cassia_2:
# 11 "data/scripts/cassia_table.pory"
	msgbox JuranCasino_EventScript_Cassia_Text_0
	goto JuranCasino_EventScript_Cassia_1

JuranCasino_EventScript_Cassia_6:
# 17 "data/scripts/cassia_table.pory"
	msgbox JuranCasino_EventScript_Cassia_Text_3
# 18 "data/scripts/cassia_table.pory"
	release
	end

JuranCasino_EventScript_Cassia_9:
# 34 "data/scripts/cassia_table.pory"
	goto JuranCasino_EventScript_TableLost
	goto JuranCasino_EventScript_Cassia_8

JuranCasino_EventScript_Cassia_12:
# 45 "data/scripts/cassia_table.pory"
	goto JuranCasino_EventScript_TableLost
	goto JuranCasino_EventScript_Cassia_11

JuranCasino_EventScript_Cassia_15:
# 56 "data/scripts/cassia_table.pory"
	goto JuranCasino_EventScript_TableLost
	goto JuranCasino_EventScript_Cassia_14

JuranCasino_EventScript_Cassia_18:
# 70 "data/scripts/cassia_table.pory"
	goto JuranCasino_EventScript_TableLost
	goto JuranCasino_EventScript_Cassia_17

JuranCasino_EventScript_Cassia_21:
# 78 "data/scripts/cassia_table.pory"
	msgbox JuranCasino_EventScript_Cassia_Text_9
# 79 "data/scripts/cassia_table.pory"
	giveitem ITEM_LUCKY_EGG
# 80 "data/scripts/cassia_table.pory"
	setflag FLAG_CASSIA_TABLE_CLEARED
# 81 "data/scripts/cassia_table.pory"
	msgbox JuranCasino_EventScript_Cassia_Text_10
	goto JuranCasino_EventScript_Cassia_20


JuranCasino_EventScript_TarotDeal::
# 91 "data/scripts/cassia_table.pory"
	message JuranCasino_EventScript_TarotDeal_Text_0
# 92 "data/scripts/cassia_table.pory"
	waitmessage
# 93 "data/scripts/cassia_table.pory"
	special Tarot_FieldDeal
# 94 "data/scripts/cassia_table.pory"
	waitstate
# 95 "data/scripts/cassia_table.pory"
	msgbox JuranCasino_EventScript_TarotDeal_Text_1
# 96 "data/scripts/cassia_table.pory"
	compare VAR_0x8005, TRUE
	goto_if_eq JuranCasino_EventScript_TarotDeal_2
JuranCasino_EventScript_TarotDeal_1:
# 100 "data/scripts/cassia_table.pory"
	special Tarot_FieldEndDeal
# 101 "data/scripts/cassia_table.pory"
	closemessage
	return

JuranCasino_EventScript_TarotDeal_2:
# 97 "data/scripts/cassia_table.pory"
	special Tarot_FieldTurnOthers
# 98 "data/scripts/cassia_table.pory"
	msgbox JuranCasino_EventScript_TarotDeal_Text_2
	goto JuranCasino_EventScript_TarotDeal_1


JuranCasino_EventScript_TableWin::
# 107 "data/scripts/cassia_table.pory"
	checkitem ITEM_COIN_CASE
# 108 "data/scripts/cassia_table.pory"
	compare VAR_RESULT, TRUE
	goto_if_eq JuranCasino_EventScript_TableWin_2
JuranCasino_EventScript_TableWin_1:
# 115 "data/scripts/cassia_table.pory"
	special HealPlayerParty
	return

JuranCasino_EventScript_TableWin_2:
# 109 "data/scripts/cassia_table.pory"
	buffernumberstring STR_VAR_1, VAR_0x8008
# 110 "data/scripts/cassia_table.pory"
	addcoins VAR_0x8008
# 111 "data/scripts/cassia_table.pory"
	playse SE_SHOP
# 112 "data/scripts/cassia_table.pory"
	msgbox JuranCasino_EventScript_TableWin_Text_0
# 113 "data/scripts/cassia_table.pory"
	closemessage
	goto JuranCasino_EventScript_TableWin_1


JuranCasino_EventScript_TableLost::
# 120 "data/scripts/cassia_table.pory"
	special Tarot_EndRun
# 121 "data/scripts/cassia_table.pory"
	clearflag FLAG_NO_WHITEOUT
# 122 "data/scripts/cassia_table.pory"
	special HealPlayerParty
# 123 "data/scripts/cassia_table.pory"
	msgbox JuranCasino_EventScript_TableLost_Text_0
# 124 "data/scripts/cassia_table.pory"
	release
	end


JuranCasino_Office_EventScript_Croupier::
# 129 "data/scripts/cassia_table.pory"
	msgbox JuranCasino_Office_EventScript_Croupier_Text_0, MSGBOX_NPC
	end


JuranCasino_EventScript_Cassia_Text_0:
# 11 "data/scripts/cassia_table.pory"
	.string "Cassia: Back for another reading? The\n"
	.string "cards have been restless all evening.$"

JuranCasino_EventScript_Cassia_Text_1:
# 13 "data/scripts/cassia_table.pory"
	.string "Cassia: Oh, it's you. I had a feeling\n"
	.string "you'd turn up.\p"
	.string "The city asked me to look after the\n"
	.string "casino. I said yes, so long as I could\l"
	.string "keep a table of my own.\p"
	.string "Three of my croupiers, then me. Before\n"
	.string "each battle I deal, and you turn over a\l"
	.string "card. Whatever it says holds for both\l"
	.string "of us.\p"
	.string "The cards don't stay put, mind. Every so\n"
	.string "often, I deal again.$"

JuranCasino_EventScript_Cassia_Text_2:
# 15 "data/scripts/cassia_table.pory"
	.string "Cassia: Shall we play?$"

JuranCasino_EventScript_Cassia_Text_3:
# 17 "data/scripts/cassia_table.pory"
	.string "Cassia: Another time, then. The cards\n"
	.string "will keep.$"

JuranCasino_EventScript_Cassia_Text_4:
# 21 "data/scripts/cassia_table.pory"
	.string "Cassia: Let me see to your Pokémon\n"
	.string "first.$"

JuranCasino_EventScript_Cassia_Text_5:
# 28 "data/scripts/cassia_table.pory"
	.string "Croupier Vince: Good evening. I'll be\n"
	.string "your first opponent. Madam deals.$"

JuranCasino_EventScript_Cassia_Text_6:
# 39 "data/scripts/cassia_table.pory"
	.string "Croupier Mae: Still standing? Lovely.\n"
	.string "Let's see what she turns up for us.$"

JuranCasino_EventScript_Cassia_Text_7:
# 50 "data/scripts/cassia_table.pory"
	.string "Croupier Iris: I'm the last of the\n"
	.string "staff. After me, it's Madam herself.$"

JuranCasino_EventScript_Cassia_Text_8:
# 62 "data/scripts/cassia_table.pory"
	.string "Cassia: Just you and me, then. I'll deal\n"
	.string "for us both.\p"
	.string "Pick carefully. Or don't. It hardly ever\n"
	.string "matters.$"

JuranCasino_EventScript_Cassia_Text_9:
# 78 "data/scripts/cassia_table.pory"
	.string "Cassia: Oh, my. Every card, and every\n"
	.string "one of them yours.\p"
	.string "This was put by for whoever reached the\n"
	.string "end. I never said which of you it would\l"
	.string "be.$"

JuranCasino_EventScript_Cassia_Text_10:
# 81 "data/scripts/cassia_table.pory"
	.string "Cassia: Come back whenever you like.\n"
	.string "I'll shuffle harder next time.$"

JuranCasino_EventScript_Cassia_Text_11:
# 83 "data/scripts/cassia_table.pory"
	.string "Cassia: Again? I'll have to shuffle\n"
	.string "harder.$"

JuranCasino_EventScript_TarotDeal_Text_0:
# 91 "data/scripts/cassia_table.pory"
	.string "Cassia: Which card speaks to you?$"

JuranCasino_EventScript_TarotDeal_Text_1:
# 95 "data/scripts/cassia_table.pory"
	.string "Cassia: Ahh… {STR_VAR_1}.\p"
	.string "{STR_VAR_2}$"

JuranCasino_EventScript_TarotDeal_Text_2:
# 98 "data/scripts/cassia_table.pory"
	.string "Cassia turned over {STR_VAR_3} too.$"

JuranCasino_EventScript_TableWin_Text_0:
# 112 "data/scripts/cassia_table.pory"
	.string "{PLAYER} won {STR_VAR_1} coins!$"

JuranCasino_EventScript_TableLost_Text_0:
# 123 "data/scripts/cassia_table.pory"
	.string "Cassia: Not your card today, I'm afraid.\n"
	.string "I've seen to your Pokémon.\p"
	.string "Come back when your luck turns. It\n"
	.string "always does, sooner or later.$"

JuranCasino_Office_EventScript_Croupier_Text_0:
# 129 "data/scripts/cassia_table.pory"
	.string "Croupier: Madam Cassia runs the table.\n"
	.string "Speak to her at the desk if you'd like a\l"
	.string "game.$"

JuranCasino_Text_VinceDefeat::
# 133 "data/scripts/cassia_table.pory"
	.string "Well played. The house bows.$"

JuranCasino_Text_MaeDefeat::
# 137 "data/scripts/cassia_table.pory"
	.string "Oh, the cards liked you more.$"

JuranCasino_Text_IrisDefeat::
# 141 "data/scripts/cassia_table.pory"
	.string "Go on, then. She's waiting.$"

JuranCasino_Text_CassiaDefeat::
# 145 "data/scripts/cassia_table.pory"
	.string "Oh… I didn't see that one coming.$"
