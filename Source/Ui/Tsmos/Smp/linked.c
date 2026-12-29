#include "Cache/cache_allocateresourceat.h"
#include "Render/animation_frame_and_ribbon_views.h"
#include "Common/weapon_marker_and_profile_views.h"
#include "Common/propgeometry.h"
#include "Common/residentstate.h"
#include "Render/ribbon_draw.h"
#include "Fx/fx_drawboundedparticlequads.h"
#include "Fx/fx_spawnimpactmark.h"
#include "Game/builddirectionmatrix.h"
#include "Textload/textload_readtextureanimationinfo.h"
#include "Texture/textload_loadtextureframe.h"
#include "Texture/cartridge_dma_and_audio_timing_views.h"
#include "Rsp/random_direction_and_affine_math.h"
#include "Ui/Tsmos/Smp/linked.h"

/**
 * Grows a ribbon by one segment at the pose of a matrix and keeps the ribbon length and texture fractions consistent.
 *
 * @behavior Takes a segment from the world's free list and appends it to the ribbon. Clears the ribbon's `retries`, sets the segment lifetime from the track, clears its attached entity and takes its position from `local`. With flag 4 it stores the matrix scale, otherwise both fixed point matrices. Stores the distance from the previous segment in that segment's `length` and adds it to the ribbon length. For track kind 0 with a positive length it recomputes every segment's `fraction` as distance from the oldest over total length; for other kinds it advances the ribbon `phase` by distance times `g_ribbonDistancePhaseScale` and gives it to the new segment.
 * @param effectSystem `RibbonWorld` that owns the free segment list.
 * @param ribbon `RibbonActor` that receives the segment; its `track` MUST be set.
 * @param local 4 by 4 float matrix holding the position and the scale or orientation of the segment.
 * @return The new segment, or 0 when the world has no free segment, in which case the ribbon is not modified.
 */
void *Linked_AppendRibbonSegment(void *effectSystem, void *ribbon, void *local) {
    CVector3 segmentDelta;
    f32 segmentDistance;
    f32 previousSegmentDistance;
    f32 accumulatedDistance;
    void *previousSegment;
    char *segment;
    char *ribbonSegmentResult;

    ribbonSegmentResult = Fx_AllocateRibbonSegment(effectSystem, (s32)ribbon);
    segment = ribbonSegmentResult;
    if (ribbonSegmentResult != 0) {
        ((RibbonActor *)(ribbon))->retries = 0;
        ((RibbonSegment *)(segment))->remainingLifetime = ((struct CROMSwoosh_t *) ((RibbonActor *) ribbon)->track)->segmentLifetime;
        ((RibbonSegment *)(segment))->attachedEntity = 0;
        Graphu64_GetMatrixTranslation(local, &((RibbonSegment *)(segment))->position.x);
        if (((RibbonActor *)(ribbon))->flags & 4) {
            Graphu64_GetMatrixScale(local, &((RibbonSegment *)(segment))->scale);
        } else {
            Graphu64_ConvertMatrixToFixed(local, &((RibbonSegment *)(segment))->matrices[0]);
            Graphu64_ConvertMatrixToFixed(local, &((RibbonSegment *)(segment))->matrices[1]);
        }
        previousSegment = *(void **)segment;
        ((RibbonSegment *)(segment))->lengthWord = 0;
        ((RibbonSegment *)(segment))->fraction = 0.0f;
        if (previousSegment != 0) {
            Graphu64_SubtractVectors(&segmentDelta, &((RibbonSegment *)(segment))->position, &((RibbonSegment *)(previousSegment))->position);
            segmentDistance = Gu_Sqrtf((segmentDelta.x * segmentDelta.x) + (segmentDelta.y * segmentDelta.y) + (segmentDelta.z * segmentDelta.z));
            ((RibbonSegment *)(previousSegment))->length = segmentDistance;
            ((RibbonActor *)(ribbon))->length += segmentDistance;
        }
        if (((struct CROMSwoosh_t *) ((RibbonActor *) ribbon)->track)->kind == 0) {
            if (((RibbonActor *)(ribbon))->length > 0.0f) {
                accumulatedDistance = 0.0f;
                segment = (char *)((RibbonActor *)(ribbon))->tail;
                if (segment != 0) {
                    do {
                        ((RibbonSegment *)(segment))->fraction = accumulatedDistance / ((RibbonActor *)(ribbon))->length;
                        previousSegmentDistance = ((RibbonSegment *)(segment))->length;
                        segment = (char *)((RibbonSegment *)(segment))->next;
                        accumulatedDistance += previousSegmentDistance;
                    } while (segment != 0);
                }
            }
        } else {
            if (previousSegment != 0) {
                ((RibbonActor *)(ribbon))->phase += ((RibbonSegment *)(previousSegment))->length * g_ribbonDistancePhaseScale;
            }
            ((RibbonSegment *)(segment))->fraction = ((RibbonActor *)(ribbon))->phase;
        }
    }
    return ribbonSegmentResult;
}

