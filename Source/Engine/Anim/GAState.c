#include "Game/builddirectionmatrix.h"
#include "Scene/cache_allocateresourceat.h"
#include "System/polytrak2_interpolatejointquaternion.h"
#include "Engine/Anim/BitArray.h"
#include "Engine/session.h"
#include "Engine/Anim/GAState.h"
#include "Engine/Anim/compressed_motion.h"
#include "Scene/cache_allocatememory.h"
#include "Common/animation_pool.h"
#include "Game/soundinfo.h"

/* GASTATE.CPP */

/**
 * Requests a clip's animation resource and fills the track from it once it is resident.
 *
 * @behavior An id of -1 clears the resource pointer. Otherwise it locates the clip, requests it from the cache
 *    with the animation callback and stores the handle. When retained, it sets the track's frame count, current
 *    clip id and length from the resource sections.
 * @param anim Track that receives the resource.
 * @param table Pack table that holds the clip.
 * @param key Key of the clip set in the table.
 * @param id Clip id, or -1 to clear the track's resource.
 * @return 1 when the clip is resident and the track was filled, otherwise 0.
 */
static inline s32 load(Anim *anim, s32 table, s32 key, s32 id) {
    s32 size;
    s32 clip;
    void *header;

    if (id == -1) {
        anim->resource = 0;
        return 0;
    }
    clip = SetN64_LocatePackSection(table, key, id, &size);
    anim->resource = Cache_RequestResource(0, clip, clip, size, 4, anim, &Gastate_AnimationResourceCallbackEntry, &g_animationText, 0);
    if (Gastate_IsAnimationResourceRetained(anim) == 0) {
        return 0;
    }
    header = Polytrak2_GetResidentResource(anim);
    anim->frames = ((u16 *)SetN64_GetPackSection(header, 0))[3];
    anim->current = id;
    anim->length = ((u16 *)SetN64_GetPackSection(SetN64_GetPackSection(header, 3), 0))[1];
    return 1;
}


/**
 * Converts an unsigned word to a double through a signed conversion.
 *
 * @behavior Converts the word as signed and adds the pointed-to correction when its top bit is set.
 * @param value Word to convert.
 * @param bias Address of the 2 to the 32 correction, read only for values with the top bit set.
 * @return The unsigned value as a double.
 */
static __inline__ f64 unsignedDouble(u32 value,const f64 *bias) {
    f64 result=(f64)(s32)value;
    if ((s32)value<0) result+=*bias;
    return result;
}

/**
 * Gets the root angle at a fractional frame, holding the last key at the end of the clip.
 *
 * @behavior Reads the angle keys of resource section 0, scales the keys at the frame and the next one (clamped
 *    to the last frame) and interpolates between them with wrap-around.
 * @param anim Track whose resident resource holds the angle keys.
 * @param time Frame position, from 0 to the last frame.
 * @return The interpolated angle.
 */
static __inline__ f32 wrapAngle(CGameAnimateState_t *anim,f32 time) {
    s16 *keys;
    s32 first,next,last;
    keys=((AngleKeys *)SetN64_GetPackSection(Polytrak2_GetResidentResource(anim),0))->keys;
    first=(s32)time;
    next=first+1;
    last=anim->frames-1;
    if(next<last) last=next;
    return Graphu64_InterpolateWrappedValue(time-(f32)first,(f32)keys[first]*g_rootMotionWrappedAngleScale,(f32)keys[last]*g_rootMotionWrappedAngleScale);
}

/**
 * Switches a track to its pending clip when allowed, otherwise refreshes the current clip.
 *
 * @behavior With blend set and next differing from current, it marks the track active and loads next. On success
 *    it optionally saves the outgoing state into previous, restarts the track on the new clip at time 0 and
 *    reports 1. If the load fails or no switch is wanted it reports 0 and reloads the current clip.
 * @param anim Animation track to update.
 * @param table Pack table to load from.
 * @param key Key of the animation set.
 * @param blend Nonzero to allow switching to the pending clip.
 * @param switched Optional out flag, 1 when the switch succeeded.
 * @param previous Optional out copy of the outgoing track, taken only on a successful switch.
 */
