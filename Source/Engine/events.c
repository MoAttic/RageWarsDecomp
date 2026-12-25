#include "Common/output.h"
#include "System/contact_effect.h"
#include "Engine/events.h"
#include "Common/model_tree_region_operations.h"
#include "Common/animationtriggerdefinition.h"
#include "Render/playerai_toggleforcemarker.h"
#include "Particle/particle_spawneffectgroup.h"
#include "Ai/cbarrel.h"
#include "Gsky/gsky_containsvisiblepoint.h"
#include "Camera/gsky.h"
#include "Common/gameplay_sound_table.h"
#include "Render/rangenode.h"
#include "Engine/session.h"
#include "Ai/Nav/Patrol/patrol.h"
#include "Camera/camera.h"
#include "Ai/Player/player_getammocapacity.h"

/* EVENTS_DELIVERCONTACTEFFECT.CPP */

#include "Engine/events_layouts.h"
#include "Rsp/random_direction_and_affine_math.h"
/**
 * Runs the contact handler registered for an effect kind on one object.
 *
 * @behavior Calls the handler of g_effectCallbackFlags[effect] when it is not null; whatever the handler changes is its side effect.
 * @param object Object that receives the effect.
 * @param source Object that caused it.
 * @param effect Index into the callback table.
 * @param position World position of the contact.
 * @param style Contact effect style passed to the handler.
 */
static inline void dispatchEffect(void *object, void *source, s32 effect, CVector3 position, ContactEffectStyle style) {
    if (g_effectCallbackFlags[effect].handler != 0) {
        g_effectCallbackFlags[effect].handler(object, source, effect, position, style);
    }
}

/**
 * Delivers a contact effect to its target, or to every other object for a broadcast effect.
 *
 * @behavior Does nothing unless the world is in mode 4 or the effect has flag 0x10. Without flag 2 the handler runs on the target alone. With it the handler runs on every other world actor (flag 8) or registered object, then on every player in the transient list, skipping the target and its player.
 * @param target Object that received the contact.
 * @param source Object that caused the contact.
 * @param effect Effect index into the callback table.
 * @param contactArg Not read.
 * @param position Contact position.
 * @param style Contact effect style.
 * @note A broadcast does not skip the source object.
 */
void Events_DeliverContactEffect(void *target, void *source, s32 effect, s32 contactArg, CVector3 position, ContactEffectStyle style) {
    s32 i;
    s32 count;
    LevelActor *actor;
    LevelActor *objects;
    void *other;
    Player *node;
    Shared_World *world = &g_world;
    if (world->mode != 4 && (g_effectCallbackFlags[effect].flags & 0x10) == 0) {
        return;
    }
    if ((g_effectCallbackFlags[effect].flags & 2) == 0) {
        dispatchEffect(target, source, effect, position, style);
        return;
    }
    if ((g_effectCallbackFlags[effect].flags & 8) != 0) {
        count = world->actorCapacity;
        objects = world->actors;
        for (i = 0; i < count; i++) {
            other = &objects[i];
            if (other != target) {
                dispatchEffect(other, source, effect, position, style);
            }
        }
        for (node = g_transientPlayerList.actorList; node != 0; node = node->next) {
            if ((void *)node != target && (void *)&((Player *)node)->actorParts[1] != target) {
                dispatchEffect(node, source, effect, position, style);
            }
        }
    } else {
        count = world->registeredCount;
        for (i = 0; i < count; i++) {
            other = world->registered[i];
            if (other != target) {
                dispatchEffect(other, source, effect, position, style);
            }
        }
        node = g_transientPlayerList.actorList;
        while (node != 0) {
            if ((void *)node != target && (void *)&((Player *)node)->actorParts[1] != target) {
                dispatchEffect(node, source, effect, position, style);
            }
            node = node->next;
        }
    }
}

/* EVENTS_APPLYDAMAGEEVENT.CPP */


/**
 * Applies the game mode, team, flag and definition rules to a pair of actors.
 *
 * @behavior Reads the local-play setting, world visibility and both actors; writes nothing.
 * @param source Actor that would be damaged; its flags and definition kind are tested.
 * @param actor Actor that would deal the damage; only its team and visibility flags are used.
 * @return 1 when damage is allowed, otherwise 0.
 * @note Local play always allows it.
 */
static inline s32 canDamage(DamageActor *source, DamageActor *actor) {
    if (g_gameSettings.local) {
        return 1;
    }
    if (actor->team == source->team) {
        return 0;
    }
    if (!(source->flags & 0x310000)) {
        return 0;
    }
    if (g_world.visibilityEnabled && !(actor->flags & 0x300000) && !(source->flags & 0x300000)) {
        return 0;
    }
    switch (source->definition->kind) {
    case 1:
    case 4:
    case 7:
    case 11:
        return 1;
    }
    return 0;
}

/**
 * Tells whether a damage dealer is allowed to hurt an actor.
 *
 * @behavior Refuses self-damage and a player victim that cannot receive interaction. A player dealer goes through the team rules. A category 2 dealer is also refused when its player owner fails those rules, when the victim owns it and it has property 0x40, or for kind 20 against a kind 1 victim on team 202.
 * @param source Actor that would be damaged.
 * @param target Actor or object that would deal the damage.
 * @return 1 when the damage is allowed, otherwise 0.
 * @note The parameter names are the reverse of the roles. Dealers of other categories are allowed.
 */
s32 Events_CanDamageActor(DamageActor *source, DamageActor *target) {
    DamageActor *owner;
    DamageActor *standIn;
    if (source == target) {
        return 0;
    }
    if ((source->flags & 0x300000) && !InstHdr_CanActorReceiveInteraction(source)) {
        return 0;
    }
    if (target->category != 1) {
        if (target->category == 2) {
            standIn = target;
            owner = standIn->owner;
            if (owner) {
                if (owner->category == 1 && !canDamage(source, owner)) {
                    return 0;
                }
                if (source == standIn->owner && (*standIn->properties & 0x40)) {
                    return 0;
                }
            }
            if (standIn->kind == 20 && source->definition->kind == 1 && source->team == 202) {
                return 0;
            }
        }
    } else if (!canDamage(source, target)) {
        return 0;
    }
    return 1;
}





/**
 * Tests whether a shield is one of the two reflecting impact variants.
 *
 * @behavior Reads the shield only.
 * @param shield Shield to test.
 * @return 1 for effect kind 4 or 5, otherwise 0.
 */
static inline s32 isReflectShield(Shield *shield) {
    if (shield->node.materialType == 4 || shield->node.materialType == 5) {
        return 1;
    }
    return 0;
}

/**
 * Gets the sound id base of a player's character.
 *
 * @behavior Reads the word at offset 0x698 of the player, which the hit clips treat as a sound base.
 * @param player Player that was hit.
 * @return The sound id base.
 */
static inline s32 soundBase(Player *player) {
    return player->menuValue;
}

/**
 * Shows the spark and event clips of a hit deflected by a reflecting shield.
 *
 * @behavior Does nothing without a player camera. Otherwise it takes the player of target, turns the mirrored impulse into that player's view, spawns effect 233 on target above the hit point (size 3 for kind 5, else 1) and starts group 3 event clips at the player's sound base plus 320.
 * @param target Actor the effect is spawned on.
 * @param player Player tested for a camera, then replaced by the target's player.
 * @param position Point of contact.
 * @param impulse Impulse of the hit, used for the spark direction.
 * @param effectKind Shield impact variant, 4 or 5.
 */
static inline void applyShieldReaction(DamageActor *target, Player *player, CVector3 position, CVector3 impulse, s32 effectKind) {
    CVector3 localImpulse;
    CVector3 effectPosition;
    CVector3 zero;
    CQuatern rotation;
    struct Node75 *hit[2];
    if (player->camera) {
        player = target->player;
        localImpulse.x = -impulse.x;
        localImpulse.y = impulse.y;
        localImpulse.z = impulse.z;
        Player_TransformPointByViewOrOwnerMatrix((s32)player, &localImpulse.x);
        localImpulse.x -= player->camera->position.x;
        localImpulse.y -= player->camera->position.y;
        localImpulse.z -= player->camera->position.z;
        rotation = Graphu64_BuildDirectionQuaternion(&localImpulse.x);
        InstHdr_CopyActorPositionAndModel((LevelActor *)target, position,
                         &effectPosition, hit, 0, 1);
        effectPosition = position;
        effectPosition.y += k_damageEffectHeightOffset;
        zero.x = 0.0f; zero.y = 0.0f; zero.z = 0.0f;
        Particle_SpawnEffectGroup((struct EffectSystem *)&g_actorParticleEffectSystem,
                         target, target,
                         0, 0, 233, zero, rotation, effectPosition, 0, -1,
                         effectKind == 5 ? 3 : 1);
        effectPosition.x = 0.0f; effectPosition.y = 0.0f; effectPosition.z = 0.0f;
        CScene_StartEventClips(&g_world, soundBase(player) + 320, 3, *(Triple *)&effectPosition, k_damageEffectClipScale[0], k_damageEffectClipScale[1]);
    }
}