/**
 * Writes one cross-section of an untextured ribbon, morphed between its two key shapes by the age of a segment.
 *
 * @behavior Writes `morph->count` vertices into `out`, position and colour only. The blend weight is a cosine ease of the segment's remaining lifetime over the track's segment lifetime, further eased by the ribbon's remaining time once that is at or below the track's minimum lifetime. At weight 1 a vertex takes the first key position and first shade, at weight 0 the second. While `Geometry_GetViewEffect` is non-zero, red and green are 0, blue holds a third of the blended channel sum and alpha is blended as usual.
 * @param actor Ribbon that supplies the track lifetimes and remaining time.
 * @param clock Segment whose remaining lifetime sets the blend weight.
 * @param out Vertex array that is filled; MUST hold `morph->count` vertices.
 * @param morph Key shapes, their position scales and the per-vertex blend table.
 */
void Linked_BuildColoredRibbonVertices(RibbonActor *actor, RibbonSegment *clock, Vtx *out, Morph *morph) {
    f32 a[3];
    f32 b[3];
    f32 weight;
    f32 t;
    Blend *blend;
    Shade *from;
    Key *key;
    s32 count;
    u32 grey;
    s32 red;
    s32 green;
    s32 blue;

    weight = 0.5f - Math_Cosf(clock->remainingLifetime / actor->track->segmentLifetime * 3.1415927f) * 0.5f;
    if (actor->time <= actor->track->minimumLifetime) {
        weight = weight * (0.5f - Math_Cosf(actor->time / actor->track->minimumLifetime * 3.1415927f) * 0.5f);
    }
    count = morph->count;
    blend = morph->blends;
    t = 1.0f - weight;
    while (--count != -1) {
        key = &morph->second[blend->second];
        Graphu64_ScaleVector(a, &morph->first[blend->first], morph->firstFrame);
        Graphu64_ScaleVector(b, key, morph->secondFrame);
        out->v.ob[0] = (s16) (a[0] + t * (b[0] - a[0]));
        out->v.ob[1] = (s16) (a[1] + t * (b[1] - a[1]));
        out->v.ob[2] = (s16) (a[2] + t * (b[2] - a[2]));
        from = &blend->from;
        if (Geometry_GetViewEffect() != 0) {
            blue = blend->from.b;
            green = blend->from.g;
            red = blend->from.r;
            grey = (f32) (blue + green + red)
                 + t * (f32) ((blend->to.b - blue) + (blend->to.g - green) + (blend->to.r - red));
            out->v.cn[0] = 0;
            out->v.cn[1] = 0;
            out->v.cn[2] = grey / 3;
            out->v.cn[3] = (u32) ((f32) from->a + t * (f32) (blend->to.a - from->a));
        } else {
            out->v.cn[0] = (u32) ((f32) blend->from.r + t * (f32) (blend->to.r - blend->from.r));
            out->v.cn[1] = (u32) ((f32) blend->from.g + t * (f32) (blend->to.g - blend->from.g));
            out->v.cn[2] = (u32) ((f32) blend->from.b + t * (f32) (blend->to.b - blend->from.b));
            out->v.cn[3] = (u32) ((f32) from->a + t * (f32) (blend->to.a - from->a));
        }
        blend++;
        out++;
    }
}

