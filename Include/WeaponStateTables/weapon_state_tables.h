#ifndef WEAPON_STATE_TABLES_WEAPON_STATE_TABLES_H
#define WEAPON_STATE_TABLES_WEAPON_STATE_TABLES_H
struct WeaponEventSource;
struct WeaponFireState;
struct LevelActor;
struct Shared_Actor;
#include "Data/WeaponCallbacks/weapon_fire_state_table.h"

/**
 * Each weapon tries its own entries before walking the next table.
 * @behavior A weapon looks up its fire, alternate fire, ammo and charge states in the tables of this record.
 */
typedef struct WeaponStateScriptTable {
    WEAPON_STATE_TABLE(4) toggleFire;
    WEAPON_STATE_TABLE(3) animatedFire;
    WEAPON_STATE_TABLE(2) heldFire;
    WEAPON_STATE_TABLE(4) ammoCost;
    WEAPON_STATE_TABLE(3) alternateFire;
    WEAPON_STATE_TABLE(3) specialFire;
    WEAPON_STATE_TABLE(4) alternateAmmo;
    WEAPON_STATE_TABLE(2) alternateTrigger;
    float releaseSpinRate;
    WEAPON_STATE_TABLE(4) chargedAlternate;
    WEAPON_STATE_TABLE(3) forceMarker;
    void *initialize;
    void *reserved;
} WeaponStateScriptTable;
extern WeaponStateScriptTable g_weaponStateScripts;
extern void Weapon_ApproachSpinPhaseAndRelease(void *actor, struct WeaponFireState *fireState);
extern void Weapon_InitializeFireStateCallbacks(void *actor, void *fireState);
extern void Weapon_RequestReleaseOnEnabledEvent(void *a, struct WeaponEventSource *b);
extern void Weapon_UpdateAlternateTriggerCompletion(struct LevelActor *actor, struct WeaponFireState *fireState);
extern void Weaponai_TryEnterAlternateAmmoMode(struct Shared_Actor *actor, struct WeaponFireState *fireState);
extern void Weaponai_TryEnterChargedAlternateMode(struct Shared_Actor *actor, struct WeaponFireState *fireState);
extern void Weaponai_UpdateForceMarkerTrigger(struct Shared_Actor *actor, struct WeaponFireState *attack);
extern unsigned short g_weaponAmmoRequirementPairs[120][2];
extern void Weaponai_SettleSpinToThirdTurn(struct Shared_Actor *actor, struct WeaponFireState *fireState);
#endif