/**
 * Applies the feedback of a landed hit: dealer hit flag, victim camera shake, shield spark and knockback.
 *
 * @behavior For a player dealer it sets the dealer's event flag 0x8000, shakes the victim's view by the dealer's effect flags and, when absorbed, shows a reflect-shield spark and zeroes the impulse; hit flag 0x200 dispatches actor link event 16. A victim of definition kind 1 or 11 then gets the impulse added to its velocity and may turn toward the dealer.
 * @param sourceObject Actor that was damaged.
 * @param targetObject Actor or object that dealt the damage.
 * @param absorbImpulse Nonzero to cancel the knockback.
 * @param position Hit position.
 * @param impulse Knockback impulse.
 * @param applyTurn Nonzero turns the victim toward the dealer.
 * @param shield Shield that took the hit, or 0.
 * @param hitFlags Damage flags of the hit.
 * @note The names sourceObject and targetObject are the reverse of the attack direction.
 */
void Events_ApplyDamageReaction(void *sourceObject, char *targetObject, s32 absorbImpulse, CVector3 position, CVector3 impulse,
                      s32 applyTurn, Shield *shield, u32 hitFlags) {
    DamageActor *source = (DamageActor *)sourceObject;
    DamageActor *target = (DamageActor *)targetObject;
    s32 absorb = absorbImpulse;
    f32 angle;
    if (target->category == 1) {
        DamageActor *victim = (DamageActor *)target;
        target->intelligence.flags |= 0x8000;
        if ((source->flags & 0x300000) && source->player->camera) {
            if (target->intelligence.modeFlags & 0x4000) {
                Gsky_StartScaledShake(source->player->camera, k_damagePrimaryShakeLevel,
                                 100.0f, k_damagePrimaryShakeLevel, k_damagePrimaryShakeScale, 1, position);
            } else if (target->intelligence.modeFlags & 0x2000) {
                Gsky_StartScaledShake(source->player->camera, k_damageSecondaryShakeLevel,
                                 50.0f, k_damageSecondaryShakeLevel, k_damageSecondaryShakeScale, 1, position);
            }
        }
        if (absorb) {
            if (shield && (victim->flags & 0x300000) &&
                isReflectShield(shield)) {
                applyShieldReaction(target, victim->player, position, impulse, shield->node.materialType);
            }
            impulse.x = 0.0f; impulse.y = 0.0f; impulse.z = 0.0f;
        }
        if ((victim->flags & 0x300000) && (hitFlags & 0x200)) {
            Link_DispatchActorLinks((struct LevelActor *)source, 16, victim);
        }
    }
    if (source->definition->kind == 1 || source->definition->kind == 11) {
        Graphu64_AddVec3(&source->body.velocity, &source->body.velocity, &impulse);
        if (applyTurn) {
            angle = Barrel_GetSignedAngleToPoint((LevelActor *)source, target->position);
            source->body.rotationY += angle * k_damageTurnScale;
        }
    }
}

/* Published contiguous pool of damage scaling constants, read by index. */
#include "Engine/Instance/gobjinst.h"

/**
 * Stores the health of an actor.
 *
 * @behavior Writes actor->health.
 * @param actor Actor to change.
 * @param value New health.
 */
static inline void storeActorHealth(Shared_ReactionActor *actor, s32 value) { actor->health = value; }
/**
 * Stores the health of a player and mirrors it to the player's actor.
 *
 * @behavior Writes the player's health and actorParts[0].actorHealth and the health of its embedded actor.
 * @param player Player to change.
 * @param value New health.
 */
static inline void storePlayerHealth(Shared_ReactionPlayer *player, s32 value) {
    player->health = value;
    player->actorHealth = player->health;
    storeActorHealth(&player->actor2E8, player->health);
}

/**
 * Fills a damage packet from a damage value truncated to a whole number.
 *
 * @behavior Writes the packet through Barrel_FillDamagePacket with the current value of the shield slot.
 * @param event Packet to fill.
 * @param target Actor recorded as the damage source.
 * @param damage Damage value.
 * @param radius Damage radius.
 * @param flags Damage flags.
 * @param shield Address of the shield slot.
 */
static inline void buildDamage(CDamageInfo *event, Shared_ReactionActor *target, f32 damage, f32 radius, s32 flags, Shield **shield) {
    Barrel_FillDamagePacket(event, target, (s32)damage, radius, flags, *shield);
}

/**
 * Turns a reflected projectile hit back on the player who fired it, at twice its damage.
 *
 * @behavior Builds a packet with the doubled damage and runs the player's damage hook when the damage times its scale constant is above zero.
 * @param player Player who takes the reflected damage.
 * @param target Actor recorded in the packet as the source.
 * @param damage Damage before doubling.
 * @param radius Damage radius.
 * @param flags Damage flags.
 * @param shield Address of the shield slot.
 */
static inline void reflectedProjectile(Shared_ReactionPlayer *player, Shared_ReactionActor *target, f32 damage, f32 radius, s32 flags, Shield **shield) {
    CDamageInfo event;
    CDamageInfo *damageInfo = &event;
    buildDamage(damageInfo, target, damage * 2.0f, radius, flags, shield);
    if (damage * k_damageEventScaleConstants[9] > 0.0f) Barrel_RunDamageHook(player, (struct ActorMotionState *)&player->damageState, damageInfo);
}

/**
 * Turns a scaled share of a player hit back on the player who dealt it.
 *
 * @behavior Scales the damage by its reflection constant, builds a packet and runs the player's damage hook when the result is above zero.
 * @param player Player who takes the reflected damage.
 * @param target Actor recorded in the packet as the source.
 * @param damage Damage before the reflection scale.
 * @param radius Damage radius.
 * @param flags Damage flags.
 * @param shield Address of the shield slot.
 */
static inline void reflectedActor(Shared_ReactionPlayer *player, Shared_ReactionActor *target, f32 damage, f32 radius, s32 flags, Shield **shield) {
    CDamageInfo event;
    CDamageInfo *damageInfo = &event;
    f32 value = damage * k_damageEventScaleConstants[13];
    buildDamage(damageInfo, target, value, radius, flags, shield);
    if (value > 0.0f) Barrel_RunDamageHook(player, (struct ActorMotionState *)&player->damageState, damageInfo);
}

/**
 * Pulls the hit point of a player's main body part toward the player when weapon 0, 16 or 17 is selected.
 *
 * @behavior When it applies, it moves position three quarters of the way toward the player and raises it by a share of the player's height.
 * @param target Actor or object that deals the hit.
 * @param position Hit position, changed in place.
 * @return 1 when the position moved, otherwise 0.
 */
static inline s32 adjustHit(Shared_ReactionActor *target, CVector3 *position) {
    s32 adjusted;
    s16 ownerState;
    Shared_ReactionPlayer *owner;
    CVector3 body, origin;
        adjusted = 0;
        if ((target->category == 1) && (target->flags & 0x300000)) {
            owner = target->player;
            if (((void *)target == (void *)&owner->actor2E8) && ((ownerState = owner->weaponIndex, (ownerState == 0)) || (ownerState == 17) || (ownerState == 16))) {
                body = (*position);
                origin = owner->position;
                Graphu64_InterpolateVector(&(*position), 0.75f, &body, &origin);
                (*position).y += Gobjinst_GetActorHeight(owner) * k_damageEventScaleConstants[0];
                adjusted = 1;
            }
        }
        return adjusted;
}

/**
 * Chooses the size factor applied to a damage radius.
 *
 * @behavior Reads the actor only.
 * @param target Actor or object that deals the damage.
 * @return The root mean square scale of a player, or the default size constant.
 */
static inline f32 hitSize(Shared_ReactionActor *target) {
    if (target->category == 1) return Gobjinst_GetRootMeanSquareScale(target);
    else return k_damageEventScaleConstants[2];
}

/**
 * Computes the push away from a blast, weakening with distance.
 *
 * @behavior Zeroes out, then for a category 2 dealer inside the scaled radius writes a vector pointing from the dealer to the victim.
 * @param source Actor being damaged and pushed.
 * @param target Actor or object dealing the damage.
 * @param copied Damage parameters giving the radius and impulse.
 * @param out Receives the impulse.
 * @note DE builds give no push when the victim has no health left.
 */
static inline void hitImpulse(Shared_ReactionActor *source, Shared_ReactionActor *target, Shared_DamageParameters copied, CVector3 *out) {
    CVector3 delta;
    CVector3 direction;
    CVector3 push;
    f32 orientation[4][4];
    f32 radius, distance;
    radius = (f32)copied.radius * k_damageEventScaleConstants[6];
    radius *= Events_GetActorSizeScale(&target->category);
    out->z = 0.0f;
    out->y = 0.0f;
    out->x = 0.0f;
    /* The de release skips the push when the source has no health left. */
    if (
#ifdef VERSION_DE
        source->health != 0 &&
#endif
        target->category == 2) {
        Graphu64_SubtractVectors(&direction, &source->position, &target->position);
        distance = Gu_Sqrtf(direction.x * direction.x + direction.y * direction.y + direction.z * direction.z);
        Graphu64_NormalizeVec3(&direction);
        if (!(radius <= distance)) {
            Graphu64_ScaleVector(out, &direction, (f32)copied.impulse * (((radius - distance) / radius) * k_damageEventScaleConstants[7]));
        }
    }
}