void Gastate_SwitchRequestedAnimation(Anim *anim, s32 table, s32 key, s32 blend, s32 *switched, Anim *previous) {
    s32 current;
    s32 next;
    Anim saved;

    current = anim->current;
    next = anim->next;
    if (next != current && blend != 0) {
        anim->active = 1;
        saved = *anim;
        if (load(anim, table, key, next)) {
            if (previous != 0) {
                *previous = saved;
                previous->current = current;
                previous->next = current;
                previous->active = 1;
            }
            anim->current = next;
            anim->next = next;
            anim->time = 0;
            anim->blending = 0;
            anim->active = 1;
            if (switched != 0) {
                *switched = 1;
            }
            return;
        }
        if (switched != 0) {
            *switched = 0;
        }
        load(anim, table, key, current);
        return;
    }
    if (switched != 0) {
        *switched = 0;
    }
    load(anim, table, key, current);
}

/**
 * Advances an animation by one game step and returns the root motion it produced.
 *
 * @behavior A forced-end actor flag (0x08000000) first jumps to the last frame, fires the events up to it and is
 *    cleared. The time then advances by elapsed time, clip rate and a scale, firing events. Past the last frame
 *    it banks the motion to the end, wraps to the loop start (0 if none), fires the wrapped events and adds the
 *    motion from there.
 * @param animationChannel Animation track with a resident resource; its time, active and blending are written.
 * @param translationDeltaOut Receives the root translation delta of the step.
 * @param angleDeltaOut Receives the wrapped root angle delta of the step.
 * @param rootMotionActor Actor whose flags are tested and which receives the frame events.
 * @note A wrap that would still pass the last frame pins the time to the loop start. A loop start at or past the
 *    last frame clears blending when no clip change is pending and the clip has no events.
 */
