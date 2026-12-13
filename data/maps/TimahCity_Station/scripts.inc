TimahCity_Station_MapScripts::
	.byte 0


TimahCity_Station_DrinksVendingMachine::
# 4 "data/maps/TimahCity_Station/scripts.pory"
	goto Common_EventScript_DrinksVendingMachine
	return


TimahCity_Station_TicketMan::
# 8 "data/maps/TimahCity_Station/scripts.pory"
	lock
# 9 "data/maps/TimahCity_Station/scripts.pory"
	faceplayer
# 10 "data/maps/TimahCity_Station/scripts.pory"
	msgbox TimahCity_Station_TicketMan_Text_0
# 11 "data/maps/TimahCity_Station/scripts.pory"
	closemessage
# 12 "data/maps/TimahCity_Station/scripts.pory"
	applymovement LOCALID_TICKET_MAN, TimahCity_Station_TicketMan_Movement_0
# 13 "data/maps/TimahCity_Station/scripts.pory"
	waitmovement 0
# 14 "data/maps/TimahCity_Station/scripts.pory"
	release
	end


TimahCity_Station_TimeGuy::
# 19 "data/maps/TimahCity_Station/scripts.pory"
	msgbox TimahCity_Station_TimeGuy_Text_0, MSGBOX_NPC
	return


TimahCity_Station_Woman::
# 23 "data/maps/TimahCity_Station/scripts.pory"
	msgbox TimahCity_Station_Woman_Text_0, MSGBOX_NPC
	return


# 12 "data/maps/TimahCity_Station/scripts.pory"
TimahCity_Station_TicketMan_Movement_0:
# 12 "data/maps/TimahCity_Station/scripts.pory"
	face_up
	step_end

TimahCity_Station_TicketMan_Text_0:
# 10 "data/maps/TimahCity_Station/scripts.pory"
	.string "But please, I left my Rail Card on the\n"
	.string "train…$"

TimahCity_Station_TimeGuy_Text_0:
# 19 "data/maps/TimahCity_Station/scripts.pory"
	.string "My train to Changu City is late again…\n"
	.string "Larry won't be happy.$"

TimahCity_Station_Woman_Text_0:
# 23 "data/maps/TimahCity_Station/scripts.pory"
	.string "I came all the way to Timah City just to\n"
	.string "see Hana's famous orchids.$"
