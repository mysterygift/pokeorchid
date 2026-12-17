DesalinationPlant_MembraneHall_MapScripts::
	.byte 0


DesalinationPlant_MembraneHall_EventScript_Scientist::
# 5 "data/maps/DesalinationPlant_MembraneHall/scripts.pory"
	msgbox DesalinationPlant_MembraneHall_EventScript_Scientist_Text_0, MSGBOX_NPC
	return


DesalinationPlant_MembraneHall_EventScript_Engineer::
# 9 "data/maps/DesalinationPlant_MembraneHall/scripts.pory"
	lock
# 10 "data/maps/DesalinationPlant_MembraneHall/scripts.pory"
	faceplayer
# 11 "data/maps/DesalinationPlant_MembraneHall/scripts.pory"
	goto_if_set FLAG_DESALINATION_RECEIVED_BIG_PEARL, DesalinationPlant_MembraneHall_EventScript_Engineer_2
# 16 "data/maps/DesalinationPlant_MembraneHall/scripts.pory"
	msgbox DesalinationPlant_MembraneHall_EventScript_Engineer_Text_1
# 17 "data/maps/DesalinationPlant_MembraneHall/scripts.pory"
	giveitem ITEM_BIG_PEARL
# 18 "data/maps/DesalinationPlant_MembraneHall/scripts.pory"
	compare VAR_RESULT, FALSE
	goto_if_eq DesalinationPlant_MembraneHall_EventScript_Engineer_5
# 23 "data/maps/DesalinationPlant_MembraneHall/scripts.pory"
	setflag FLAG_DESALINATION_RECEIVED_BIG_PEARL
# 24 "data/maps/DesalinationPlant_MembraneHall/scripts.pory"
	release
	return

DesalinationPlant_MembraneHall_EventScript_Engineer_2:
# 12 "data/maps/DesalinationPlant_MembraneHall/scripts.pory"
	msgbox DesalinationPlant_MembraneHall_EventScript_Engineer_Text_0
# 13 "data/maps/DesalinationPlant_MembraneHall/scripts.pory"
	release
	end

DesalinationPlant_MembraneHall_EventScript_Engineer_5:
# 19 "data/maps/DesalinationPlant_MembraneHall/scripts.pory"
	msgbox DesalinationPlant_MembraneHall_EventScript_Engineer_Text_2
# 20 "data/maps/DesalinationPlant_MembraneHall/scripts.pory"
	release
	end


DesalinationPlant_MembraneHall_EventScript_SchoolKid::
# 28 "data/maps/DesalinationPlant_MembraneHall/scripts.pory"
	msgbox DesalinationPlant_MembraneHall_EventScript_SchoolKid_Text_0, MSGBOX_NPC
	return


DesalinationPlant_MembraneHall_EventScript_OldMan::
# 32 "data/maps/DesalinationPlant_MembraneHall/scripts.pory"
	msgbox DesalinationPlant_MembraneHall_EventScript_OldMan_Text_0, MSGBOX_NPC
	return


DesalinationPlant_MembraneHall_EventScript_Pourer::
# 36 "data/maps/DesalinationPlant_MembraneHall/scripts.pory"
	lock
# 37 "data/maps/DesalinationPlant_MembraneHall/scripts.pory"
	faceplayer
# 38 "data/maps/DesalinationPlant_MembraneHall/scripts.pory"
	msgbox DesalinationPlant_MembraneHall_EventScript_Pourer_Text_0
# 39 "data/maps/DesalinationPlant_MembraneHall/scripts.pory"
	closemessage
# 40 "data/maps/DesalinationPlant_MembraneHall/scripts.pory"
	call Common_EventScript_OutOfCenterPartyHeal
# 41 "data/maps/DesalinationPlant_MembraneHall/scripts.pory"
	msgbox DesalinationPlant_MembraneHall_EventScript_Pourer_Text_1
# 42 "data/maps/DesalinationPlant_MembraneHall/scripts.pory"
	release
	return


DesalinationPlant_MembraneHall_EventScript_Console::
# 46 "data/maps/DesalinationPlant_MembraneHall/scripts.pory"
	msgbox DesalinationPlant_MembraneHall_EventScript_Console_Text_0, MSGBOX_SIGN
	return


DesalinationPlant_MembraneHall_EventScript_CutOpenTube::
# 50 "data/maps/DesalinationPlant_MembraneHall/scripts.pory"
	msgbox DesalinationPlant_MembraneHall_EventScript_CutOpenTube_Text_0, MSGBOX_SIGN
	return


DesalinationPlant_MembraneHall_EventScript_Scientist_Text_0:
# 5 "data/maps/DesalinationPlant_MembraneHall/scripts.pory"
	.string "The pumps push the sea through these\n"
	.string "tubes. The fresh water gets through\l"
	.string "the skin inside, and the salt doesn't.\p"
	.string "That's all there is to it! No fire, no\n"
	.string "steam. Senoko's wind does the pushing.$"

DesalinationPlant_MembraneHall_EventScript_Engineer_Text_0:
# 12 "data/maps/DesalinationPlant_MembraneHall/scripts.pory"
	.string "Yesterday it was a boot. I kept the\n"
	.string "boot.$"

DesalinationPlant_MembraneHall_EventScript_Engineer_Text_1:
# 16 "data/maps/DesalinationPlant_MembraneHall/scripts.pory"
	.string "You wouldn't believe what comes up the\n"
	.string "pipe. This was stuck in the intake this\l"
	.string "morning. You have it!$"

DesalinationPlant_MembraneHall_EventScript_Engineer_Text_2:
# 19 "data/maps/DesalinationPlant_MembraneHall/scripts.pory"
	.string "Your Bag's full! I'll put it on the shelf,\n"
	.string "next to the boot.$"

DesalinationPlant_MembraneHall_EventScript_SchoolKid_Text_0:
# 28 "data/maps/DesalinationPlant_MembraneHall/scripts.pory"
	.string "We had to pick our favourite tube.\n"
	.string "Mine's that one. No, that one!$"

DesalinationPlant_MembraneHall_EventScript_OldMan_Text_0:
# 32 "data/maps/DesalinationPlant_MembraneHall/scripts.pory"
	.string "I queued for water when I was a boy. Now\n"
	.string "it comes out of one of these. I've read\l"
	.string "the sign three times!$"

DesalinationPlant_MembraneHall_EventScript_Pourer_Text_0:
# 38 "data/maps/DesalinationPlant_MembraneHall/scripts.pory"
	.string "This is the good end! Have a glass,\n"
	.string "fresh out of the sea. One for each of\l"
	.string "your Pokémon, too.$"

DesalinationPlant_MembraneHall_EventScript_Pourer_Text_1:
# 41 "data/maps/DesalinationPlant_MembraneHall/scripts.pory"
	.string "You can't taste the sea at all, can you?\n"
	.string "I check every hour. It's a hard job.$"

DesalinationPlant_MembraneHall_EventScript_Console_Text_0:
# 46 "data/maps/DesalinationPlant_MembraneHall/scripts.pory"
	.string "SEA IN: PLENTY.\n"
	.string "MEMBRANES: FINE.\p"
	.string "WATER OUT: PLENTY.\n"
	.string "BOILERS: NONE.$"

DesalinationPlant_MembraneHall_EventScript_CutOpenTube_Text_0:
# 50 "data/maps/DesalinationPlant_MembraneHall/scripts.pory"
	.string "WHAT'S IN A TUBE?\n"
	.string "A case, a membrane rolled up tight, and a\l"
	.string "pipe down the middle for the clean\l"
	.string "water.$"