void Gastate_AdvanceRootMotion(CGameAnimateState_t *animationChannel, CVector3 *translationDeltaOut, f32 *angleDeltaOut, RootActor *rootMotionActor) {
    CVector3 startRootPosition;
    CVector3 endRootPosition;
    f32 angleSample;
    f32 lastFramePosition;
    f32 angleScale;
    f32 forcedEndFrame;
    f32 wrappedFramePosition;
    f32 previousFramePosition;
    f32 startRootAngle;
    f64 unusedFloat;
    f64 clampedLoopStart;
    f64 eventLoopStart;
    f64 positionLoopStart;
    f64 loopStartDouble;
    s32 followingAngleFrame;
    s32 followingEndAngleFrame;
    s32 unusedValue;
    s32 followingCurrentAngleFrame;
    s16 *startAngleKeys;
    s16 *endAngleKeys;
    s16 *unusedPointer;
    s16 *currentAngleKeys;
    s32 startAngleFrame;
    s32 endAngleFrame;
    s32 unusedValue1;
    s32 currentAngleFrame;
    s32 nextStartAngleFrame;
    s32 nextEndAngleFrame;
    s32 unusedValue2;
    s32 nextCurrentAngleFrame;
    RootClip *rootMotionClip;
    u16 loopStartFrame;
    u32 restartFrame;
    s32 lastFrameIndex;

    void *header;
    header = Polytrak2_GetResidentResource(animationChannel);
    translationDeltaOut->x = 0.0f;
    translationDeltaOut->y = 0.0f;
    translationDeltaOut->z = 0.0f;
    *angleDeltaOut = 0.0f;
    if (rootMotionActor->actor.flags & 0x08000000) {
        forcedEndFrame = (f32) (animationChannel->frames - 1);
        animationChannel->time = forcedEndFrame;
        Gobjinst_DispatchAnimationIntervalEvents(rootMotionActor, animationChannel, 0.0f, forcedEndFrame);
        rootMotionActor->actor.flags = (s32) (rootMotionActor->actor.flags & 0xF7FFFFFF);
    }
    rootMotionClip = SetN64_GetPackSection(header,3);
    rootMotionClip = SetN64_GetPackSection(rootMotionClip,0);
    Polytrak2_SampleVectorTrack(animationChannel, 0, animationChannel->time, &startRootPosition);
    angleSample = animationChannel->time;
    startAngleKeys = ((AngleKeys *)SetN64_GetPackSection(Polytrak2_GetResidentResource(animationChannel), 0))->keys;
    nextStartAngleFrame = animationChannel->frames - 1;
    startAngleFrame = (s32) angleSample;
    followingAngleFrame = startAngleFrame + 1;
    if (followingAngleFrame < nextStartAngleFrame) {
        nextStartAngleFrame = followingAngleFrame;
    }
    angleScale = g_rootMotionAngleScale[0];
    startRootAngle = Graphu64_InterpolateWrappedValue(angleSample - (f32) startAngleFrame, (f32) startAngleKeys[startAngleFrame] * angleScale, (f32) startAngleKeys[nextStartAngleFrame] * angleScale);
    previousFramePosition = animationChannel->time;
    if (!(rootMotionActor->actor.flags & 0x08000000)) {
        animationChannel->time = (f32) (previousFramePosition + (g_frameElapsedTime * rootMotionClip->rate * g_rootMotionFrameAdvanceScale));
    }
    Gobjinst_DispatchAnimationIntervalEvents(rootMotionActor, animationChannel, previousFramePosition, animationChannel->time);
    lastFrameIndex = animationChannel->frames - 1;
    lastFramePosition = (f32) lastFrameIndex;
    if (lastFramePosition < animationChannel->time) {
        Polytrak2_SampleVectorTrack(animationChannel, 0, lastFramePosition, &endRootPosition);
        endAngleKeys = ((AngleKeys *)SetN64_GetPackSection(Polytrak2_GetResidentResource(animationChannel), 0))->keys;
        endAngleFrame = (s32) lastFramePosition;
        followingEndAngleFrame = endAngleFrame + 1;
        nextEndAngleFrame = animationChannel->frames - 1;
        if (followingEndAngleFrame < nextEndAngleFrame) {
            nextEndAngleFrame = followingEndAngleFrame;
        }
        angleSample = Graphu64_InterpolateWrappedValue(lastFramePosition - (f32) endAngleFrame, (f32) endAngleKeys[endAngleFrame] * angleScale, (f32) endAngleKeys[nextEndAngleFrame] * angleScale);
        Graphu64_AddVec3(translationDeltaOut, translationDeltaOut, &endRootPosition);
        Graphu64_SubtractVectors(translationDeltaOut, translationDeltaOut, &startRootPosition);
        *angleDeltaOut += Graphu64_GetWrappedDifference(angleSample, startRootAngle);
        loopStartFrame = rootMotionClip->loopStart;
        restartFrame = 0;
        if (loopStartFrame != 0xFFFF) {
            restartFrame = loopStartFrame;
        }
        loopStartDouble = unsignedDouble(restartFrame, &g_rootMotionRestartUnsignedBias);
        wrappedFramePosition = ((f32) loopStartDouble + animationChannel->time) - lastFramePosition;
        animationChannel->time = wrappedFramePosition;
        if (lastFramePosition < wrappedFramePosition) {
            clampedLoopStart = unsignedDouble(restartFrame, &g_rootMotionClampedRestartUnsignedBias);
            animationChannel->time = (f32) clampedLoopStart;
        }
        if ((restartFrame >= (u32)lastFrameIndex) && (animationChannel->current == animationChannel->next) && (Gastate_GetAnimationEventCount(animationChannel) == 0)) {
            animationChannel->blending = 0;
        }
        eventLoopStart = unsignedDouble(restartFrame, &g_rootMotionEventRestartUnsignedBias);
        Gobjinst_DispatchAnimationIntervalEvents(rootMotionActor, animationChannel, (f32) eventLoopStart, animationChannel->time);
        positionLoopStart = unsignedDouble(restartFrame, &g_rootMotionPositionRestartUnsignedBias);
        Polytrak2_SampleVectorTrack(animationChannel, 0, (f32) positionLoopStart, &startRootPosition);
        startRootAngle = wrapAngle(animationChannel,(f32)unsignedDouble(restartFrame,&g_rootMotionAngleRestartUnsignedBias));
        animationChannel->active = 1;
    }
    Polytrak2_SampleVectorTrack(animationChannel, 0, animationChannel->time, &endRootPosition);
    angleSample = animationChannel->time;
    currentAngleKeys = ((AngleKeys *)SetN64_GetPackSection(Polytrak2_GetResidentResource(animationChannel), 0))->keys;
    nextCurrentAngleFrame = animationChannel->frames - 1;
    currentAngleFrame = (s32) angleSample;
    followingCurrentAngleFrame = currentAngleFrame + 1;
    if (followingCurrentAngleFrame < nextCurrentAngleFrame) {
        nextCurrentAngleFrame = followingCurrentAngleFrame;
    }
    angleSample = Graphu64_InterpolateWrappedValue(angleSample - (f32) currentAngleFrame, (f32) currentAngleKeys[currentAngleFrame] * g_rootMotionCurrentAngleScale, (f32) currentAngleKeys[nextCurrentAngleFrame] * g_rootMotionCurrentAngleScale);
    Graphu64_AddVec3(translationDeltaOut, translationDeltaOut, &endRootPosition);
    Graphu64_SubtractVectors(translationDeltaOut, translationDeltaOut, &startRootPosition);
    *angleDeltaOut += Graphu64_GetWrappedDifference(angleSample, startRootAngle);
}

