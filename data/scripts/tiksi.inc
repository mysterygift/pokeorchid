Tiksi_EventScript_Handholds::
# 6 "data/scripts/tiksi.pory"
	specialvar VAR_RESULT, ClimbRace_IsOn
# 7 "data/scripts/tiksi.pory"
	compare VAR_RESULT, TRUE
	goto_if_eq Tiksi_EventScript_Handholds_2
# 13 "data/scripts/tiksi.pory"
	lockall
# 14 "data/scripts/tiksi.pory"
	goto_if_unset FLAG_TIKSI_LENT_SNEASLER, Tiksi_EventScript_Handholds_5
# 19 "data/scripts/tiksi.pory"
	msgbox Tiksi_EventScript_Handholds_Text_1, MSGBOX_YESNO
# 20 "data/scripts/tiksi.pory"
	compare VAR_RESULT, NO
	goto_if_eq Tiksi_EventScript_Handholds_8
# 24 "data/scripts/tiksi.pory"
	closemessage
# 25 "data/scripts/tiksi.pory"
	setfieldeffectargument 0, ROCK_CLIMB_LENT_SNEASLER
# 26 "data/scripts/tiksi.pory"
	dofieldeffect FLDEFF_USE_ROCK_CLIMB
# 27 "data/scripts/tiksi.pory"
	waitstate
# 28 "data/scripts/tiksi.pory"
	releaseall
	return

Tiksi_EventScript_Handholds_2:
# 8 "data/scripts/tiksi.pory"
	setfieldeffectargument 0, ROCK_CLIMB_LENT_SNEASLER
# 9 "data/scripts/tiksi.pory"
	dofieldeffect FLDEFF_USE_ROCK_CLIMB
# 10 "data/scripts/tiksi.pory"
	waitstate
	end

Tiksi_EventScript_Handholds_5:
# 15 "data/scripts/tiksi.pory"
	msgbox Tiksi_EventScript_Handholds_Text_0
# 16 "data/scripts/tiksi.pory"
	releaseall
	end

Tiksi_EventScript_Handholds_8:
# 21 "data/scripts/tiksi.pory"
	releaseall
	end


Tiksi_EventScript_Handholds_Text_0:
# 15 "data/scripts/tiksi.pory"
	.string "Handholds are worn into the rock, too\n"
	.string "far apart for you. Something with long\l"
	.string "claws could climb them.$"

Tiksi_EventScript_Handholds_Text_1:
# 19 "data/scripts/tiksi.pory"
	.string "Handholds are worn into the rock. Call\n"
	.string "Bram's Sneasler and climb?$"
