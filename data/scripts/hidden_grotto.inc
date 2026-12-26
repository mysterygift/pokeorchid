@ Orchid G18: Hidden Grottos (src/hidden_grotto.c). Pressing A at a darker seam between two trees.
EventScript_HiddenGrotto::
	lockall
	special HiddenGrotto_BufferText
	msgbox gStringVar4, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, EventScript_HiddenGrotto_Stay
	closemessage
	playse SE_M_SAND_ATTACK
	special HiddenGrotto_Warp
	waitstate
	end

EventScript_HiddenGrotto_Stay::
	releaseall
	end