/* GASTATE_PREPAREANIMATIONFRAMES.CPP */

typedef struct PolytrakScalarSampleMetadata AnimationFramePreparationState;

/**
 * Selects the frames and blend weight used to pose a skeleton from an animation.
 *
 * @behavior Does nothing unless the resource is retained. It fills the bone pair, initial orientation and
 *    translation and rotation frame table pointers, the blend fraction and both frame index pairs, times four.
 *    Past the end, unlooped clips (loop start 0xFFFF) go to frame 0 and looped clips to the loop start.
 * @param state Animation state with the resource handle, frame position, frame count and loop start.
 * @param frames Output frame selection record.
 * @note For looped clips the rotation pair wraps at frame count minus one, the translation pair at frame count.
 */
void Gastate_PrepareAnimationFrames(AnimationFramePreparationState *state, AnimInfo *frames) {
    f32 frameScale;
    f32 scaledCurrentLoopStart;
    f32 scaledNextLoopStart;
    f32 framePosition;
    f32 frameCount;
    f32 floorFramePosition;
    s32 **animationHandle;
    s32 *resource;
    s32 *channels;
    s32 nextRotationLoopStart;
    s32 truncatedBlendFrame;
    s32 truncatedUnloopedFrame;
    s32 truncatedLoopedFrame;
    s32 truncatedTranslationFrame;
    s32 truncatedCurrentLoopStart;
    s32 truncatedNextLoopStart;
    s32 currentRotationLoopStart;
    s32 currentFrame;
    s32 loopStart;
    s32 resourceReady;
    s32 floorFrameIndex;
    s32 nextFrame;
    StridedTable *positions;
    StridedTable *section;

    animationHandle = state->animationHandle;
    if (animationHandle == 0) {
        resourceReady = 0;
    } else {
        resourceReady = Cache_IsResourceRetained(animationHandle) != 0;
    }
    if (resourceReady != 0) {
        resource = *state->animationHandle;
        positions = SetN64_GetPackSection(resource, 1);
        channels = SetN64_GetPackSection(resource, 5);
        SetN64_GetPackSection(channels, 0);
        loopStart = state->loopStart;
        framePosition = state->framePosition;
        frameCount = (f32) state->frameCount;
        frames->boneIndexPairs = positions->data;
        section = SetN64_GetPackSection(resource, 2);
        frames->initialOrientations = section->data;
        frames->translationFrames = SetN64_GetPackSection(channels, 1);
        frameScale = 1.0f;
        frames->rotationFrames = SetN64_GetPackSection(channels, 2);
        if (framePosition >= 0.0f) {
            floorFrameIndex = (s32) framePosition;
            goto block_8;
        }
        truncatedBlendFrame = (s32) framePosition;
        floorFramePosition = (f32) truncatedBlendFrame;
        if (floorFramePosition != framePosition) {
            floorFrameIndex = truncatedBlendFrame - 1;
block_8:
            floorFramePosition = (f32) floorFrameIndex;
        }
        frames->frameBlend = (f32) (framePosition - floorFramePosition);
        if (loopStart == 0xFFFF) {
            loopStart = 0;
            if (framePosition >= 0.0f) {
                currentFrame = (s32) framePosition;
            } else {
                truncatedUnloopedFrame = (s32) framePosition;
                currentFrame = ((f32) truncatedUnloopedFrame == framePosition) ? 0 : 1;
                currentFrame = truncatedUnloopedFrame - currentFrame;
            }
            if (frameCount <= (f32) currentFrame) {
                currentFrame = 0;
            }
            nextFrame = currentFrame + 1;
            if (frameCount <= (f32) nextFrame) {
                nextFrame = 0;
            }
        } else {
            if (framePosition >= 0.0f) {
                currentFrame = (s32) framePosition;
            } else {
                truncatedLoopedFrame = (s32) framePosition;
                currentFrame = ((f32) truncatedLoopedFrame == framePosition) ? 0 : 1;
                currentFrame = truncatedLoopedFrame - currentFrame;
            }
            if ((frameCount - 1.0f) <= (f32) currentFrame) {
                currentRotationLoopStart = state->loopStart;
                if (((f32) (u32) currentRotationLoopStart * frameScale) <= 0.0f) {
                    currentFrame = (s32) ((f32) (u32) currentRotationLoopStart * frameScale);
                } else {
                    currentFrame = ((f32) (s32) ((f32) (u32) currentRotationLoopStart * frameScale) == ((f32) (u32) currentRotationLoopStart * frameScale)) ? 0 : 1;
                    currentFrame = currentFrame + (s32) ((f32) (u32) currentRotationLoopStart * frameScale);
                }
            }
            nextFrame = currentFrame + 1;
            if ((frameCount - 1.0f) <= (f32) nextFrame) {
                nextRotationLoopStart = state->loopStart;
                if (((f32) (u32) nextRotationLoopStart * frameScale) <= 0.0f) {
                    nextFrame = (s32) ((f32) (u32) nextRotationLoopStart * frameScale);
                } else {
                    nextFrame = ((f32) (s32) ((f32) (u32) nextRotationLoopStart * frameScale) == ((f32) (u32) nextRotationLoopStart * frameScale)) ? 0 : 1;
                    nextFrame = nextFrame + (s32) ((f32) (u32) nextRotationLoopStart * frameScale);
                }
            }
        }
        frames->rotationFirst = (s32) (currentFrame * 4);
        frames->rotationNext = (s32) (nextFrame * 4);
        if (framePosition >= 0.0f) {
            currentFrame = (s32) framePosition;
        } else {
            truncatedTranslationFrame = (s32) framePosition;
            currentFrame = ((f32) truncatedTranslationFrame == framePosition) ? 0 : 1;
            currentFrame = truncatedTranslationFrame - currentFrame;
        }
        if (frameCount <= (f32) currentFrame) {
            scaledCurrentLoopStart = (f32) loopStart * frameScale;
            if (scaledCurrentLoopStart <= 0.0f) {
                currentFrame = (s32) scaledCurrentLoopStart;
                nextFrame = currentFrame + 1;
            } else {
                truncatedCurrentLoopStart = (s32) scaledCurrentLoopStart;
                currentFrame = ((f32) truncatedCurrentLoopStart == scaledCurrentLoopStart) ? 0 : 1;
                currentFrame = currentFrame + truncatedCurrentLoopStart;
                nextFrame = currentFrame + 1;
            }
        } else {
            nextFrame = currentFrame + 1;
        }
        if (frameCount <= (f32) nextFrame) {
            scaledNextLoopStart = (f32) loopStart * frameScale;
            if (scaledNextLoopStart <= 0.0f) {
                nextFrame = (s32) scaledNextLoopStart;
                frames->translationFirst = currentFrame * 4;
            } else {
                truncatedNextLoopStart = (s32) scaledNextLoopStart;
                nextFrame = ((f32) truncatedNextLoopStart == scaledNextLoopStart) ? 0 : 1;
                nextFrame = nextFrame + truncatedNextLoopStart;
                        goto block_75;
            }
        } else {
block_75:
            frames->translationFirst = currentFrame * 4;
        }
        frames->translationNext = (s32) (nextFrame * 4);
    }
}

