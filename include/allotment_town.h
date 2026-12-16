#ifndef GUARD_ALLOTMENT_TOWN_H
#define GUARD_ALLOTMENT_TOWN_H

void CB2_OpenPitch(void);

// callnative
void Allotment_CheckPitch(void);
void Allotment_OpenPitch(void);
void Allotment_ClosePitch(void);
void Allotment_CallCustomer(void);
void Allotment_HearCustomer(void);
void Allotment_ServeCustomer(void);
void Allotment_ShowTakings(void);
void Allotment_HideTakings(void);
void Allotment_GetTakings(void);
void Allotment_CheckPackUp(void);
void Allotment_CheckFestival(void);
void Allotment_CountStakesToGo(void);
void Allotment_HoldFestival(void);
void Allotment_IsShieldOwed(void);
void Allotment_GetShow(void);
void Allotment_JudgeShow(void);
void Allotment_Scoop(void);
void Allotment_StopScooping(void);

#endif // GUARD_ALLOTMENT_TOWN_H