/**
 * Computes the share of a hit that reaches the victim after shields and distance falloff.
 *
 * @behavior Picks the shield covering the position, or the fallback shield for a selected current actor hit by a category 2 dealer other than types 1026 and 1028, which also disables falloff. It reports the shield, applies its factor and then the falloff against the victim's body height.
 * @param self Actor that takes the damage.
 * @param target Actor or object that deals it.
 * @param position Centre of the hit.
 * @param radius Radius of the hit.
 * @param falloff Nonzero when damage drops with distance.
 * @param flags Damage flags; 0x200 ignores the shield factor in local play.
 * @param found Receives the shield, or 0.
 * @return The damage multiplier, 0 beyond reach.
 */
static inline f32 scaleHit(Shared_ReactionActor *self, Shared_ReactionActor *target, CVector3 position, f32 radius, s32 falloff, s32 flags, Shield **found) {
    Shared_ReactionPlayer *player;
    s32 shielded;
    s32 scaled;
    s32 special;
    Shield *shield;
    f32 scale;
    f32 bottom;
    f32 top;
    f32 reach;
    f32 distance;
    CVector3 body;

    special = 0;
    shielded = 1;
    player = 0;
    scale = k_damageEventScaleConstants[3];
    scaled = 1;
    if (self->flags & 0x300000) {
        player = self->player;
    }
    if (g_gameSettings.local != 0 && (flags & 0x200)) {
        shielded = 0;
    }
    if (target->category == 2) {
        if (target->type == 1028 || target->type == 1026) {
            special = 1;
        }
        if (target->category == 2 && g_currentActorInstance.instance0 == (void *)self && g_damageShieldSelection != -1 && !special) {
            shield = &g_damageFallbackShield;
            falloff = 0;
            goto have;
        }
    }
    shield = Gobjinst_FindNearestBoneBounds(self, position, &g_damageBoneBoundsShield.node) ? &g_damageBoneBoundsShield : 0;
have:
    *found = shield;
    if (shielded && shield != 0) {
        scale *= shield->node.damageScaler;
    }
    if (falloff != 0) {
        if (player != 0 && (player->reactionFlags & 2) && scale == k_damageEventScaleConstants[4] && (flags & 0x200)) {
            scale = 0.0f;
        } else {
            body = self->position;
            bottom = self->position.y + self->height;
            top = bottom + Gobjinst_GetActorHeight(self);
            if (top < position.y) {
                body.y = top;
            } else if (position.y < bottom) {
                body.y = bottom;
            } else {
                body.y = position.y;
            }
            reach = radius + Gobjinst_GetActorRadius(self);
            distance = Graphu64_GetPointDistance(&position, &body);
            if (reach < distance) {
                return 0.0f;
            }
            if (scaled) {
                scale *= k_damageEventScaleConstants[5] - distance / reach;
            }
        }
    }
    return scale;
}

/**
 * Applies one hit of damage to an actor, with shields, falloff, player power flags and knockback.
 *
 * @behavior When allowed, scales the damage and applies player flags of both sides: life steal, reflection, immunity and damage scaling, which change health, reaction flags and timers. Remaining nonzero damage runs the victim's damage hook and Events_ApplyDamageReaction.
 * @param source Actor that takes the damage.
 * @param target Actor or object that deals the damage.
 * @param kind Not read.
 * @param position Hit position.
 * @param params Damage amount, radius and impulse.
 * @param falloff Nonzero applies distance falloff.
 * @param knockback Nonzero lets the hit turn the victim toward the dealer.
 * @param flags Damage flags.
 * @note The names source and target are the reverse of the attack direction.
 * @bug When victim flag 0x1000 converts a projectile into health, the victim's new health is capped by the projectile owner's maximum, not the victim's.
 */
void Events_ApplyDamageEvent(Shared_ReactionActor *source, Shared_ReactionActor *target, s32 kind, CVector3 position, Shared_DamageParameters params, s32 falloff, s32 knockback, s32 flags) {
    s32 restored2;
    s32 restored;
    f32 damage;
    CVector3 impulse;
    s32 adjusted;
    Shared_ReactionActor *owner;
    Shared_ReactionPlayer *ownerPlayer;
    s32 restored3;
    Shared_ReactionPlayer *carrier;
    s32 maximum;
    s32 maximum2;
    u8 category;
    Shield *shield;
    Shared_ReactionObjectKind *projectile;
    CDamageInfo hit;
    CDamageInfo *event;
    f32 radius;
    s32 maximum3;
    Shared_ReactionPlayer *attacker;
    Shared_ReactionPlayer *victim;

    attacker = NULL;
    if (source->flags & 0x300000) {
        attacker = source->player;
    }
    if (Events_CanDamageActor(source, target) != 0) {
        adjusted = adjustHit(target, &position);
        radius = (f32) params.radius * k_damageEventScaleConstants[1];
        radius *= hitSize(target);
        damage = (f32)params.damage;
        damage *= scaleHit(source, target, position, radius, falloff, flags, &shield);
        if (!(damage <= 0.0f)) {
            hitImpulse(source, target, params, &impulse);
            event = &hit;
            Barrel_FillDamagePacket(event, target, (s32)damage, radius, flags, shield);
            category = target->category;
            if (category == 2) {
                projectile = &target->objectKind;
                owner = target->owner;
                if ((owner != NULL) && (owner->category == 1)) {
                    if (owner->flags & 0x300000) {
                        ownerPlayer = owner->player;
                        if (attacker != NULL) {
                            if (ownerPlayer->reactionFlags & 0x40) {
                                restored = ownerPlayer->health + (s32) (damage * k_damageEventScaleConstants[8]);
                                maximum = Player_GetMaxHealth(ownerPlayer);
                                if (restored < maximum) {
                                    maximum = restored;
                                }
                                storePlayerHealth(ownerPlayer, maximum);
                            }
                        }
                        if (attacker != NULL) {
                            {
                                if (attacker->reactionFlags & 0x10) {
                                    reflectedProjectile(ownerPlayer, target, damage, radius, flags, &shield);
                                }
                                if ((attacker != NULL) && (attacker->reactionFlags & 0x1000) && (Particle_HasKindOneEntry((Shared_ParticleInstance *)projectile) != 0)) {
                                    restored2 = attacker->health + (s32) damage;
                                    maximum2 = Player_GetMaxHealth(ownerPlayer);
                                    if (restored2 < maximum2) {
                                        maximum2 = restored2;
                                    }
                                    damage = 0.0f;
                                    storePlayerHealth(attacker, maximum2);
                                }
                            }
                        }
                        if ((damage > 0.0f) && (attacker != NULL) && (ownerPlayer->reactionFlags & 8) && (ownerPlayer != attacker)) {
                            attacker->reactionFlags = (s32) (attacker->reactionFlags | 0x4000);
                            attacker->reactionTimer = (f32) k_damageEventScaleConstants[10];
                        }
                        if (ownerPlayer->reactionFlags & 0x200) {
                            damage *= k_damageEventScaleConstants[11];
                            Barrel_FillDamagePacket(&hit, target, (s32)damage, radius, flags, shield);
                        }
                    } else if (target->type == 1063) {
                        carrier = NULL;
                        if (owner->team == 1036) {
                            carrier = owner->player;
                        }
                        if ((carrier != NULL) && (carrier->reactionFlags & 0x200)) {
                            damage *= k_damageEventScaleConstants[11];
                            Barrel_FillDamagePacket(event, target, (s32)damage, radius, flags, shield);
                        }
                    }
                    if (attacker != NULL) {
                        if ((attacker->reactionFlags & 0x800) && ((Particle_HasKindZeroEntry((Shared_ParticleInstance *)projectile) != 0) || (Particle_HasKindTwoEntry((Shared_ParticleInstance *)projectile) != 0))) {
                            damage = 0.0f;
                        }
                        if ((attacker != NULL) && (attacker->reactionFlags & 0x400)) {
                            damage = 0.0f;
                        }
                    }
                }
            } else if (category == 1) {
                if (target->flags & 0x300000) {
                    victim = target->player;
                    if (attacker != NULL) {
                        if (victim->reactionFlags & 0x40) {
                            restored3 = victim->health + (s32) (damage * k_damageEventScaleConstants[12]);
                            maximum3 = Player_GetMaxHealth(victim);
                            if (restored3 < maximum3) {
                                maximum3 = restored3;
                            }
                            storePlayerHealth(victim, maximum3);
                        }
                    }
                    if (attacker != NULL) {
                        {
                            if (attacker->reactionFlags & 0x10) {
                                reflectedActor(victim, target, damage, radius, flags, &shield);
                            }
                        }
                    }
                    if ((damage > 0.0f) && (attacker != NULL) && (attacker != victim) && (victim->reactionFlags & 8)) {
                        attacker->reactionFlags = (s32) (attacker->reactionFlags | 0x4000);
                        attacker->reactionTimer = (f32) k_damageEventScaleConstants[14];
                    }
                    if (victim->reactionFlags & 0x200) {
                        damage *= k_damageEventScaleConstants[15];
                        Barrel_FillDamagePacket(&hit, target, (s32)damage, radius, flags, shield);
                    }
                }
                if ((attacker != NULL) && (attacker->reactionFlags & 0x400)) {
                    damage = 0.0f;
                }
                if ((damage > 0.0f) && (attacker != NULL)) {
                    attacker->damageToggle = (s32) (attacker->damageToggle == 0);
                }
            }
            if (damage != 0.0f) {
                Barrel_RunDamageHook(source, (struct ActorMotionState *)&source->damageState, &hit);
                Events_ApplyDamageReaction(source, target, adjusted, position, impulse, knockback, shield, flags);
            }
        }
    }
}

