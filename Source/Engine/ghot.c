#include "Engine/ghot.h"
#include "Fx/externs.h"
#include "Common/animationtriggerdefinition.h"
#include "System/engine_data_source.h"
#include "Particle/particle_spawneffectgroup.h"

/* GHOT.CPP */

/**
 * Runs the per-frame effects of the model attachment points that an actor's render flags enable.
 *
 * @behavior Skips entries whose effect mask shares no bit with the actor render flags. It transforms each entry's local position by its bone matrix, scales it by 1/65536 and acts on the mask: most bits spawn a fixed actor effect, 0x10000000 stores secondaryAttachmentPosition, and 64 stores attachmentPosition and spawns particle groups for the matching poses. Bits 0x800000 to 0x4000000 deliver a type 3 contact effect with particle life range 5 to 20.
 * @param effectAttachments First of the attachment entries; each gives a local position, an effect mask and a bone index.
 * @param attachmentsRemaining Number of entries to walk.
 * @param attachmentMatrices Bone matrices, indexed by each entry's bone index.
 * @param actor Actor that owns the attachments; supplies the render flags, definition kind and pose, and receives the stored positions.
 * @param attachmentNodes Node table indexed by bone index; a node whose first byte is 5 adds effect flag 2.
 * @note The mask is matched as a whole value, so an entry with several bits set runs none of the cases. Masks 2 and 8 spawn effects only in non-DE builds.
 * @note Mask 64 emits particle group 138 for definition kind 1 at animation marker 33, or kind 11 in player pose 38; it also emits group 230 while motionThreshold is below the emission threshold.
 */
