Cutscene_EventScript_Start::
# 8 "data/scripts/cutscene.pory"
	lockall
# 9 "data/scripts/cutscene.pory"
	special UnfreezeObjectsKeepLock
# 10 "data/scripts/cutscene.pory"
	special SpawnCameraObject
# 11 "data/scripts/cutscene.pory"
	special TextAutoScrollOn
	return


Cutscene_EventScript_Read::
# 17 "data/scripts/cutscene.pory"
	waitmessage
# 18 "data/scripts/cutscene.pory"
	delay 150
	return


Cutscene_EventScript_Finish::
# 24 "data/scripts/cutscene.pory"
	waitmovement LOCALID_CAMERA
# 25 "data/scripts/cutscene.pory"
	closemessage
# 26 "data/scripts/cutscene.pory"
	special TextAutoScrollOff
	return

