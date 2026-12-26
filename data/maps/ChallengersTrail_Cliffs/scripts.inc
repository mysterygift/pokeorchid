ChallengersTrail_Cliffs_MapScripts::
	.byte 0


ChallengersTrail_EventScript_Chain::
# 5 "data/maps/ChallengersTrail_Cliffs/scripts.pory"
	lockall
# 6 "data/maps/ChallengersTrail_Cliffs/scripts.pory"
	msgbox ChallengersTrail_EventScript_Chain_Text_0, MSGBOX_YESNO
# 7 "data/maps/ChallengersTrail_Cliffs/scripts.pory"
	compare VAR_RESULT, NO
	goto_if_eq ChallengersTrail_EventScript_Chain_2
# 11 "data/maps/ChallengersTrail_Cliffs/scripts.pory"
	closemessage
# 12 "data/maps/ChallengersTrail_Cliffs/scripts.pory"
	setfieldeffectargument 0, ROCK_CLIMB_CHAIN
# 13 "data/maps/ChallengersTrail_Cliffs/scripts.pory"
	dofieldeffect FLDEFF_USE_ROCK_CLIMB
# 14 "data/maps/ChallengersTrail_Cliffs/scripts.pory"
	waitstate
# 15 "data/maps/ChallengersTrail_Cliffs/scripts.pory"
	releaseall
	return

ChallengersTrail_EventScript_Chain_2:
# 8 "data/maps/ChallengersTrail_Cliffs/scripts.pory"
	releaseall
	end


ChallengersTrail_Cliffs_EventScript_Bakar::
# 19 "data/maps/ChallengersTrail_Cliffs/scripts.pory"
	trainerbattle_single TRAINER_BAKAR_TRAIL, ChallengersTrail_Cliffs_Text_BakarIntro, ChallengersTrail_Cliffs_Text_BakarDefeat
# 20 "data/maps/ChallengersTrail_Cliffs/scripts.pory"
	msgbox ChallengersTrail_Cliffs_EventScript_Bakar_Text_0, MSGBOX_AUTOCLOSE
	end


ChallengersTrail_Cliffs_EventScript_Razak::
# 33 "data/maps/ChallengersTrail_Cliffs/scripts.pory"
	trainerbattle_single TRAINER_RAZAK_TRAIL, ChallengersTrail_Cliffs_Text_RazakIntro, ChallengersTrail_Cliffs_Text_RazakDefeat
# 34 "data/maps/ChallengersTrail_Cliffs/scripts.pory"
	msgbox ChallengersTrail_Cliffs_EventScript_Razak_Text_0, MSGBOX_AUTOCLOSE
	end


ChallengersTrail_Cliffs_EventScript_Yusof::
# 47 "data/maps/ChallengersTrail_Cliffs/scripts.pory"
	trainerbattle_single TRAINER_YUSOF_TRAIL, ChallengersTrail_Cliffs_Text_YusofIntro, ChallengersTrail_Cliffs_Text_YusofDefeat
# 48 "data/maps/ChallengersTrail_Cliffs/scripts.pory"
	msgbox ChallengersTrail_Cliffs_EventScript_Yusof_Text_0, MSGBOX_AUTOCLOSE
	end


ChallengersTrail_Cliffs_EventScript_Teo::
# 61 "data/maps/ChallengersTrail_Cliffs/scripts.pory"
	trainerbattle_single TRAINER_TEO_TRAIL, ChallengersTrail_Cliffs_Text_TeoIntro, ChallengersTrail_Cliffs_Text_TeoDefeat
# 62 "data/maps/ChallengersTrail_Cliffs/scripts.pory"
	msgbox ChallengersTrail_Cliffs_EventScript_Teo_Text_0, MSGBOX_AUTOCLOSE
	end


ChallengersTrail_Cliffs_EventScript_Darius::
# 75 "data/maps/ChallengersTrail_Cliffs/scripts.pory"
	trainerbattle_single TRAINER_DARIUS_TRAIL, ChallengersTrail_Cliffs_Text_DariusIntro, ChallengersTrail_Cliffs_Text_DariusDefeat
# 76 "data/maps/ChallengersTrail_Cliffs/scripts.pory"
	msgbox ChallengersTrail_Cliffs_EventScript_Darius_Text_0, MSGBOX_AUTOCLOSE
	end


ChallengersTrail_Cliffs_EventScript_Nur::
# 89 "data/maps/ChallengersTrail_Cliffs/scripts.pory"
	trainerbattle_single TRAINER_NUR_TRAIL, ChallengersTrail_Cliffs_Text_NurIntro, ChallengersTrail_Cliffs_Text_NurDefeat
# 90 "data/maps/ChallengersTrail_Cliffs/scripts.pory"
	msgbox ChallengersTrail_Cliffs_EventScript_Nur_Text_0, MSGBOX_AUTOCLOSE
	end


ChallengersTrail_Cliffs_EventScript_Celeste::
# 103 "data/maps/ChallengersTrail_Cliffs/scripts.pory"
	trainerbattle_single TRAINER_CELESTE_TRAIL, ChallengersTrail_Cliffs_Text_CelesteIntro, ChallengersTrail_Cliffs_Text_CelesteDefeat
# 104 "data/maps/ChallengersTrail_Cliffs/scripts.pory"
	msgbox ChallengersTrail_Cliffs_EventScript_Celeste_Text_0, MSGBOX_AUTOCLOSE
	end