void Ghot_DispatchAttachmentEffects(ModelAttachmentEffect *effectAttachments, s32 attachmentsRemaining, struct MatrixF *attachmentMatrices, LevelActor *actor, AttachmentTable *attachmentNodes) {
    Triple pos;
    Triple mapped;
    Triple zero;
    CQuatern rotation;
    AttachmentEffectArgs params;
    struct Node75 *room;
    f32 actorParticleScale;
    f32 lifetime;
    s32 actorDefinitionKind;
    s32 attachmentEffectFlags;
    s32 particleLifeRange;
    u16 attachmentNodeIndex;
    u32 attachmentMask;
    u8 *node;
    AttachmentEffectBinding *effectBinding;

    attachmentsRemaining = attachmentsRemaining - 1;
    if (attachmentsRemaining != -1) {
        do {
            effectBinding = (void *)&effectAttachments->effectMask;
            if (effectBinding->effectMask & actor->renderFlags) {
                attachmentNodeIndex = effectBinding->boneIndex;
                node = &attachmentNodes->nodes[0].materialType + attachmentNodeIndex * attachmentNodes->stride;
                attachmentEffectFlags = (*node == 5) * 2;
                Graphu64_TransformPoint(&attachmentMatrices[attachmentNodeIndex], effectAttachments, &pos);
                Graphu64_ScaleVector(&pos, &pos, 0.000015258789f);
                particleLifeRange = 0;
                attachmentMask = effectBinding->effectMask;
                switch (attachmentMask) {                  /* irregular */
#if !defined(VERSION_DE)
                case 2:
                    Barrel_SpawnActorEffect(actor, 81, pos, attachmentEffectFlags);
                    break;
                case 8:
                    Barrel_SpawnActorEffect(actor, 92, pos, attachmentEffectFlags);
                    break;
#endif
                case 1:
                case 4:
                case 16:
                case 32:
                    break;
                case 64:
                    actor->attachmentPosition = *(CVector3 *)&pos;
                    actorDefinitionKind = actor->definition->kind;
                    if (((actorDefinitionKind == 1) && (actor->animationMarker == 33)) || ((actorDefinitionKind == 11) && (((Player *)actor->controller)->pose == 38))) {
                        InstHdr_CopyActorPositionAndModel(actor, *(CVector3 *)&pos, &mapped, &room, 0, 1);
                        rotation = Graphu64_BuildDirectionQuaternion((Triple *)&actor->attachmentDirection);
                        zero.x = 0;
                        zero.y = 0;
                        zero.z = 0;
                        if (actor->motionThreshold <
#if defined(VERSION_US)
                            g_attachmentParticleEmissionThreshold
#elif defined(VERSION_EU)
                            g_attachmentParticleEmissionThreshold
#elif defined(VERSION_EU_X)
                            g_attachmentParticleEmissionThreshold
#elif defined(VERSION_DE)
                            g_attachmentParticleEmissionThresholdDe
#else
                            g_attachmentParticleEmissionThreshold
#endif
                        ) {
                            Particle_SpawnEffectGroup((struct EffectSystem *)&g_actorParticleEffectSystem[0], actor, actor, 0, 0, 230, *(CVector3 *)&zero, rotation, *(CVector3 *)&mapped, 0, -1, attachmentEffectFlags | 1);
                        }
                        Particle_SpawnEffectGroup((struct EffectSystem *)&g_actorParticleEffectSystem[0], actor, actor, 0, 0, 138, *(CVector3 *)&zero, rotation, *(CVector3 *)&mapped, 0, -1, attachmentEffectFlags | 1);
                    }
                    break;
                case 128:
                    Barrel_SpawnActorEffect(actor, 172, pos, attachmentEffectFlags);
                    break;
                case 0x100:
                    Barrel_SpawnActorEffect(actor, 173, pos, attachmentEffectFlags);
                    break;
                case 0x200:
                    Barrel_SpawnActorEffect(actor, 174, pos, attachmentEffectFlags);
                    break;
                case 0x400:
                    Barrel_SpawnActorEffect(actor, 175, pos, attachmentEffectFlags);
                    break;
                case 0x800:
                    Barrel_SpawnActorEffect(actor, 176, pos, attachmentEffectFlags);
                    break;
                case 0x1000:
                    Barrel_SpawnActorEffect(actor, 177, pos, attachmentEffectFlags);
                    break;
                case 0x2000:
                    Barrel_SpawnActorEffect(actor, 178, pos, attachmentEffectFlags);
                    break;
                case 0x4000:
                    Barrel_SpawnActorEffect(actor, 179, pos, attachmentEffectFlags);
                    break;
                case 0x8000:
                    Barrel_SpawnActorEffect(actor, 180, pos, attachmentEffectFlags);
                    break;
                case 0x10000:
                    Barrel_SpawnActorEffect(actor, 181, pos, attachmentEffectFlags);
                    break;
                case 0x20000:
                    Barrel_SpawnActorEffect(actor, 182, pos, attachmentEffectFlags);
                    break;
                case 0x40000:
                    Barrel_SpawnActorEffect(actor, 183, pos, attachmentEffectFlags);
                    break;
                case 0x80000:
                    Barrel_SpawnActorEffect(actor, 184, pos, attachmentEffectFlags);
                    break;
                case 0x100000:
                    Barrel_SpawnActorEffect(actor, 185, pos, attachmentEffectFlags);
                    break;
                case 0x200000:
                    Barrel_SpawnActorEffect(actor, 186, pos, attachmentEffectFlags);
                    break;
                case 0x400000:
                    Barrel_SpawnActorEffect(actor, 187, pos, attachmentEffectFlags);
                    break;
                case 0x20000000:
                    Barrel_SpawnActorEffect(actor, 489, pos, attachmentEffectFlags);
                    break;
                case 0x40000000:
                    Barrel_SpawnActorEffect(actor, 490, pos, attachmentEffectFlags);
                    break;
                case SIGN_BIT_32:
                    Barrel_SpawnActorEffect(actor, 491, pos, attachmentEffectFlags);
                    break;
                case 0x8000000:
                    Barrel_SpawnActorEffect(actor, 284, pos, attachmentEffectFlags);
                    break;
                case 0x10000000:
                    actor->secondaryAttachmentPosition = *(CVector3 *)&pos;
                    break;
                case 0x800000:
                    particleLifeRange = 5;
                    break;
                case 0x1000000:
                    particleLifeRange = 10;
                    break;
                case 0x2000000:
                    particleLifeRange = 15;
                    break;
                case 0x4000000:
                    particleLifeRange = 20;
                    break;
                }
                if (particleLifeRange != 0) {
                    actorParticleScale = Gobjinst_GetModelParticleScale(actor);
                    params.fields.lifeRange = particleLifeRange << 8;
                    params.fields.countRange = 0;
                    params.fields.countBase = 0;
                    params.fields.modifier = 0;
                    params.fields.chance = 0;
#if defined(VERSION_US)
                    lifetime = g_attachmentParticleLifetimeBase;
#elif defined(VERSION_EU)
                    lifetime = g_attachmentParticleLifetimeBase;
#elif defined(VERSION_EU_X)
                    lifetime = g_attachmentParticleLifetimeBase;
#elif defined(VERSION_DE)
                    lifetime = g_attachmentParticleLifetimeBaseDe;
#else
                    lifetime = g_attachmentParticleLifetimeBase;
#endif
                    lifetime /= actorParticleScale;
#if defined(VERSION_US)
                    lifetime *= g_attachmentParticleLifetimeScale;
#elif defined(VERSION_EU)
                    lifetime *= g_attachmentParticleLifetimeScale;
#elif defined(VERSION_EU_X)
                    lifetime *= g_attachmentParticleLifetimeScale;
#elif defined(VERSION_DE)
                    lifetime *= g_attachmentParticleLifetimeScaleDe;
#else
                    lifetime *= g_attachmentParticleLifetimeScale;
#endif
                    params.fields.lifeBase = (s16)(s32)lifetime;
                    Events_DeliverContactEffect(actor, actor, 3, -1, *(CVector3 *)&pos, *(ContactEffectStyle *)&params);
                }
            }
            effectAttachments++;
            attachmentsRemaining -= 1;
        } while (attachmentsRemaining != -1);
    }
}

#if defined(VERSION_EU) || defined(VERSION_EU_X) || defined(VERSION_US) || defined(VERSION_US_REV1)
const float g_dispatchAttachmentEffectsConstants[3] = {
    15.0f, 5.0f, 256.0f,
};
#endif

/* GEOMETRY_DRAWBLENDPARTS.CPP */






#if defined(VERSION_DE)

const float g_geometryMaterialSetupConstantsDe[3] = {
    15.0f, 5.0f, 256.0f,
};
#endif
