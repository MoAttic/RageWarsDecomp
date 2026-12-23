#ifndef WEAPONS_WEAPON_CHARGE_LATCH_H
#define WEAPONS_WEAPON_CHARGE_LATCH_H
#include "Common/measured_storage.h"
#include "Weapons/weapon_mode_origin.h"
/* Measured 4-byte access at 0x1D8; storage view, complete object unknown. */

/**
 * Measured 4-byte access at 0x124; storage view, complete object unknown.
 * @behavior Weapon charge code reads the charge value through this layout.
 */
struct WeaponChargeAccumulatorView { unsigned char padding[292]; f32 value; };
/* Measured 4-byte access at 0x128; storage view, complete object unknown. */
/* Measured 4-byte access at 0x698; storage view, complete object unknown. */

/* Measured 4-byte access at 0x168; storage view, complete object unknown. */

/**
 * Measured 1-byte access at 0xCB; storage view, complete object unknown.
 * @behavior Weapon charge code reads the fire latch byte through this layout.
 */
struct WeaponFireLatchView { unsigned char padding[203]; s8 value; };
/* Measured 4-byte access at 0x13C; storage view, complete object unknown. */

#endif