/**
 * Writes one cross-section of a textured ribbon, morphed between its two key shapes by the age of a segment.
 *
 * @behavior Writes `morph->count` vertices into `out` with position, texture coordinates and colour. The blend weight is a cosine ease of the segment's remaining lifetime over the track's segment lifetime, further eased by the ribbon's remaining time once that is at or below the track's minimum lifetime. The S coordinate is `textureScaleS * scale` for every vertex; T is `textureScaleT` times a value that starts at 0 and grows by `morph->step` per vertex. While `Geometry_GetViewEffect` is non-zero, red and green are 0 and blue holds a third of the blended channel sum.
 * @param actor Ribbon that supplies the track lifetimes and remaining time.
 * @param clock Segment whose remaining lifetime sets the blend weight.
 * @param out Vertex array that is filled; MUST hold `morph->count` vertices.
 * @param scale Texture position of this cross-section along the ribbon, in texture repeats.
 * @param morph Key shapes, position scales, texture scales, T step and per-vertex blend table.
 */
void Linked_BuildTexturedRibbonVertices(RibbonActor *actor, RibbonSegment *clock, Vtx *out, f32 scale, Morph *morph) {
    f32 a[3];
    f32 b[3];
    f32 weight;
    f32 t;
    f32 fade;
    Blend *blend;
    Shade *from;
    Key *key;
    s32 count;
    u32 grey;
    s32 red;
    s32 green;
    s32 blue;

    weight = 0.5f - Math_Cosf(clock->remainingLifetime / actor->track->segmentLifetime * 3.1415927f) * 0.5f;
    if (actor->time <= actor->track->minimumLifetime) {
        weight = weight * (0.5f - Math_Cosf(actor->time / actor->track->minimumLifetime * 3.1415927f) * 0.5f);
    }
    fade = 0.0f;
    count = morph->count;
    blend = morph->blends;
    t = 1.0f - weight;
    while (--count != -1) {
        key = &morph->second[blend->second];
        Graphu64_ScaleVector(a, &morph->first[blend->first], morph->firstFrame);
        Graphu64_ScaleVector(b, key, morph->secondFrame);
        out->v.ob[0] = (s16) (a[0] + t * (b[0] - a[0]));
        out->v.ob[1] = (s16) (a[1] + t * (b[1] - a[1]));
        out->v.ob[2] = (s16) (a[2] + t * (b[2] - a[2]));
        out->v.tc[0] = (s16) (morph->textureScaleS * scale);
        out->v.tc[1] = (s16) (morph->textureScaleT * fade);
        from = &blend->from;
        if (Geometry_GetViewEffect() != 0) {
            blue = blend->from.b;
            green = blend->from.g;
            red = blend->from.r;
            grey = (f32) (blue + green + red)
                 + t * (f32) ((blend->to.b - blue) + (blend->to.g - green) + (blend->to.r - red));
            out->v.cn[0] = 0;
            out->v.cn[1] = 0;
            out->v.cn[2] = grey / 3;
            out->v.cn[3] = (u32) ((f32) from->a + t * (f32) (blend->to.a - from->a));
        } else {
            out->v.cn[0] = (u32) ((f32) blend->from.r + t * (f32) (blend->to.r - blend->from.r));
            out->v.cn[1] = (u32) ((f32) blend->from.g + t * (f32) (blend->to.g - blend->from.g));
            out->v.cn[2] = (u32) ((f32) blend->from.b + t * (f32) (blend->to.b - blend->from.b));
            out->v.cn[3] = (u32) ((f32) from->a + t * (f32) (blend->to.a - from->a));
        }
        blend++;
        out++;
        fade = fade + morph->step;
    }
}

/**
 * Ages a ribbon and its segments by one frame, frees expired segments and drops an owner that no longer keeps the ribbon.
 *
 * @behavior Temporarily scales `g_frameElapsedTime` (flag 2 by `g_particleSimulationTimeScale`, flag 1 by the float that follows it in memory) and restores it before returning. With flag 8 it increments `retries` and clears `object` at 3 or more. Advances `frame` while `endpoint` is not negative and counts `time` down to 0. Counts each segment's lifetime down, zeroing it once `time` is 0; an expired segment keeps falling by a decay constant and is freed below a cutoff constant. With flag 1 it detaches from an actor whose flag 0x200 is clear.
 * @param owner Address of the `RibbonWorld` that receives freed segments.
 * @param state Ribbon to update.
 * @return 0 when the ribbon has no segments and either its time is 0 or it has no object; otherwise 1.
 */