/**
 * Runs the contact handler registered for an event kind.
 *
 * @behavior Calls the handler of g_effectCallbackFlags[eventKind] when it is not null; no world mode or broadcast flags are applied.
 * @param sourceActor First handler argument, the receiver.
 * @param targetActor Second handler argument, the causer.
 * @param eventKind Index into the callback table.
 * @param eventPosition Event position.
 * @param eventParams Event parameters, passed on as a contact effect style.
 */
void Events_DispatchCallback(void *sourceActor, void *targetActor, s32 eventKind, CVector3 eventPosition, ResourceManagerState eventParams) {
    if (g_effectCallbackFlags[eventKind].handler != 0) {
        g_effectCallbackFlags[eventKind].handler(sourceActor, targetActor, eventKind, eventPosition, *(ContactEffectStyle *)&eventParams);
    }
}

/**
 * Forwards an event to the contact handler of its kind.
 *
 * @behavior Same as Events_DispatchCallback: calls the table handler when it is not null.
 * @param sourceActor First handler argument, the receiver.
 * @param targetActor Second handler argument, the causer.
 * @param eventKind Index into the callback table.
 * @param eventPosition Event position.
 * @param eventParams Event parameters, passed on as a contact effect style.
 */
void Events_ForwardCallback(void *sourceActor, void *targetActor, s32 eventKind, CVector3 eventPosition, ResourceManagerState eventParams) {
    if (g_effectCallbackFlags[eventKind].handler != 0) {
        g_effectCallbackFlags[eventKind].handler(sourceActor, targetActor, eventKind, eventPosition, *(ContactEffectStyle *)&eventParams);
    }
}

/**
 * Sets or clears the group flag of the model node under a position.
 *
 * @behavior Resolves the node from the actor and position, then calls Region_SetNodeGroupFlag or Region_ClearNodeGroupFlag on it.
 * @param actor Actor used to resolve the node.
 * @param input World position.
 * @param enableNodeFlag Nonzero sets the flag, zero clears it.
 */
void Events_UpdateNodeAtPosition(void *actor, CVector3 input, s32 enableNodeFlag) {
    CVector3 output;
    struct Node75 *region;

    InstHdr_CopyActorPositionAndModel(actor, input, &output, &region, 0, 0);
    if (enableNodeFlag != 0) {
        Region_SetNodeGroupFlag((void *)region);
    } else {
        Region_ClearNodeGroupFlag((void *)region);
    }
}

/**
 * Gets the size factor of an actor for damage radius tests.
 *
 * @behavior Reads the actor only.
 * @param other Actor whose first byte is its category.
 * @return The root mean square scale for category 1, otherwise k_damageDefaultScale.
 */
f32 Events_GetActorSizeScale(u8 *other) {
    if (*other == 1) {
        return Gobjinst_GetRootMeanSquareScale(other);
    } else {
        return k_damageDefaultScale;
    }
}

/**
 * Plays the positioned sound of a clip event.
 *
 * @behavior Does nothing while the game clock is paused. Otherwise it plays the clip's sound at the position with an owner taken from the second actor: kind 0 gives its shape bank, kinds 1 and 2 the actor itself. A kind 1 actor whose pointed kind is 1 also takes a volume scale from session flags 0x40 or 0x20.
 * @param unusedSource Not read.
 * @param targetActor Actor that supplies the sound owner, or 0 for none.
 * @param unusedEventKind Not read.
 * @param soundPosition World position of the sound.
 * @param clipParams Clip whose frames field is the sound id.
 */
void Events_PlayClipEvent(s32 unusedSource, BoxContactActor *targetActor, s32 unusedEventKind, CVector3 soundPosition,
                   Clip clipParams) {
    s32 *global = &g_gameSession.clockPaused;
    s32 selected;
    f32 scale;

    scale = k_clipEventDefaultScale;
    selected = -1;
    if (global[0] != 0) {
        return;
    }

    if (targetActor != 0) {
        switch (targetActor->base.kind) {
        case 1:
            if (targetActor->base.definition->kind == targetActor->base.kind) {
                if (global[-371] & 0x40) {
                    scale = k_clipEventHighFlagScale;
                } else if (global[-371] & 0x20) {
                    scale = k_clipEventLowFlagScale;
                }
            }
            selected = (s32)targetActor;
            break;
        case 0:
            selected = targetActor->base.resourceFlags;
            break;
        case 2:
            selected = (s32)targetActor;
            break;
        }
    }

    SoundElement_PlayPositionedSoundWithScale(clipParams.frames, soundPosition, 0, selected, scale);
}

/**
 * Plays the dialog group named by an event's parameter word.
 *
 * @behavior Calls SoundElement_PlayDialogGroup with the fourth word counted from eventPositionWord; despite the name it stops nothing.
 * @param source Not read.
 * @param target Not read.
 * @param kind Not read.
 * @param eventPositionWord First of four consecutive argument words.
 * @param positionYWord Second word.
 * @param positionZWord Third word.
 * @param eventParams Fourth word, the dialog group.
 * @hazard Indexes past one parameter into the following stack arguments, which requires them to be contiguous.
 */
void Events_StopClipEvent(s32 source, s32 target, s32 kind, s32 eventPositionWord, s32 positionYWord, s32 positionZWord, s32 eventParams) {
    s32 *eventWords = &eventPositionWord;
    SoundElement_PlayDialogGroup(eventWords[3]);
}

/**
 * Spawns a numbered actor effect for a contact event.
 *
 * @behavior Calls Barrel_SpawnActorEffect on the actor at the position with no flags.
 * @param actor Actor that receives the effect.
 * @param target Not read.
 * @param kind Not read.
 * @param input Effect position.
 * @param event Effect number.
 */
void Events_SpawnActorEffect(void *actor,int target,int kind,Triple input,int event) {
 Barrel_SpawnActorEffect(actor,event,input,0);
}

/**
 * Pulls the hit point of a player's main body part toward the player when weapon 0, 16 or 17 is selected.
 *
 * @behavior Applies to a kind 1 actor with flags 0x300000 that is its player's second actor part. It moves the hit position three quarters of the way toward the player position and raises it by a share of the player's height.
 * @param levelActor Actor to test.
 * @param hitPosition Hit position, adjusted in place.
 * @return 1 when the position was adjusted, otherwise 0.
 */
s32 Events_AdjustWeaponHitPosition(LevelActor *levelActor, CVector3 *hitPosition) {
    CVector3 first;
    CVector3 second;
    LevelActor *object = levelActor;
    Player *actor;
    s16 state;
    s32 result;

    result = 0;
    if ((object->kind == 1) &&
        ((object->flags & 0x300000) != 0)) {
        actor = object->controller;
        if (levelActor == &actor->actorParts[1]) {
            state = actor->selectedAction;
            if ((state == 0) || (state == 17) || (state == 16)) {
                first = *hitPosition;
                second = ((LevelActor *)actor)->position0;
                Graphu64_InterpolateVector(hitPosition, 0.75f, &first, &second);
                hitPosition->y += Gobjinst_GetActorHeight(actor) * k_weaponHitHeightScale;
                result = 1;
            }
        }
    }
    return result;
}

/**
 * Decides whether one actor may affect another.
 *
 * @behavior Always allows it in local play. Otherwise refuses actors of equal type, a target without flags 0x310000 and, while visibility is on, a pair with neither flag 0x300000, then allows only target definition kinds 1, 4, 7 and 11.
 * @param actor First actor; its type and flags are read.
 * @param target Second actor; its type, flags and definition kind are read.
 * @return 1 when allowed, otherwise 0.
 */
s32 Events_CanAffectActor(LevelActor *actor, LevelActor *target)
{
    LevelActor *source = actor;
    LevelActor *destination = target;
    s32 flags;

    if (g_gameSettings.local != 0) {
        return 1;
    }
    if (source->type == destination->type) {
        return 0;
    }
    flags = destination->flags;
    if (!(flags & 0x310000)) {
        return 0;
    }
    if (g_world.visibilityEnabled != 0 && !(source->flags & 0x300000) && !(flags & 0x300000)) {
        return 0;
    }
    switch (destination->definition->kind) {
    case 1:
    case 4:
    case 7:
    case 11:
        return 1;
    }
    return 0;
}

typedef struct PushStrength { u16 value; u16 pad; } PushStrength;
/**
 * Computes the push of a radial effect on an actor, away from a category 2 source of the blast.
 *
 * @behavior Zeroes out. When other is of kind 2 and within the strength radius scaled by its size, writes a vector pointing from other toward actor that weakens with distance.
 * @param actor Actor being pushed.
 * @param other Actor or object the push comes from.
 * @param strength Damage radius, scaled to world units.
 * @param scale Signed impulse magnitude.
 * @param out Receives the impulse.
 * @note DE builds also require actor to be active.
 */
