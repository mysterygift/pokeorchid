#ifndef GUARD_INKA_GYM_H
#define GUARD_INKA_GYM_H

// Orchid: Inka City Gym, src/inka_gym.c. All of these do nothing outside the Gym's four halls.
u32 InkaGym_Collision(struct ObjectEvent *obj, s16 x, s16 y);                    // 0 = the map decides, 1 = free, 2 = blocked
bool32 InkaGym_Elevation(struct ObjectEvent *obj);                               // TRUE if the walker's height was settled here
u32 InkaGym_Behavior(struct ObjectEvent *obj, s16 x, s16 y, u32 behavior);       // what the player really stands on
bool32 InkaGym_TryRide(void);                                                    // after a step: onto a platform?

#endif // GUARD_INKA_GYM_H