s32 Linked_UpdateRibbonLifetime(s32 owner, RibbonActor *state) {
    LevelActor *object;
    RibbonSegment *node;
    RibbonSegment *next;
    f32 saved_step;
    f32 zero;
    f32 decay;
    f32 cutoff;
    f32 value;
    f32 updated;

    saved_step = g_frameElapsedTime;
    if (state->flags & 2) {
        g_frameElapsedTime = saved_step * g_particleSimulationTimeScale;
    }
    if (state->flags & 1) {
        g_frameElapsedTime *= (&g_frameElapsedTime)[1];
    }
    if (state->flags & 8) {
        state->retries++;
        if (state->retries >= 3) {
            state->object = 0;
        }
    }

    if (state->endpoint >= 0.0f) {
        state->frame += g_frameElapsedTime;
    }
    state->time -= g_frameElapsedTime;
    if (state->time < 0.0f) {
        state->time = 0.0f;
    }

    node = state->tail;
    if (node != 0) {
        zero = 0.0f;
        decay = g_ribbonNodeTransformDecayConstants[1];
        cutoff = g_ribbonNodeTransformCutoffConstants[0];
        do {
            next = node->next;
            if (state->time <= zero && node->remainingLifetime > zero) {
                node->remainingLifetime = zero;
            }
            value = node->remainingLifetime;
            if (value <= zero) {
                updated = value - decay;
                node->remainingLifetime = updated;
                if (updated < cutoff) {
                    Fx_FreeRibbonSegment(owner, state, node);
                }
            } else {
                updated = value - g_frameElapsedTime;
                node->remainingLifetime = updated;
                if (updated < zero) {
                    node->remainingLifetime = zero;
                }
            }
            node = next;
        } while (node != 0);
    }

    object = (LevelActor *)state->object;
    if (state->object != 0 && (state->flags & 1) &&
        !(object->flags & 0x200)) {
        Fx_DetachEffectObject(state);
    }
    g_frameElapsedTime = saved_step;

    if (state->pointCount == 0) {
        if (state->time != 0.0f) {
            if (state->object == 0) {
                return 0;
            }
        } else {
            return 0;
        }
    }
    return 1;
}

/**
 * Builds a matrix that stretches a ribbon cross-section across the travel direction of a segment pair, facing the camera.
 *
 * @behavior Takes the direction from `secondSegment` to `firstSegment` and the view axis from the camera's inverse view orientation. The third row is the view axis, the second the normalised part of the direction perpendicular to it, and the first their cross product; the rows are scaled by the first segment's scale z, y and x. The translation is the first segment's position. Writes only `matrix`.
 * @param firstSegment Segment that supplies the position and scale.
 * @param secondSegment Segment at the other end of the direction; its position MUST differ from that of `firstSegment`.
 * @param camera Camera that supplies the inverse view orientation.
 * @param matrix Receives the 4 by 4 float matrix.
 */
void Linked_BuildRibbonSegmentMatrix(RibbonSegment *firstSegment, RibbonSegment *secondSegment, GameplayCamera *camera, void *matrix) {
    f32 setup[4];
    CVector3 first;
    CVector3 basis;
    CVector3 cross;
    CVector3 result;
    f32 neg_y;
    f32 neg_z;

    Graphu64_SubtractVectors(&first, &firstSegment->position,
                  &secondSegment->position);
    Graphu64_NormalizeVec3(&first);
    setup[0] = 0;
    setup[1] = 0;
    setup[2] = g_ribbonNodeTransformCutoffConstants[1];
    Graphu64_TransformDirection(camera->inverseViewOrient, setup, &basis);
    neg_y = -basis.y;
    neg_z = -basis.z;
    basis.y = neg_y;
    basis.z = neg_z;
    Graphu64_ScaleVector(&cross, &basis,
                  basis.x * first.x + neg_y * first.y + neg_z * first.z);
    Graphu64_SubtractVectors(&cross, &first, &cross);
    Graphu64_NormalizeVec3(&cross);
    Graphu64_CrossVectors(&result, &basis, &cross);
    Graphu64_NormalizeVec3(&result);
    Graphu64_ScaleVector(&result, &result, firstSegment->scale.x);
    Graphu64_ScaleVector(&cross, &cross, firstSegment->scale.y);
    Graphu64_ScaleVector(&basis, &basis, firstSegment->scale.z);
    Graphu64_IdentityMatrix(matrix);
    ((Matrix *)matrix)->m[0] = result.x;
    ((Matrix *)matrix)->m[1] = result.y;
    ((Matrix *)matrix)->m[2] = result.z;
    ((Matrix *)matrix)->m[4] = cross.x;
    ((Matrix *)matrix)->m[5] = cross.y;
    ((Matrix *)matrix)->m[6] = cross.z;
    ((Matrix *)matrix)->m[8] = basis.x;
    ((Matrix *)matrix)->m[9] = basis.y;
    ((Matrix *)matrix)->m[10] = basis.z;
    ((Matrix *)matrix)->m[12] = firstSegment->position.x;
    ((Matrix *)matrix)->m[13] = firstSegment->position.y;
    ((Matrix *)matrix)->m[14] = firstSegment->position.z;
}