/* GOBJINST_BUILDACTORPOSE_DATA.CPP */

/**
 * Puts an animation track into its empty state.
 *
 * @behavior Sets the current clip to -1, sets active, and clears the next clip, time, frame count, blending and
 *    resource pointer. It does not unlock a held resource.
 * @param record Animation track (Anim) to reset.
 */
void Gastate_ResetAnimationReference(void *record) {
    Anim *record_record = record;
    record_record->current = -1;
    record_record->next = 0;
    record_record->time = 0;
    record_record->frames = 0;
    record_record->blending = 0;
    record_record->active = 1;
    record_record->resource = 0;
}

/**
 * Gives up a track's hold on its cached animation resource.
 *
 * @behavior Unlocks the resource through the cache and clears the track's resource pointer.
 * @param animationState Animation track holding the resource.
 */
void Gastate_ReleaseAnimationResource(struct Anim *animationState) {
    Cache_UnlockResource(0, (struct CacheResourceNode *)animationState->resource);
    animationState->resource = 0;
}

/**
 * Tells whether an animation's resource is resident and retained.
 *
 * @behavior Returns 0 for a null handle, otherwise asks the cache.
 * @param animationState Animation track (Anim) to test.
 * @return 1 when the resource is held, otherwise 0.
 */
s32 Gastate_IsAnimationResourceRetained(void *animationState) {
    Anim *animationRecord = animationState;
    void *animationResourceHandle = animationRecord->resource;
    if (animationResourceHandle == 0) {
        return 0;
    }
    return Cache_IsResourceRetained(animationResourceHandle) != 0;
}