void Events_ComputeRadialImpulse(struct Player *actor, Player *other, PushStrength strength, PushScale scale, CVector3 *out) {
    char frame[16];
    CVector3 offset;
    char scratch[80];
    f32 radius;
    f32 distance;
    radius = (f32)strength.value * k_damageRadiusScale;
    radius *= Events_GetActorSizeScale(other);
    out->x = out->y = out->z = 0.0f;
#ifdef VERSION_DE
    if (((LevelActor *)actor)->active != 0 && other->kind == 2) {
#else
    if (other->kind == 2) {
#endif
        Graphu64_SubtractVectors(&offset, &actor->pos, &(other)->pos);
        distance = Gu_Sqrtf(offset.x * offset.x + offset.y * offset.y + offset.z * offset.z);
        Graphu64_NormalizeVec3(&offset.x);
        if (!(radius <= distance)) {
            Graphu64_ScaleVector(out, &offset, (f32)scale.value * (((radius - distance) / radius) * k_damageEuropeanFalloffScale));
        }
    }
}

/* EVENTS_COMPUTEDAMAGESCALE.CPP */

/**
 * Computes the share of a hit that reaches the victim after shields and distance falloff.
 *
 * @behavior Picks the shield covering the position, or the carried shield when self is the current actor with a selection, for a category 2 dealer other than types 1026 and 1028, which also disables falloff. It reports the shield, applies its factor and then the falloff against the victim's body height.
 * @param self Actor that takes the damage.
 * @param target Actor or object that deals it.
 * @param position Centre of the hit.
 * @param radius Radius of the hit.
 * @param falloff Nonzero when damage drops with distance.
 * @param flags Damage flags; 0x200 ignores the shield factor in local play.
 * @param found Receives the shield, or 0.
 * @return The damage multiplier, 0 beyond reach.
 */
f32 Events_ComputeDamageScale(LevelActor *self, Target *target, CVector3 position, f32 radius, s32 falloff, s32 flags, Shield **found) {
    struct Player *player;
    s32 shielded;
    s32 scaled;
    s32 special;
    Shield *shield;
    f32 scale;
    f32 bottom;
    f32 top;
    f32 reach;
    f32 distance;
    CVector3 body;

    special = 0;
    shielded = 1;
    player = 0;
    scale = *(&k_damageEuropeanFalloffScale + 1);
    scaled = 1;
    if (self->flags & 0x300000) {
        player = (struct Player *)self->controller;
    }
    if (g_gameSettings.local != 0 && (flags & 0x200)) {
        shielded = 0;
    }
    if (target->kind == 2) {
        if (target->type == 1028 || target->type == 1026) {
            special = 1;
        }
        if (target->kind == 2 && g_currentActorInstance.instance0 == self && g_currentActorInstance.value != -1 && !special) {
            shield = (Shield *)&g_currentActorInstance.block18;
            falloff = 0;
            goto have;
        }
    }
    shield = Gobjinst_FindNearestBoneBounds(self, position, &g_damageBoneBoundsShield.node) ? &g_damageBoneBoundsShield : 0;
have:
    *found = shield;
    if (shielded && shield != 0) {
        scale *= shield->node.damageScaler;
    }
    if (falloff != 0) {
        if (player != 0 && (player->flags & 2) && scale == k_damageSpecialScale && (flags & 0x200)) {
            scale = 0.0f;
        } else {
            body = self->position0;
            bottom = self->position0.y + self->eyeHeight;
            top = bottom + Gobjinst_GetActorHeight(self);
            if (top < position.y) {
                body.y = top;
            } else if (position.y < bottom) {
                body.y = bottom;
            } else {
                body.y = position.y;
            }
            reach = radius + Gobjinst_GetActorRadius(self);
            distance = Graphu64_GetPointDistance(&position, &body);
            if (reach < distance) {
                return 0.0f;
            }
            if (scaled) {
                scale *= (1.0f) - distance / reach;
            }
        }
    }
    return scale;
}

/**
 * Spawns the deflected-hit spark and event clips for an actor when a player has a camera.
 *
 * @behavior Does nothing without target's camera. Otherwise it turns the mirrored direction into the view of the actor's player, spawns effect 233 on the actor above the position (size 3 for kind 5, else 1) and starts group 3 clips in the player's effect pool.
 * @param target Player whose camera gates the effect.
 * @param actor Actor the effect is spawned on.
 * @param position Point of impact.
 * @param direction Direction of the hit.
 * @param kind Impact variant.
 */
void Events_SpawnRiderImpactEffect(Player *target, LevelActor *actor, Triple position, CVector3 direction, s32 kind) {
    Player *player;
    CVector3 v;
    Triple point;
    Triple zero;
    CQuatern rotation;
    struct Node75 *region;

    if (target->camera == 0) {
        return;
    }
    player = (Player *)actor->controller;
    v.x = -direction.x;
    v.y = direction.y;
    v.z = direction.z;
    Player_TransformPointByViewOrOwnerMatrix(player, &v);
    v.x -= player->camera->position.x;
    v.y -= player->camera->position.y;
    v.z -= player->camera->position.z;
    rotation = Graphu64_BuildDirectionQuaternion(&v);
    InstHdr_CopyActorPositionAndModel(actor, *(CVector3 *)&position, &point, &region, 0, 1);
    point = position;
    ((CVector3 *)&point)->y += k_playerEventClipHeightAndAngle;
    zero.x = 0;
    zero.y = 0;
    zero.z = 0;
    Particle_SpawnEffectGroup((struct EffectSystem *)&g_actorParticleEffectSystem[0], actor, actor, 0, 0, 233, *(CVector3 *)&zero, rotation, *(CVector3 *)&point, 0, -1, kind == 5 ? 3 : 1);
    point.x = 0;
    point.y = 0;
    point.z = 0;
    CScene_StartEventClips(&g_world, &((ControllerProfile *)player->emitter)->effectPool, 3, *(Triple *)&point, *(&k_playerEventClipHeightAndAngle + 1), k_playerEventClipScale[0]);;
}

/**
 * Contact handler for undiminished damage to a player.
 *
 * @behavior Only when the receiver's first byte is 1, applies Events_ApplyDamageEvent without falloff or turning, with flags 0x80.
 * @param source Actor that receives the damage.
 * @param target Actor or object that deals it.
 * @param kind Event kind, passed on.
 * @param position Hit position.
 * @param params Damage parameters.
 */
void Events_ApplyDirectDamage(unsigned char *source, s32 target, s32 kind, Triple position, struct IntPair params) {
    if (*source == 1) {
        Events_ApplyDamageEvent(source, target, kind, *(CVector3 *)&(position), *(Shared_DamageParameters *)&(params), 0, 0, 128);
    }
}

/**
 * Contact handler for damage with distance falloff and damage flag 0x80.
 *
 * @behavior Calls Events_ApplyDamageEvent with falloff and no turning.
 * @param source Actor that receives the damage.
 * @param target Actor or object that deals it.
 * @param kind Event kind, passed on.
 * @param position Hit position.
 * @param params Damage parameters.
 */
void Events_ApplyRadialDamage(s32 source, s32 target, s32 kind, Triple position, struct IntPair params) {
    Events_ApplyDamageEvent((void *)source, target, kind, *(CVector3 *)&position, *(Shared_DamageParameters *)&params, 1, 0, 128);
}

/**
 * Contact handler for damage with distance falloff and turning, with damage flag 0x80.
 *
 * @behavior Calls Events_ApplyDamageEvent with falloff and turning.
 * @param source Actor that receives the damage.
 * @param target Actor or object that deals it.
 * @param kind Event kind, passed on.
 * @param position Hit position.
 * @param params Damage parameters.
 */
void Events_ApplyRadialDamageWithKnockback(s32 source, s32 target, s32 kind, Triple position, struct IntPair params) {
    Events_ApplyDamageEvent((void *)source, target, kind, *(CVector3 *)&position, *(Shared_DamageParameters *)&params, 1, 1, 128);
}

/**
 * Contact handler that has no effect.
 *
 * @behavior Stores its last argument back into itself; nothing outside the call changes.
 * @param source Not read.
 * @param target Not read.
 * @param kind Not read.
 * @param eventArgument Rewritten with its own value.
 */
void Events_PreserveEventArgument(int source, int target, int kind, int eventArgument) {
    int *p = &eventArgument;
    *p = eventArgument;
}

/**
 * Contact handler that sets the group flag of the node under the event.
 *
 * @behavior Calls Events_UpdateNodeAtPosition with the flag enabled.
 * @param actor Actor used to resolve the node.
 * @param unusedTarget Not read.
 * @param unusedKind Not read.
 * @param position Event position.
 */
void Events_RunActorNodeOperation(s32 actor, s32 unusedTarget, s32 unusedKind, CVector3 position)
{
  Events_UpdateNodeAtPosition((void *)actor, position, 1);
}

/**
 * Contact handler that clears the group flag of the node under the event.
 *
 * @behavior Calls Events_UpdateNodeAtPosition with the flag disabled.
 * @param actor Actor used to resolve the node.
 * @param unusedTarget Not read.
 * @param unusedKind Not read.
 * @param position Event position.
 */
void Events_RunSecondNodeOperation(s32 actor, s32 unusedTarget, s32 unusedKind, CVector3 position)
{
  Events_UpdateNodeAtPosition((void *)actor, position, 0);
}

/**
 * Starts a screen fade on every gameplay camera that can see the event point.
 *
 * @behavior Walks g_gameplayCameraList and calls Gsky_StartFade on each camera for which the point is visible.
 * @param source Not read.
 * @param target Not read.
 * @param kind Not read.
 * @param testPoint Point the cameras must see.
 * @param fadeParams Fade mode, range, step and colour.
 */
void Events_StartCameraFadeAtPoint(s32 source, s32 target, s32 kind, Triple testPoint, CEventValueFormat7a fadeParams) {
    GameplayCamera *node;

    node = g_gameplayCameraList.camera;
    while (node != 0) {
        if (Gsky_ContainsVisiblePoint(node, testPoint) != 0) {
            Gsky_StartFade(node, fadeParams.a, fadeParams.b, fadeParams.c, fadeParams.m_FadeStep,
                          fadeParams.m_FadeRed, fadeParams.f, fadeParams.m_FadeBlue);
        }
        node = node->next;
    }
}

/**
 * Contact handler that has no effect.
 *
 * @behavior Stores its last argument back into itself; nothing outside the call changes.
 * @param source Not read.
 * @param target Not read.
 * @param kind Not read.
 * @param eventArgument Rewritten with its own value.
 */
void Events_ConsumeEventArgument(int source, int target, int kind, int eventArgument) {
    int *p = &eventArgument;
    *p = eventArgument;
}

/**
 * Asks the player behind an actor to move to a position and shows the fire effect.
 *
 * @behavior Writes the position into the player's requestedPosition and calls Weapon_SpawnTargetPlayerFireEffect with the parameter mode.
 * @param source Not read.
 * @param target Level actor whose controller is a player.
 * @param kind Not read.
 * @param position Requested position.
 * @param positionParams First word is the fire effect id.
 * @hazard The controller is used as a player without checking the actor kind or for null.
 */
void Events_RequestActorPosition(s32 source, void *target, s32 kind, CVector3 position, struct IntPair positionParams) {
    s32 mode = positionParams.first;
    LevelActor *actor = target;
    ((Player *)actor->controller)->requestedPosition = position;
    Weapon_SpawnTargetPlayerFireEffect(actor, (intptr_t) &actor->behaviorFlags, mode);
}

/* EVENTS_POSTGAMEPLAYMESSAGE.CPP */

/**
 * Contact handler that adds a camera shake emitter with its value set to 1.
 *
 * @behavior Calls Gsky_StartEmitter on g_frontendScreenStatus at the event position.
 * @param sourceActor Not read.
 * @param targetActor Not read.
 * @param eventKind Not read.
 * @param t Emitter position.
 * @param v x, y and z are the three shake rates, w the unscaled radius.
 */
void Events_StartEnabledCameraEmitter(s32 sourceActor, s32 targetActor, s32 eventKind, Triple t, Vec4s v) {
    Gsky_StartEmitter(&g_frontendScreenStatus, (f32) v.x, (f32) v.y, (f32) v.z, (f32) v.w * k_playerEventClipScale[1], 1, *(CVector3 *)&t);
}

/**
 * Contact handler that adds a camera shake emitter with its value set to 0.
 *
 * @behavior Calls Gsky_StartEmitter on g_frontendScreenStatus at the event position.
 * @param sourceActor Not read.
 * @param targetActor Not read.
 * @param eventKind Not read.
 * @param t Emitter position.
 * @param v x, y and z are the three shake rates, w the unscaled radius.
 */
void Events_StartDisabledCameraEmitter(s32 sourceActor, s32 targetActor, s32 eventKind, Triple t, Vec4s v) {
    Gsky_StartEmitter(&g_frontendScreenStatus, (f32) v.x, (f32) v.y, (f32) v.z, (f32) v.w * k_eventEmitterAngleConstants, 0, *(CVector3 *)&t);
}


/**
 * Posts the on-screen message of a gameplay event and plays its dialog.
 *
 * @behavior A player actor's message goes to that player's camera, if it has one; any other actor's goes to the fallback camera. When the entry has a hook value, that dialog group is played.
 * @param owner Not read.
 * @param actor Actor that decides which view gets the message.
 * @param event Not read.
 * @param position Not read.
 * @param params Its active field is the message table index.
 */
void Events_PostGameplayMessage(void *owner, LevelActor *actor, s32 event, Triple position, ResourceManagerState params) {
    if (actor->kind == 1 && (actor->flags & 0x300000)) {
        Player *player = actor->controller;
        void *parent = player->camera;
        if (parent != 0) {
#if defined(VERSION_EU) || defined(VERSION_EU_X)
            Camera_PostScreenMessage(&g_frontendScreenStatus, parent, g_gameplayEventMessageTable[params.active].sound[g_frontendScreenStatus.settings.language]);
#else
            Camera_PostScreenMessage(&g_frontendScreenStatus, parent, gameplaySoundValue(params.active));
#endif
        }
    } else {
#if defined(VERSION_EU) || defined(VERSION_EU_X)
        Camera_PostScreenMessage(&g_frontendScreenStatus, &g_frontendScreenStatus.fallbackCamera, g_gameplayEventMessageTable[params.active].sound[g_frontendScreenStatus.settings.language]);
#else
        Camera_PostScreenMessage(&g_frontendScreenStatus, &g_frontendScreenStatus.fallbackCamera, gameplaySoundValue(params.active));
#endif
    }
    if (gameplaySoundHook(params.active) != 0) {
        SoundElement_PlayDialogGroup(gameplaySoundHook(params.active));
    }
}

/* EVENTS_APPLYFLAG100RADIALDAMAGE.CPP */

/**
 * Contact handler for falloff damage with damage flag 0x100.
 *
 * @behavior Calls Events_ApplyDamageEvent with falloff and no turning.
 * @param source Actor that receives the damage.
 * @param target Actor or object that deals it.
 * @param kind Event kind, passed on.
 * @param position Hit position.
 * @param params Damage parameters.
 */
void Events_ApplyFlag100RadialDamage(s32 source, s32 target, s32 kind, Triple position, struct IntPair params) {
    Events_ApplyDamageEvent(source, target, kind, *(CVector3 *)&(position), *(Shared_DamageParameters *)&(params), 1, 0, 0x100);
}

/**
 * Contact handler for falloff damage and turning with damage flag 0x100.
 *
 * @behavior Calls Events_ApplyDamageEvent with falloff and turning.
 * @param source Actor that receives the damage.
 * @param target Actor or object that deals it.
 * @param kind Event kind, passed on.
 * @param position Hit position.
 * @param params Damage parameters.
 */
void Events_ApplyFlag100RadialKnockback(s32 source, s32 target, s32 kind, Triple position, struct IntPair params) {
    Events_ApplyDamageEvent(source, target, kind, *(CVector3 *)&(position), *(Shared_DamageParameters *)&(params), 1, 1, 0x100);
}

/**
 * Contact handler for falloff damage with damage flag 0x200.
 *
 * @behavior Calls Events_ApplyDamageEvent with falloff and no turning.
 * @param source Actor that receives the damage.
 * @param target Actor or object that deals it.
 * @param kind Event kind, passed on.
 * @param position Hit position.
 * @param params Damage parameters.
 */
void Events_ApplyFlag200RadialDamage(s32 source, s32 target, s32 kind, Triple position, struct IntPair params) {
    Events_ApplyDamageEvent(source, target, kind, *(CVector3 *)&(position), *(Shared_DamageParameters *)&(params), 1, 0, 0x200);
}

/**
 * Contact handler for falloff damage and turning with damage flag 0x200.
 *
 * @behavior Calls Events_ApplyDamageEvent with falloff and turning.
 * @param source Actor that receives the damage.
 * @param target Actor or object that deals it.
 * @param kind Event kind, passed on.
 * @param position Hit position.
 * @param params Damage parameters.
 */
void Events_ApplyFlag200RadialKnockback(s32 source, s32 target, s32 kind, Triple position, struct IntPair params) {
    Events_ApplyDamageEvent(source, target, kind, *(CVector3 *)&(position), *(Shared_DamageParameters *)&(params), 1, 1, 0x200);
}

/**
 * Contact handler for falloff damage with damage flag 0x400.
 *
 * @behavior Calls Events_ApplyDamageEvent with falloff and no turning.
 * @param source Actor that receives the damage.
 * @param target Actor or object that deals it.
 * @param kind Event kind, passed on.
 * @param position Hit position.
 * @param params Damage parameters.
 */
void Events_ApplyFlag400RadialDamage(s32 source, s32 target, s32 kind, Triple position, struct IntPair params) {
    Events_ApplyDamageEvent(source, target, kind, *(CVector3 *)&(position), *(Shared_DamageParameters *)&(params), 1, 0, 0x400);
}

/* EVENTS_PLAYTEAMCLIP.CPP */

/**
 * Applies falloff damage with damage flag 0x200 for the height-limited handler.
 *
 * @behavior Calls Events_ApplyDamageEvent with falloff and no turning.
 * @param sourceActor Actor that receives the damage.
 * @param target Actor or object that deals it.
 * @param kind Event kind, passed on.
 * @param position Hit position.
 * @param params Damage parameters.
 */
static inline void fire(char *sourceActor, s32 target, s32 kind, Triple position, struct IntPair params)
{
    Events_ApplyDamageEvent((void *)sourceActor, target, kind, *(CVector3 *)&position, *(Shared_DamageParameters *)&params, 1, 0, 0x200);
}

/**
 * Contact handler for falloff damage and turning with damage flag 0x400.
 *
 * @behavior Calls Events_ApplyDamageEvent with falloff and turning.
 * @param source Actor that receives the damage.
 * @param target Actor or object that deals it.
 * @param kind Event kind, passed on.
 * @param position Hit position.
 * @param params Damage parameters.
 */
void Events_ApplyFlag400RadialKnockback(s32 source, s32 target, s32 kind, Triple position, struct IntPair params) {
    Events_ApplyDamageEvent((void *)source, target, kind, *(CVector3 *)&position, *(Shared_DamageParameters *)&params, 1, 1, 0x400);
}

/**
 * Starts the event clips of a contact for a player's own effect pool or for the world.
 *
 * @behavior A player source starts them in the effect pool of the target context's resource at the origin; any other source starts them in g_controllerRumblePool at the event position. Both use the parameter group and two scaled values.
 * @param sourceActor Actor that selects the pool.
 * @param targetContext Context that reaches the player's pool; read only for a player source.
 * @param eventKind Not read.
 * @param emitterPosition Event position.
 * @param emitterParams Clip group and the two values before scaling.
 */
void Events_StartActorEmitter(LevelActor *sourceActor, ContextEventsStartActorEmitter *targetContext, s32 eventKind, Triple emitterPosition, ParamsEventsStartActorEmitter emitterParams) {
    void *resource;

    if ((sourceActor->kind == 1) && (sourceActor->flags & 0x300000)) {
        resource = &((ControllerProfile *)targetContext->actor.player->weaponAnimation)->effectPool;
        emitterPosition.x = 0;
        emitterPosition.y = 0;
        emitterPosition.z = 0;
    } else {
        resource = &g_controllerRumblePool;
    }

    CScene_StartEventClips(&g_world, resource, emitterParams.value, emitterPosition, emitterParams.angle * *(&k_eventEmitterAngleConstants + 1), emitterParams.scale * k_eventEmitterAndClipScaleConstants);;
}

/**
 * Contact handler for event kinds with no effect.
 *
 * @behavior Does nothing.
 * @param unusedSource Not read.
 * @param unusedTarget Not read.
 * @param unusedKind Not read.
 * @param unusedPosition Not read.
 */
void Events_IgnoreEvent(int unusedSource, int unusedTarget, int unusedKind, int unusedPosition, ...)
{
  int constantTrue;
  float constantTrueFloat;
  constantTrue = 1;
  constantTrueFloat = (float) constantTrue;
  if (constantTrueFloat)
  {
  }
}

/**
 * Plays a clip sound when the event's team matches the actors.
 *
 * @behavior Does nothing while the clock is paused. A kind 0 second actor plays only if the first actor's definition team matches; a kind 1 one only if its mask has the team bit, with a volume scale from session flags. Other kinds always play.
 * @param sourceActor Actor whose definition team is compared.
 * @param targetActor Actor whose kind selects the test and the sound owner.
 * @param unusedEventKind Not read.
 * @param soundPosition World position of the sound.
 * @param clipParams Sound id and team number.
 */
void Events_PlayTeamClip(LevelActor *sourceActor, LevelActor *targetActor, s32 unusedEventKind, CVector3 soundPosition,
                   EventCounterParameters clipParams) {
    s32 *global = &g_gameSession.clockPaused;
    s32 selected;
    f32 scale;

    scale = (&k_eventEmitterAndClipScaleConstants)[1];
    selected = -1;
    if (global[0] != 0) {
        return;
    }

    switch (targetActor->kind) {
    case 0:
        if (sourceActor->definition->first != clipParams.team) {
            return;
        }
        selected = targetActor->resourceFlags;
        break;
    case 1:
        if (targetActor->definition->kind == targetActor->kind) {
            if (global[-371] & 0x40) {
                scale = k_teamClipPrimaryFlagScale;
            } else if (global[-371] & 0x20) {
                scale = k_teamClipSecondaryFlagScale;
            }
        }
        if (((u32)targetActor->mask & (1 << clipParams.team)) == 0) {
            return;
        }
        break;
    }

    SoundElement_PlayPositionedSoundWithScale(clipParams.value, soundPosition, 0, selected, scale);
}

/**
 * Spawns an actor effect only when the filter's team test passes.
 *
 * @behavior Filter type 0 requires the actor's team to equal the parameter team and type 1 requires that team's bit in the filter mask; other types always pass. On a pass it calls Barrel_SpawnActorEffect.
 * @param actor Level actor that receives the effect.
 * @param filter Object whose type and mask select the test.
 * @param unusedEventKind Not read.
 * @param position Effect position.
 * @param effectParams First word is the effect number, second the team.
 */
void Events_SpawnFilteredActorEffect(void *actor, Filter *filter, s32 unusedEventKind, Triple position, struct IntPair effectParams) {
    switch (filter->actor.category) {
    case 0:
        if (((LevelActor *)actor)->team != effectParams.second) {
            return;
        }
        break;
    case 1:
        if (!(filter->actor.intelligence.modelFlags & (filter->actor.category << effectParams.second))) {
            return;
        }
        break;
    }
    Barrel_SpawnActorEffect(actor, effectParams.first, position, 0);
}

/**
 * Contact handler that damages only when the event height is close to the actor's.
 *
 * @behavior When the event lies no further above the actor than k_eventLowerHeightRange or below it than k_eventUpperHeightRange, applies falloff damage with flag 0x200.
 * @param sourceActor Actor that receives the damage.
 * @param target Actor or object that deals it.
 * @param kind Event kind, passed on.
 * @param eventPosition Event position.
 * @param params Damage parameters.
 */
void Events_FireWithinHeightRange(LevelActor *sourceActor, s32 target, s32 kind, struct TripleEventsFireWithinHeightRange eventPosition, struct IntPair params)
{
    LevelActor *actor = sourceActor;
    f32 d = actor->position0.y - eventPosition.y;

    if (d < 0.0f ? -d <= k_eventLowerHeightRange : d <= k_eventUpperHeightRange) {
        fire(sourceActor, target, kind, *(Triple *)&eventPosition, params);
    }
}

/**
 * Sets one bit in the event word of a kind 1 actor.
 *
 * @behavior ORs in 1 shifted by the fourth word counted from eventPositionBase; other actor kinds are unchanged.
 * @param sourceActor Actor to change.
 * @param targetActor Not read.
 * @param eventKind Not read.
 * @param eventPositionBase First of four consecutive argument words.
 * @param eventPositionY Second word.
 * @param eventPositionZ Third word.
 * @param eventParams Fourth word, the bit number.
 * @hazard Indexes past one parameter into the following stack arguments, which requires them to be contiguous.
 */
void Events_SetActorEventBit(void *sourceActor, s32 targetActor, s32 eventKind, s32 eventPositionBase, s32 eventPositionY, s32 eventPositionZ, s32 eventParams) {
    u8 actorKind = ((LevelActor *)sourceActor)->kind;
    if (actorKind == 1) {
        s32 *p = &eventPositionBase;
        ((LevelActor *)sourceActor)->renderFlags = ((LevelActor *)sourceActor)->renderFlags | (actorKind << p[3]);
    }
}

/**
 * Clears one bit in the event word of a kind 1 actor.
 *
 * @behavior Clears the bit numbered by the fourth word counted from eventPositionWord; other actor kinds are unchanged.
 * @param actor Actor to change.
 * @param targetActor Not read.
 * @param eventKind Not read.
 * @param eventPositionWord First of four consecutive argument words.
 * @param eventPositionY Second word.
 * @param eventPositionZ Third word.
 * @param eventParams Fourth word, the bit number.
 * @hazard Indexes past one parameter into the following stack arguments, which requires them to be contiguous.
 */
void Events_ClearActorEventBit(void *actor, s32 targetActor, s32 eventKind, s32 eventPositionWord, s32 eventPositionY, s32 eventPositionZ, s32 eventParams) {
    u8 actorKind = ((LevelActor *)actor)->kind;
    if (actorKind == 1) {
        s32 *p = &eventPositionWord;
        ((LevelActor *)actor)->renderFlags = ((LevelActor *)actor)->renderFlags & ~(actorKind << p[3]);
    }
}

/* EVENTS_SPAWNATTACHEDEFFECT.CPP */

/**
 * Spawns a scene animation effect at an actor and links it to its host where the kind requires.
 *
 * @behavior Spawns at the source position with its velocity (none for actor kind 0). Kind 1036 starts at the current collision actor's stored point and follows the host's effect resource. Kinds 1140 to 1143 link to the host player, or are released at once for a non-player host.
 * @param source Actor that supplies the position, velocity and model.
 * @param hostObject Level actor the effect may attach to.
 * @param eventKind Not read.
 * @param spawn Effect kind and uniform size; its position is overwritten.
 * @note DE builds ignore kind 801.
 */
void Events_SpawnAttachedEffect(LevelActor *source, void *hostObject, s32 eventKind, Spawn spawn) {
    LevelActor *host = (LevelActor *)hostObject;
    Vec3f scale;
    Vec3f velocity;
    EffectEventsSpawnAttachedEffect *effect;
    void *storage;
    EffectEventsSpawnAttachedEffect *partner;

#if defined(VERSION_DE)
    if (spawn.kind == 801) {
        return;
    }
#endif
    if (source->kind == 0) {
        velocity.x = 0;
        velocity.y = 0;
        velocity.z = 0;
    } else {
        velocity = source->position1;
    }
    spawn.position = source->position0;
    scale.x = spawn.size;
    scale.y = spawn.size;
    scale.z = spawn.size;
    if (spawn.kind == 1036) {
        spawn.position = *(CVector3 *)&g_collisionCurrentActor->vecE4;
        velocity.x = 0;
        velocity.y = 0;
        velocity.z = 0;
    }
    storage = Animpool_SpawnAnimationObject(&g_sceneEffectPool, spawn.kind, source->region, spawn.position, 0.0f, velocity, scale, 0);
    effect = storage;
    if (effect == 0) {
        return;
    }
    if (spawn.kind == 1036) {
        effect->target = Particle_GetEffectResource(host);
        effect->offset.x = ((CVector3 *)&g_collisionCurrentActor->vecF0)->x;
        effect->offset.y = ((CVector3 *)&g_collisionCurrentActor->vecF0)->y;
        effect->offset.z = ((CVector3 *)&g_collisionCurrentActor->vecF0)->z;
    } else if ((unsigned)(spawn.kind - 1140) < 4) {
        if (host->kind == 1 && (host->flags & 0x300000)) {
            partner = ((Player *)host->controller);
            if (partner != 0) {
                partner->child = effect;
                effect->scale = partner->scale;
            }
        } else {
            Animpool_ReleaseSceneEffect(effect);
        }
    }
}

/**
 * Spawns a pooled model effect at an actor's position.
 *
 * @behavior Calls SetN64_SpawnModelEffect on g_modelEffectPool with zero rotation, owner and lifetime. The scale parameter has no effect.
 * @param sourceActor Not read.
 * @param targetActor Actor that supplies the position.
 * @param eventKind Not read.
 * @param eventPosition Not read.
 * @param effectParams Model id of the effect; its scale is unused.
 * @return The effect slot, or null.
 */
void *Events_SpawnPositionedEffect(LevelActor *sourceActor,LevelActor *targetActor, s32 eventKind, Triple eventPosition, Extra effectParams) {
    CVector3 scale;
    Triple zero;

    zero.x = 0;
    zero.y = 0;
    zero.z = 0;
    scale.x = effectParams.scale;
    scale.y = effectParams.scale;
    scale.z = effectParams.scale;
    return SetN64_SpawnModelEffect((intptr_t)&g_modelEffectPool, 0, effectParams.id, *(CVector3 *)&zero, targetActor->position0, 0, 0.0f);
}

/**
 * Plays a positioned team sound when the actor's motion index matches the team.
 *
 * @behavior Silent when front-end status byte 7 is set or the motion index differs from the team. A kind 0 source passes its resource flags as sound owner; a kind 1 source with an actor of definition kind 1 takes its volume from settings flags 0x40 and 0x20.
 * @param actor Actor that receives the event.
 * @param source Actor that caused it.
 * @param eventKind Not read.
 * @param position World position of the sound.
 * @param params Sound id and team number.
 */
void Events_PlayTeamEffect(LevelActor *actor, LevelActor *source, s32 eventKind,
                     CVector3 position, EventCounterParameters params) {
    f32 gain = k_positionedSoundDefaultGain;
    s32 owner = -1;
    u8 kind;
    if (g_frontendScreenStatus.status[7] == 0 && InstHdr_GetActorMotionIndex(actor) == params.team) {
        kind = source->kind;
        switch (kind) {
        case 0:
            owner = source->resourceFlags;
            break;
        case 1:
            if (actor->definition->kind == kind) {
                if (g_frontendScreenStatus.settings.flags & 0x40) {
                    gain = k_positionedSoundAlternateGain;
                }
                if (g_frontendScreenStatus.settings.flags & 0x20) {
                    gain = k_nearbyPlayerBlastConstants[0];
                }
            }
            break;
        }
        SoundElement_PlayPositionedSoundWithScale(params.value, position, 0, owner, gain);
    }
}

/* EVENTS_INCREMENTNEARBYPLAYERCOUNTER.CPP */

/**
 * Contact handler that starts a looping sound on a kind 1 actor.
 *
 * @behavior When the clock runs and the second actor is kind 1, calls Barrel_SetLoopingSound with its behavior state.
 * @param sourceActor Not read.
 * @param object Actor that plays the loop; may be null.
 * @param third Not read.
 * @param pair Not read.
 * @param fifth Not read.
 * @param sixth Sound id.
 */
void Events_SetActorLoopingSound(void *sourceActor, LevelActor *object, s32 third, struct IntPair pair, s32 fifth, s32 sixth) {
    if (g_gameSession.clockPaused == 0 && object != 0 && object->kind == 1) {
        do {
            Barrel_SetLoopingSound(object, &(object)->behaviorFlags, sixth);
        } while (0);
    }
}

/**
 * Contact handler that stops the looping sound of a kind 1 actor.
 *
 * @behavior When the second actor is kind 1, calls Barrel_StopActorLoopingSound with its behavior state.
 * @param sourceActor Not read.
 * @param object Actor whose loop stops; may be null.
 * @param third Not read.
 * @param pair Not read.
 */
void Events_StopActorLoopingSound(void *sourceActor, LevelActor *object, s32 third, struct IntPair pair) {
    if (object != 0 && object->kind == 1) {
        Barrel_StopActorLoopingSound(object, &(object)->behaviorFlags);
    }
}

/**
 * Adds to a nearby player's event counter, more the closer the player is to the event actor.
 *
 * @behavior For a player-controlled source actor whose owner has pickupEffectToggle set and lies within the radius of player, adds the damage times the remaining fraction of the squared radius to the owner's capped counter.
 * @param sourceActor Actor whose owning player gains the counter.
 * @param player Object whose position is the centre.
 * @param unusedKind Not read.
 * @param blast Radius, scaled to world units, and the full counter amount.
 */
void Events_IncrementNearbyPlayerCounter(LevelActor *sourceActor, Player *player, s32 unusedKind, Blast blast) {
    CVector3 delta;
    Player *owner;
    f32 range;
    f32 dist;

    if (sourceActor->kind == 1 && (sourceActor->flags & 0x300000) != 0) {
        owner = (Player *)sourceActor->controller;
        if (owner->pickupEffectToggle != 0) {
            range = (f32)blast.radius * k_nearbyPlayerBlastConstants[1];
            Graphu64_SubtractVectors(&delta, &owner->pos, &player->pos);
            dist = delta.x * delta.x + delta.y * delta.y + delta.z * delta.z;
            range = range * range;
            if (range < dist) {
                return;
            }
            Playerai_AddCappedEventCounter(owner, (s32)(((range - dist) / range) * (f32)blast.damage) & 0xFFFF);
        }
    }
}

/**
 * Contact handler that sets an actor's effect mode.
 *
 * @behavior Writes the low byte of the blast radius word to actor->effectMode.
 * @param actor Actor to change.
 * @param unusedTarget Not read.
 * @param unusedKind Not read.
 * @param blast Parameter record; only its radius word is read.
 */
void Events_SetActorEffectMode(LevelActor *actor, int unusedTarget, int unusedKind, Blast blast) {
    actor->effectMode = (u8)blast.radius;
}

/**
 * Contact handler that switches an actor's sound, flags and scene effect off.
 *
 * @behavior Stops the looping sound, sets behavior flag 0x20, clears actor flags 0x10000, 0x2000 and 0x100 and, when flag 0x80000 is set, releases the actor as a scene effect.
 * @param object Actor to deactivate.
 * @param second Not read.
 * @param third Not read.
 * @param pair Not read.
 */
void Events_DeactivateActor(LevelActor *object, s32 second, s32 third, struct IntPair pair) {
    Barrel_StopActorLoopingSound(object, &(object)->behaviorFlags);
    (object)->behaviorFlags |= 0x20;
    (object)->flags &= 0xFFFEFFFF;
    (object)->flags &= ~0x2000;
    (object)->flags &= ~0x100;
    if ((object)->flags & 0x80000) {
        Animpool_ReleaseSceneEffect(object);
    }
}

/* EVENTS_APPLYDAMAGEREACTION_DATA.CPP */



/* EVENTS_ADJUSTWEAPONHITPOSITION_DATA.CPP */





/* EVENTS_FLOAT_CONSTANT_WORDS_800_C443_C.CPP */



/* EVENTS.CPP */



/* EVENTS_FIREWITHINHEIGHTRANGE_DATA.CPP */



/* EVENTS_PLAYTEAMEFFECT_DATA.CPP */



/* SCENE_EFFECT_TUNING_CONSTANTS.CPP */

/* Retained data for this translation unit. */

const float k_eventsApplydamagereactionDataFloatConstants[8] = {
    1.0f, 2.0e+01f, 1.0f, 1.0e+01f, 12.0f, 10.24f,
    1.0f, 0.5f,
};

const float g_weaponHitPositionHalf[1] = {
    0.5f,
};

const float k_eventsAdjustweaponhitpositionDataFloatConstants[2] = {
    0.04f, 102.399994f,
};

const float k_eventsFloatConstants[2] = {
    1.0f, 1.0f,
};

const float k_eventsTrailingFloatConstants[7] = {
    12.0f, 10.24f, 1.0f, 10.24f, 10.24f, 10.24f,
    0.003921569f,
};

const float k_eventsFirewithinheightrangeDataFloatConstants[5] = {
    1.0f, 2.5f, 0.35f, 76.799995f, 76.799995f,
};

const float k_eventsPlayteameffectDataFloatConstants[3] = {
    1.0f, 2.5f, 0.35f,
};

const float g_Events_IncrementNearbyPlayerCounterConstants[1] = {
    10.24f,
};

float k_damageDefaultScale = 1.0f;