struct GameplayCamera;

/**
 * Rebuilds the current-buffer matrix of every segment of a camera-facing ribbon.
 *
 * @behavior Does nothing with fewer than two segments. Walks from the oldest segment; each gets a matrix built toward the next position, skipping over runs of coincident segments, and stores it in `matrices[g_lightingBufferIndex]`. When a run of coincident segments reaches the end, and for the newest segment, the previous orientation and scale are reused and only the translation changes. The first matrix starts as the oldest segment's scale.
 * @param ribbon `RibbonActor` whose segment matrices are rebuilt.
 * @param camera `GameplayCamera` the ribbon faces.
 */
void Linked_UpdateRibbonMatrices(void *ribbon, void *camera) {
    f32 matrix[16];
    RibbonSegment *first;
    RibbonSegment *next;
    RibbonActor *state = ribbon;

    if (state->pointCount < 2) {
        return;
    }

    first = state->tail;
    next = first->next;
    if (first != 0) {
        Graphu64_BuildScaleMatrix(matrix, first->scale.x, first->scale.y, first->scale.z);
    } else {
        Graphu64_IdentityMatrix(matrix);
    }

    while (first != 0) {
        RibbonSegment *a;
        RibbonSegment *b;

        if (next == 0) {
            break;
        }
        a = first;
        b = next;
        if (first == 0) {
            goto no_pair;
        }
        if (first->position.x != next->position.x || first->position.y != next->position.y) {
            goto boundary;
        }
z_test:
        if (a->position.z != b->position.z) {
            goto boundary;
        }
        a = b;
        b = b->next;
        if (a == 0) {
            goto no_pair;
        }
        if (b == 0 || a->position.x != b->position.x || a->position.y != b->position.y) {
            goto boundary;
        }
        goto z_test;
boundary:
        if (a != 0 && b != 0) {
            Linked_BuildRibbonSegmentMatrix(a, b, camera, matrix);
            goto apply;
        }
no_pair:
        {
            matrix[12] = first->position.x;
            matrix[13] = first->position.y;
            matrix[14] = first->position.z;
        }
apply:
        Graphu64_ConvertMatrixToFixed(matrix, first->matrices[g_lightingBufferIndex].m);
        first = next;
        next = first->next;
    }

    matrix[12] = first->position.x;
    matrix[13] = first->position.y;
    matrix[14] = first->position.z;
    Graphu64_ConvertMatrixToFixed(matrix, first->matrices[g_lightingBufferIndex].m);
}

/**
 * Moves a ribbon segment to the current pose of the particle it follows.
 *
 * @behavior Converts the source's current-buffer matrix to float, scales it by `g_ribbonPositiveLayerScale`, or by `g_ribbonNegativeLayerScale` when the source descriptor has a render model, and clamps it to the fixed point range. Writes the segment position, then its scale when the ribbon has flag 4, otherwise its current-buffer matrix.
 * @param owner Ribbon that owns the segment; only its flags are read.
 * @param node Segment that is updated.
 * @param source Particle that supplies the matrix.
 */