/**
 * Copies out the record stored in section 6 of an animation resource.
 *
 * @behavior Finds section 6 of the resident resource and copies the record into the output.
 * @param animationState Animation whose resource is read. The resource MUST be resident.
 * @param recordOut Receives the copy.
 */
void Gastate_CopyAnimationSectionSix(void *animationState, Six *recordOut) {
    Six *result = (Six *)SetN64_GetPackSection((void *)Polytrak2_GetResidentResource(animationState), 6);

    *recordOut = *result;
}

/**
 * Gets the clip header record of an animation resource, which holds its rate and loop start.
 *
 * @behavior Returns entry 0 of section 3 of the resident resource. No state change of its own.
 * @param animationState Animation whose resource is read.
 * @return Pointer into the resource.
 * @hazard The pointer is valid only while the resource stays resident.
 */
char *Gastate_GetAnimationPoseSection(void *animationState) {
    return SetN64_GetPackSection(SetN64_GetPackSection(Polytrak2_GetResidentResource(animationState), 3), 0);
}

/**
 * Gets the address of an animation's first event entry.
 *
 * @behavior Returns the start of resource section 4 plus eight bytes, past the event count header.
 * @param animationState Animation whose resource is read.
 * @return Address of the first event entry.
 * @hazard The address is valid only while the resource stays resident.
 */
s32 Gastate_GetAnimationEventEntries(void *animationState) {
    return SetN64_GetPackSection(Polytrak2_GetResidentResource(animationState), 4) + 8;
}

/**
 * Gets how many frame events an animation carries.
 *
 * @behavior Reads the count word at the start of section 4 of the resident resource.
 * @param animationState Animation whose resource is read.
 * @return The event count.
 */
