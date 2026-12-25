#ifndef DATA_OVL1_F_OVL1_F_H
#define DATA_OVL1_F_OVL1_F_H
struct LevelActor;
struct WeaponFireState;
extern void Weapon_EnterChargeStateWithCues(struct Player *actor, struct WeaponFireState *fireState);
extern void Weapon_SetDelayAndRequestAlternateFireState(void *actor, struct Shared_Particle *particle);
extern void Weapon_UpdateSpecialFireAndAmmo(void *weaponActor, void *attack);
extern void Weaponai_ToggleFiringModeWithAmmoCheck(struct LevelActor *actor, struct WeaponFireState *fireState);
extern void Weaponai_TryEnterAlternateFireState(struct LevelActor *actor, void *attack);
extern void Weaponai_TryEnterAmmoCostState(struct LevelActor *actor, struct WeaponFireState *fireState);
extern void Weaponai_UpdateAnimatedFiringMode(struct LevelActor *actor, struct WeaponFireState *fireState);
extern void Weaponai_UpdateSpinAndRepeatCue(struct LevelActor *actor, struct WeaponFireState *attack);
#endif