ChallengersTrail_Cliffs_EventScript_Route1::
# 119 "data/maps/ChallengersTrail_Cliffs/scripts.pory"
	msgbox ChallengersTrail_Cliffs_EventScript_Route1_Text_0, MSGBOX_NPC
	return


ChallengersTrail_EventScript_Chain_Text_0:
# 6 "data/maps/ChallengersTrail_Cliffs/scripts.pory"
	.string "A chain is bolted into the rock. The\n"
	.string "League put these here for challengers.\p"
	.string "Climb it?$"

ChallengersTrail_Cliffs_EventScript_Bakar_Text_0:
# 20 "data/maps/ChallengersTrail_Cliffs/scripts.pory"
	.string "Take the steps on the right. The chains\n"
	.string "are for later, when the ledges run out.$"

ChallengersTrail_Cliffs_EventScript_Razak_Text_0:
# 34 "data/maps/ChallengersTrail_Cliffs/scripts.pory"
	.string "Hand over hand on those chains. Never\n"
	.string "look down. That's my training.$"

ChallengersTrail_Cliffs_EventScript_Yusof_Text_0:
# 48 "data/maps/ChallengersTrail_Cliffs/scripts.pory"
	.string "The cave on the next ledge goes right\n"
	.string "through the mountain. It's the only way\l"
	.string "past the overhang.$"

ChallengersTrail_Cliffs_EventScript_Teo_Text_0:
# 62 "data/maps/ChallengersTrail_Cliffs/scripts.pory"
	.string "Plenty of Trainers turn back at this\n"
	.string "ledge. You're not one of them.$"

ChallengersTrail_Cliffs_EventScript_Darius_Text_0:
# 76 "data/maps/ChallengersTrail_Cliffs/scripts.pory"
	.string "The League bolted those chains in\n"
	.string "years ago. They're rusty, but they hold.$"

ChallengersTrail_Cliffs_EventScript_Nur_Text_0:
# 90 "data/maps/ChallengersTrail_Cliffs/scripts.pory"
	.string "Mind that little ledge over the chain.\n"
	.string "Someone dropped something up there.$"

ChallengersTrail_Cliffs_EventScript_Celeste_Text_0:
# 104 "data/maps/ChallengersTrail_Cliffs/scripts.pory"
	.string "The cave at the top comes out by\n"
	.string "Victory Village. Rest there before the\l"
	.string "League.$"

ChallengersTrail_Cliffs_EventScript_Route1_Text_0:
# 119 "data/maps/ChallengersTrail_Cliffs/scripts.pory"
	.string "Halfway there. Don't look down!$"

ChallengersTrail_Cliffs_Text_BakarIntro::
# 24 "data/maps/ChallengersTrail_Cliffs/scripts.pory"
	.string "Up there is the League. Up here is me!$"

ChallengersTrail_Cliffs_Text_BakarDefeat::
# 28 "data/maps/ChallengersTrail_Cliffs/scripts.pory"
	.string "Ho! You've legs for this climb.$"

ChallengersTrail_Cliffs_Text_RazakIntro::
# 38 "data/maps/ChallengersTrail_Cliffs/scripts.pory"
	.string "I train on this ledge every morning.\n"
	.string "You're in my spot!$"

ChallengersTrail_Cliffs_Text_RazakDefeat::
# 42 "data/maps/ChallengersTrail_Cliffs/scripts.pory"
	.string "Fine, fine. Share the ledge.$"

ChallengersTrail_Cliffs_Text_YusofIntro::
# 52 "data/maps/ChallengersTrail_Cliffs/scripts.pory"
	.string "My birds fly to the top in a minute.\n"
	.string "You'll take all day!$"

ChallengersTrail_Cliffs_Text_YusofDefeat::
# 56 "data/maps/ChallengersTrail_Cliffs/scripts.pory"
	.string "Grounded, all of them.$"

ChallengersTrail_Cliffs_Text_TeoIntro::
# 66 "data/maps/ChallengersTrail_Cliffs/scripts.pory"
	.string "Halfway up, and the wind starts to bite.\n"
	.string "Are you sure about this?$"

ChallengersTrail_Cliffs_Text_TeoDefeat::
# 70 "data/maps/ChallengersTrail_Cliffs/scripts.pory"
	.string "Steady hands. Good.$"

ChallengersTrail_Cliffs_Text_DariusIntro::
# 80 "data/maps/ChallengersTrail_Cliffs/scripts.pory"
	.string "You came through the mountain? Then\n"
	.string "you've earned a proper battle.$"

ChallengersTrail_Cliffs_Text_DariusDefeat::
# 84 "data/maps/ChallengersTrail_Cliffs/scripts.pory"
	.string "That's the kind of team that reaches\n"
	.string "the top.$"

ChallengersTrail_Cliffs_Text_NurIntro::
# 94 "data/maps/ChallengersTrail_Cliffs/scripts.pory"
	.string "This ledge is barely a foot wide. One\n"
	.string "wrong step and you're off!$"

ChallengersTrail_Cliffs_Text_NurDefeat::
# 98 "data/maps/ChallengersTrail_Cliffs/scripts.pory"
	.string "I kept my footing, at least.$"

ChallengersTrail_Cliffs_Text_CelesteIntro::
# 108 "data/maps/ChallengersTrail_Cliffs/scripts.pory"
	.string "Last ledge before the top. I won't let\n"
	.string "you past easily.$"

ChallengersTrail_Cliffs_Text_CelesteDefeat::
# 112 "data/maps/ChallengersTrail_Cliffs/scripts.pory"
	.string "Go on, then. The last cave is yours.$"
