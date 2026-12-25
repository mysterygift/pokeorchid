#ifndef GUARD_ABYSSAL_RUINS_H
#define GUARD_ABYSSAL_RUINS_H

bool32 AbyssalRuins_TakeStep(void);
bool32 AbyssalRuins_HasLight(void);
bool32 AbyssalRuins_IsGuardian(struct ObjectEvent *object);
void AbyssalRuins_BoulderPushed(struct ObjectEvent *boulder);
void AbyssalRuins_RollSeed(void);

#endif // GUARD_ABYSSAL_RUINS_H