static inline void Render_UpdateLinkedSource(RibbonActor *owner, RibbonSegment *node, Shared_Particle *source) {
    f32 matrix[16];
    f32 scale;
    Graphu64_ConvertMatrixToFloat(matrix, &source->mtx[g_lightingBufferIndex]);
    scale = g_ribbonPositiveLayerScale;
    if (source->desc->renderModel != 0) {
        scale = g_ribbonNegativeLayerScale;
    }
    ScaleMatrixLocal(matrix, scale, scale, scale);
    Graphu64_ClampMatrixToFixedRange(matrix);
    Graphu64_GetMatrixTranslation((char *)matrix, &node->position.x);
    if (owner->flags & 4) {
        Graphu64_GetMatrixScale(matrix, &node->scale.x);
    } else {
        Graphu64_ConvertMatrixToFixed(matrix, node->matrices[g_lightingBufferIndex].m);
    }
}
/**
 * Moves attached ribbon segments with their sources and recomputes the segment spacing and ribbon length.
 *
 * @behavior For each segment with an attached source, updates it from that particle, or for the value -1 copies the other buffer's matrix into the current one and clears the attachment; either way the segment lifetime is refilled. Rewrites every older segment's `length` as the distance to the next segment and sums it into the ribbon length. If any segment was attached, the ribbon time is reset to the track's initial lifetime.
 * @param owner Ribbon to update.
 */
void Linked_UpdateLinkedNodeTransforms(RibbonActor *owner) {
    RibbonSegment *node;
    RibbonSegment *parent;
    void *source;
    s32 changed = 0;
    f32 delta[3];
    owner->length = 0.0f;
    for (node = owner->tail; node != 0; node = node->next) {
        source = node->attachedEntity;
        if (source != 0) {
            if (source == (void *)-1) {
                node->matrices[g_lightingBufferIndex] = node->matrices[g_lightingBufferIndex ^ 1];
                node->attachedEntity = 0;
            } else {
                Render_UpdateLinkedSource(owner, node, source);
            }
            changed = 1;
            node->remainingLifetime = owner->track->segmentLifetime;
        }
        parent = node->previous;
        if (parent != 0) {
            f32 length;
            Graphu64_SubtractVectors((CVector3 *)delta, &node->position, &parent->position);
            length = Gu_Sqrtf(delta[0] * delta[0] + delta[1] * delta[1] + delta[2] * delta[2]);
            parent->length = length;
            owner->length += length;
        }
    }
    if (changed) {
        owner->time = owner->track->initialLifetime;
    }
}


s32 Fx_SelectAnimationFrame(RibbonActor *state, struct CROMSwoosh_t *definition, s32 *frame_count);
/**
 * Emits the display list of a textured ribbon as a strip of morphed cross-sections from the newest segment backwards.
 *
 * @behavior Returns without drawing when the texture is not available. For track kind 2 with a positive length it respreads segment fractions over the length. Wraps the ribbon `phase` below `g_ribbonTexturePeriod`, sets combine mode, mode preset 13 and, for texture kind 3, the track's primitive and environment colours (greyed when the camera is monochrome). Loads the animation frame, allocates vertices from the pool, appends matrix, vertex and triangle commands to `g_displayListCursor` and unlocks the texture.
 * @param pool Ribbon world that supplies the vertex buffer.
 * @param actor Ribbon to draw; MUST have at least two segments.
 * @param camera Camera whose `monochrome` flag selects the grey colours.
 * @note The strip stops at the first expired segment, when the pool is exhausted, or before the running vertex total would reach 32. A closed track adds a quad joining the last vertex of each cross-section to the first.
 */