s32 Gastate_GetAnimationEventCount(void *animationState) {
    return (((struct AnimationEventHeader *)(SetN64_GetPackSection(Polytrak2_GetResidentResource(animationState), 4)))->eventCount);
}





/**
 * Interpolates the root angle keys at a fractional frame and discards the result.
 *
 * @behavior Reads the 16-bit angle keys of section 0, scales the keys at the frame and the next one (clamped to
 *    the last) and calls Graphu64_InterpolateWrappedValue. Nothing is stored or returned by this C body.
 * @param animationState Animation holding the resource and frame count.
 * @param framePosition Fractional frame position, from 0 to the last frame.
 */
void Gastate_InterpolateFrameAngles(AnimRef *animationState, f32 framePosition) {
    s16 *base;
    s32 count;
    s32 currentAngleFrame;
    s32 followingAngleFrame;
    s32 nextAngleFrame;
    f32 bTerm;
    f32 eTerm;

    base = (s16 *)((ResidentDataChunk *)SetN64_GetPackSection(Polytrak2_GetResidentResource(animationState), 0))->data;
    count = (s16)animationState->count;
    nextAngleFrame = count - 1;
    currentAngleFrame = (s32) framePosition;
    followingAngleFrame = currentAngleFrame + 1;
    if (followingAngleFrame < nextAngleFrame) {
        nextAngleFrame = followingAngleFrame;
    }
    bTerm = (f32) base[currentAngleFrame] * g_animationFrameAngleScale[0];
    eTerm = (f32) base[nextAngleFrame] * g_animationFrameAngleScale[0];
    Graphu64_InterpolateWrappedValue(framePosition - (f32) currentAngleFrame, bTerm, eTerm);
}

/**
 * Requests an animation clip from the resource cache and fills an animation reference from it.
 *
 * @behavior An id of -1 clears the data handle and fails. Otherwise it locates the clip, requests it from the
 *    cache with the animation callback and stores the handle. When retained it copies the id, frame count and
 *    span from the resource sections.
 * @param animationState Animation reference to fill.
 * @param resourceTable Table that holds the pack sections.
 * @param resourceGroup Group within the table.
 * @param animationId Clip id to load, or -1.
 * @return 1 when the clip is ready, otherwise 0.
 */
s32 Gastate_RequestAnimationResource(AnimRef *animationState, s32 resourceTable, s32 resourceGroup, s32 animationId) {
    AnimRef *out = animationState;
    void *resource;
    ResourceEntry *entry;
    u16 value;
    s32 key;
    s32 resourceBytes;

    if (animationId == -1) {
        out->data = 0;
        return 0;
    }

    key = SetN64_LocatePackSection(resourceTable, resourceGroup, animationId, &resourceBytes);
    resource = Cache_RequestResource(0, key, key, resourceBytes, 4, animationState,
                            &Gastate_AnimationResourceCallbackEntry, g_animationText, 0);
    out->data = resource;
    if (!Gastate_IsAnimationResourceRetained(animationState)) {
        return 0;
    }

    resource = Polytrak2_GetResidentResource(animationState);
    entry = SetN64_GetPackSection(resource, 0);
    value = entry->count;
    out->id = animationId;
    out->count = value;
    resource = SetN64_GetPackSection(resource, 3);
    out->span = ((ResourceEntry *)SetN64_GetPackSection(resource, 0))->span;
    return 1;
}

/* BITARRAY.CPP */
const char g_animationText[10] = "animation";

/* GASTATE_ADVANCEROOTMOTION_DATA.CPP */

const float g_rootMotionAngleScale[2] = {
    9.587673e-05f, 0.06666667f,
};

/* GASTATE_DATA.CPP */

const float g_rootMotionRestartUnsignedBias[12] = {
    3.0e+01f, 0.0f, 3.0e+01f, 0.0f, 3.0e+01f, 0.0f,
    3.0e+01f, 0.0f, 3.0e+01f, 0.0f, 9.587673e-05f, 9.587673e-05f,
};

/* ANIMSTATE_PREPAREANIMATIONFRAMES.CPP */

const float g_animationFrameAngleScale[1] = {
    9.587673e-05f,
};