void Linked_DrawTexturedRibbon(RibbonWorld *pool, RibbonActor *actor, GameplayCamera *camera) {
    struct Shared_AnimInfo info;
    Morph storage;
    struct Shared_AnimInfo *anim;
    void *model;
    struct CROMSwoosh_t *track;
    RibbonSegment *clock, *next, *node;
    Vtx *vertices;
    f32 offset;
    f32 period;
    u32 grey;
    s32 count, edges, i, used, frame;

    track = actor->track;
    used = 0;
    if (track->kind == 2 && 0.0f < actor->length) {
        offset = 0.0f;
        for (node = actor->tail; node != 0; node = node->next) {
            node->fraction = offset / actor->length;
            offset += node->length;
        }
    }
    model = Textload_RequestTextureVariation(&actor->model, -1);
    if (model == 0) return;
    Textload_ReadTextureAnimationInfo(model, &info);
    anim = &info;
    storage.blends = actor->track->blends;
    storage.count = actor->track->count;
    if (actor->flags & 2) { storage.first = actor->first; storage.second = actor->second; }
    else { storage.first = actor->first; storage.second = actor->first; }
    storage.scaleS = actor->track->scaleS * g_texturedRibbonTextureCoordinateScale;
    storage.scaleT = actor->track->scaleT * g_texturedRibbonTextureCoordinateScale;
    if (anim != 0) {
        storage.textureScaleS = 1 << (anim->frame->shiftS + 5);
        storage.textureScaleS = storage.textureScaleS * actor->track->textureScale - g_ribbonTextureCoordinateOffset;
        storage.textureScaleT = 1 << (anim->frame->shiftT + 5);
        storage.step = g_ribbonInterpolationUnit / (storage.count - g_ribbonInterpolationUnit);
    }
    period = g_ribbonTexturePeriod;
    while (actor->phase >= period) actor->phase -= period;
    gDPPipeSync(g_displayListCursor++);
    switch (info.frame->kind) {
    case 3:
        Geometry_SetCombineMode(41);
        if (camera->monochrome) {
            grey = track->env[0] + track->env[1] + track->env[2];
            gDPSetEnvColor(g_displayListCursor++, 0, 0, grey / 3, 255);
            grey = track->prim[0] + track->prim[1] + track->prim[2];
            gDPSetPrimColor(g_displayListCursor++, 0, 0, 0, 0, grey / 3, 255);
        } else {
            gDPSetEnvColor(g_displayListCursor++, track->env[0], track->env[1], track->env[2], 255);
            gDPSetPrimColor(g_displayListCursor++, 0, 0, track->prim[0], track->prim[1], track->prim[2], 255);
        }
        break;
    case 0:
    case 1:
        Geometry_SetCombineMode(40);
        break;
    }
    Geometry_SetModePreset(13);
    clock = actor->clock;
    count = track->count;
    next = clock->previous;
    frame = Fx_SelectAnimationFrame((RibbonActor *)actor, (struct CROMSwoosh_t *)track, &info.count);
#if defined(VERSION_US_REV1)
    Textload_LoadTextureFrameTiles(&actor->model, model, frame, 0, 0xFFFF, 0xFFFF, 0, 0, 0);
#else
    Textload_LoadTextureFrame(&actor->model, model, frame, 0, 0xFFFF, 0xFFFF, 0, 0, 0);
#endif
    edges = count - 1;
    gSPMatrix(g_displayListCursor++, &clock->matrices[g_lightingBufferIndex], G_MTX_LOAD);
    while (clock != 0 && next != 0 && 0.0f < clock->remainingLifetime && 0.0f < next->remainingLifetime && used + count * 2 < 32) {
        f32 scale;
        vertices = Fx_AllocateRibbonVertices(pool, count);
        if (vertices == 0) break;
        Linked_BuildTexturedRibbonVertices(actor, clock, vertices, clock->fraction, &storage);
        used += count;
        gSPVertex(g_displayListCursor++, vertices, count, 0);
        gSPMatrix(g_displayListCursor++, &next->matrices[g_lightingBufferIndex], G_MTX_LOAD);
        vertices = Fx_AllocateRibbonVertices(pool, count);
        if (vertices == 0) break;
        scale = next->fraction;
        while (clock->fraction < scale) scale -= period;
        Linked_BuildTexturedRibbonVertices(actor, next, vertices, scale, &storage);
        used += count;
        gSPVertex(g_displayListCursor++, vertices, count, count);
        for (i = 0; i < edges; i++) {
            Gfx *cmd = g_displayListCursor++;
            cmd->words.w0 = (((i * 2 & 255) << 16) | (((count + i) * 2 & 255) << 8) | ((count + i + 1) * 2 & 255)) | (G_TRI2 << 24);
            cmd->words.w1 = ((i * 2 & 255) << 16) | (((count + i + 1) * 2 & 255) << 8) | ((i + 1) * 2 & 255);
        }
        if (actor->track->closed) {
            Gfx *cmd = g_displayListCursor++;
            cmd->words.w0 = (((i * 2 & 255) << 16) | (((count + i) * 2 & 255) << 8) | (count * 2 & 255)) | (G_TRI2 << 24);
            cmd->words.w1 = ((i * 2 & 255) << 16) | ((count * 2 & 255) << 8);
        }
        clock = next;
        next = clock->previous;
    }
    Cache_UnlockResource(0, model);
}

const float g_ribbonAppendDistanceScale[1] = {
    0.005f,
};
