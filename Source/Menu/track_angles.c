#include "Menu/teammenu.h"
#include "Ai/player_symbols.h"
#include "Engine/trigger_links.h"
#include "Track/track_drawtrackoverlay.h"
#include "Common/viewflags.h"
#include "Menu/track_loadtracksequence.h"
#include "Menu/pak_directory_views.h"
#include "Scene/cache_allocateresourceat.h"
#include "Engine/session.h"
#include "Menu/menu_item_views.h"
#include "Menu/track_angles.h"



/**
 * Fires the track's timed item events that have come due.
 * @behavior Only while the sequence is active and sequenceAdvanceRequested is set. Each live event whose time has
 * been reached (every live one once the time reaches the end) requests a track for request items (clearing
 * pendingTrackId) or activates the trigger, is marked spent in the resource, and its item is flagged and has its
 * persistent trigger bit cleared.
 * @note An event time of -10000 or less counts as spent; fired events are set to -20000 inside the loaded resource.
 * @hazard Event item indices are not range checked.
 */
void Menu_ProcessTrackItemEvents(void) {
    f32 time;
    s32 late;
    s32 *track;
    TrackTimedItemEvent *entry;
    Shared_World *tables;
    TriggerStateBitDescriptor *item;
    s32 n;
    s32 i;
    s32 hit;

    time = g_cinemaSequenceState->time;
    late = 0;
    if (Cinema_IsSequenceActive() == 0) {
        return;
    }
    if (g_cinemaSequenceState->sequenceAdvanceRequested == 0) {
        return;
    }
    track = SetN64_GetPackSection(g_cinemaSequenceState->resource, 2);
    n = track[1];
    entry = (TrackTimedItemEvent *)(track + 2);
    if (n == 0) {
        return;
    }
    if (g_cinemaSequenceState->end <= time) {
        late = 1;
    }
    for (i = 0; i < n; i++) {
        tables = &g_world;
        if (entry[i].time <= -10000.0f) {
            continue;
        }
        if (time < entry[i].time && late == 0) {
            continue;
        }
        if (entry[i].side == 0) {
            item = &((TriggerStateBitDescriptor *)tables->recordArray)[entry[i].index];
        } else {
            item = &((TriggerStateBitDescriptor *)tables->alternateRecordArray)[entry[i].index];
        }
        hit = 0;
        switch (item->kind) {
            case 1:
                if (item->subkind == 5) {
                    hit = 1;
                }
                break;
            case 9:
                if (item->subkind == 4) {
                    hit = 1;
                }
                break;
            case 10:
                if (item->subkind == 3) {
                    hit = 1;
                }
                break;
            default:
                hit = 0;
                break;
        }
        if (hit) {
            Track_RequestTrackByIds(0, item);
            g_cinemaSequenceState->pendingTrackId = 0;
        } else {
            Link_ActivateTrigger(item);
        }
        entry[i].time = -20000.0f;
        item->flags = (item->flags | 1) & 0xEF;
        Scene_SetTriggerStateBit(&g_world, item, 0);
    }
}

/**
 * Gives the first eye point of the first clip of the current track.
 * @return the point at weight 0 of the eye spline, or the zero vector when no sequence is active.
 * @behavior Reads the current track resource only.
 */
static inline CVector3 TrackStartEye_trackAngles(void) {
    CVector3 point;
    CVector3 origin;
    StridedTable *path;
    if (g_cinemaSequenceState->active == 0) {
        origin.x = 0.0f;
        origin.y = 0.0f;
        origin.z = 0.0f;
        return origin;
    }
    path = SetN64_GetPackSection(SetN64_GetPackSection(SetN64_GetPackSection(g_cinemaSequenceState->resource, 0), 0), 0);
    point = Track_EvaluateCameraSpline((SplineNode *)path->data, path->count, 0.0f);
    return point;
}

/**
 * Gives the first look-at point of the first clip of the current track.
 * @return the point at weight 0 of the target spline, or (10, 0, 0) when no sequence is active.
 * @behavior Reads the current track resource only.
 */
static inline CVector3 TrackStartTarget_trackAngles(void) {
    CVector3 point;
    CVector3 fallback;
    StridedTable *path;
    if (g_cinemaSequenceState->active == 0) {
        fallback.y = 0.0f;
        fallback.z = 0.0f;
        fallback.x = 10.0f;
        return fallback;
    }
    path = SetN64_GetPackSection(SetN64_GetPackSection(SetN64_GetPackSection(g_cinemaSequenceState->resource, 0), 0), 1);
    point = Track_EvaluateCameraSpline((SplineNode *)path->data, path->count, 0.0f);
    return point;
}

/**
 * Gives the view angles that look from the track's starting eye point to its starting target.
 * @return x is the negated vertical angle, y the horizontal angle, z 0; all zero when no sequence is active.
 * @behavior Reads the current track resource only.
 */
CVector3 Menu_GetTrackStartAngles(void) {
    CVector3 eye, target, direction, angles;
    if (g_cinemaSequenceState->active == 0) {
        angles.x = 0.0f;
        angles.y = 0.0f;
        angles.z = 0.0f;
        return angles;
    } else {
        eye = TrackStartEye_trackAngles();
        target = TrackStartTarget_trackAngles();
        Graphu64_SubtractVectors(&direction, &target, &eye);
        angles.x = -Graphu64_GetVerticalAngle(&direction);
        angles.y = Graphu64_GetHorizontalAngle(&direction);
        angles.z = 0.0f;
        return angles;
    }
}


/**
 * Requests that the current cinema sequence end.
 * @behavior Sets g_cinemaSequenceState->sequenceEndRequested to 1; when the sequence update reaches the clip end
 * without looping it pauses the sequence and clears the request.
 */
void Track_RequestCameraRefresh(void) {
    g_cinemaSequenceState->sequenceEndRequested = 1;
}

/**
 * Tests one bit of a byte packed bit array.
 * @param bits bit array.
 * @param index bit number; MUST lie within the array.
 * @return the bit's mask value (1 << (index & 7)) when set, otherwise 0.
 * @behavior Reads one byte.
 */
static inline int Track_TestEventBit(unsigned char *bits, int index) {
    int offset = index >> 3;
    int mask;
    index &= 7;
    mask = 1;
    bits += offset;
    return *bits & (mask << index);
}

/**
 * Sets one bit of a byte packed bit array.
 * @param bits bit array.
 * @param index bit number; MUST lie within the array.
 * @behavior ORs the bit into the byte at index >> 3.
 */
static inline void Track_SetEventBit(unsigned char *bits, int index) {
    int offset = index >> 3;
    int mask;
    index &= 7;
    mask = 1;
    bits += offset;
    *bits |= mask << index;
}

/**
 * Requests the track of an event, letting events 601 to 606 fire only once per player.
 * @param event track request id.
 * @behavior Does nothing unless g_cinemaPlaybackFlag is set. For 601 to 606 with a player present, returns if the
 * player's trackEventBits bit is already set, else sets it. Then calls Track_RequestTrackByKey(event), also for
 * other ids and when there is no player.
 */
void Menu_TriggerTrackEvent(int event) {
    Player *actor = (Player *)g_transientPlayerList.actorList;
    int index;
    if (g_cinemaPlaybackFlag != 0) {
        index = event - 601;
        if ((unsigned int)index < 6 && actor != 0) {
            if (Track_TestEventBit((u8 *)&actor->trackEventBits, index)) return;
            Track_SetEventBit((u8 *)&actor->trackEventBits, index);
        }
        Track_RequestTrackByKey(event);
    }
}

/**
 * Gives the camera eye position at the start of the current track.
 * @return the point at weight 0 of the first clip's eye spline, or the zero vector when no sequence is active.
 * @behavior Reads the current track resource only.
 */
CVector3 Menu_GetTrackStartEye(void) {
    CVector3 splinePoint;
    CVector3 fallback;
    StridedTable *table;
    if (g_cinemaSequenceState->active == 0) {
        fallback.x = 0;
        fallback.y = 0;
        fallback.z = 0;
        return fallback;
    }
    table = SetN64_GetPackSection(SetN64_GetPackSection(SetN64_GetPackSection(g_cinemaSequenceState->resource, 0), 0), 0);
    splinePoint = Track_EvaluateCameraSpline((SplineNode *)table->data, table->count, 0.0f);
    return splinePoint;
}

/**
 * Gives the camera look-at position at the start of the current track.
 * @return the point at weight 0 of the first clip's target spline, or (g_trackStartTargetFallbackX, 0, 0), x being
 * 10, when no sequence is active.
 * @behavior Reads the current track resource only.
 */
CVector3 Menu_GetTrackStartTarget(void) {
    CVector3 splinePoint;
    CVector3 fallback;
    StridedTable *table;
    if (g_cinemaSequenceState->active == 0) {
        fallback.y = 0;
        fallback.z = 0;
        fallback.x = g_trackStartTargetFallbackX;
        return fallback;
    }
    table = SetN64_GetPackSection(SetN64_GetPackSection(SetN64_GetPackSection(g_cinemaSequenceState->resource, 0), 0), 1);
    splinePoint = Track_EvaluateCameraSpline((SplineNode *)table->data, table->count, 0.0f);
    return splinePoint;
}

/**
 * Gives the total length of the current track.
 * @return the sum over all clips of the weight of the last eye spline node, in sequence time units.
 * @behavior Reads the current track resource only.
 * @hazard A track resource MUST be loaded and every clip MUST have at least one node.
 */
f32 Menu_GetTrackDuration(void) {
    f32 clipDuration;
    f32 result;
    s32 *finalKey;
    s32 index;

    result = 0.0f;
    index = 0;
    while (index < *((s32 *)SetN64_GetPackSection(g_cinemaSequenceState->resource, 0))) {
        finalKey = SetN64_GetPackSection(SetN64_GetPackSection(SetN64_GetPackSection(g_cinemaSequenceState->resource, 0), index), 0);
        finalKey = (s32 *)((char *)finalKey + finalKey[1] * sizeof(TrackTransformKey));
        clipDuration = *(f32 *)finalKey;
        index += 1;
        result += clipDuration;
    }
    return result;
}

/**
 * Gives the number of clips in the current track.
 * @return the section count of the clip pack (section 0 of the resource).
 * @behavior Reads the current track resource, which MUST be loaded.
 */
s32 Menu_GetTrackClipCount(void) {
    return *((s32 *)SetN64_GetPackSection(g_cinemaSequenceState->resource, 0));
}

/**
 * Gives the eye spline of one clip of the current track.
 * @param key clip index, 0 to Menu_GetTrackClipCount() - 1; not checked.
 * @return address of the clip's section 0 inside the resource.
 * @behavior Reads the current track resource; copies nothing.
 */
void *Menu_GetTrackClip(s32 key) {
    return SetN64_GetPackSection(SetN64_GetPackSection(SetN64_GetPackSection(g_cinemaSequenceState->resource, 0), key), 0);
}

/**
 * Gives the color and opacity key section of the current track, whose times are also used as cue times.
 * @return address of section 1 of the resource: a count word at offset 4 and 20 byte keys from offset 8.
 * @behavior Reads the current track resource; copies nothing.
 */
void *Menu_GetTrackCues(void) {
    return SetN64_GetPackSection(g_cinemaSequenceState->resource, 1);
}

/**
 * Skips the 8 byte header of a track record.
 * @param value address of the record.
 * @return value plus 8 bytes.
 * @behavior Address arithmetic only.
 */
void *CTrackResource_GetRecordPayload(void *value) {
    s32 *record = value;
    return record + 2;
}

/**
 * Tests one bit of a byte packed bit array.
 * @param actor bit array.
 * @param index bit number; MUST lie within the array.
 * @return the bit's mask value (1 << (index & 7)) when set, otherwise 0; not normalised to 1.
 * @behavior Reads one byte.
 */
u32 Menu_TestBit(u8 *actor, s32 index)
{
    s32 byte = index >> 3;
    u32 mask;

    index &= 7;
    mask = 1;
    actor += byte;
    return *actor & (mask << index);
}

/**
 * Sets or clears one bit of a byte packed bit array.
 * @param actor bit array.
 * @param n bit number; MUST lie within the array.
 * @param set nonzero sets the bit, zero clears it.
 * @behavior Modifies only that bit of the byte at n >> 3.
 */
void Menu_AssignBit(u8 *actor, s32 n, s32 set) {
    s32 index = n >> 3;
    s32 mask = 1 << (n & 7);

    if (set) {
        actor[index] |= mask;
    } else {
        actor[index] &= ~mask;
    }
}

/**
 * Computes the bytes needed for the built record of one raw clip.
 * @param object raw clip pack whose sections 0 and 2 are the eye and target point sources.
 * @return (eye count + target count) * 36 + 48.
 * @behavior Reads the two counts only.
 */
s32 Menu_GetTrackSplineStorageSize(void *object) {
    struct IntPair *first = SetN64_GetPackSection(object, 0);
    struct IntPair *second = SetN64_GetPackSection(object, 2);
    s32 size = first->second * 36;

    return size + second->second * 36 + 48;
}





/**
 * Gives the number of entries in the cinema directory.
 * @return the directory's first word minus 1, which leaves out the header entry.
 * @behavior Reads g_trackResourceDirectory only.
 */
s32 Menu_GetCinemaSequenceCount(void) {
    return *g_trackResourceDirectory - 1;
}

/**
 * Requests section 0 of the world's track bundle from the resource cache.
 * @return the resource handle from Cache_RequestResource, as an int, or 0 when the located address is 0.
 * @behavior Locates the section using the world's trackBundle and trackLookup and requests it under the cinema
 * directory label.
 */
int Menu_RequestTrackBundle(void) {
    int size;
    void *res;
    Shared_World *menu = &g_world;

    res = SetN64_LocatePackSection((int)menu->trackBundle, menu->trackLookup, 0, &size);
    if (res == 0) {
        return 0;
    }
    return Cache_RequestResource(0, res, res, size, 51, 0, 0, g_cinemaDirectoryText, 1);
}

/**
 * Computes the curvature term of a cubic spline between two second derivative values.
 * @param from value weighted by the distance from the end, u = 1 - t.
 * @param to value weighted by t.
 * @param t position in the segment, 0 to 1.
 * @return from * (u^3 - u) + to * (t^3 - t); 0 at both ends.
 * @behavior Pure computation using k_MenuBlendUnitConstants[0] as the unit.
 */
f32 Menu_BlendCubic(f32 from, f32 to, f32 t) {
    f32 u = k_MenuBlendUnitConstants[0] - t;

    return from * (u * u * u - u) + to * (t * t * t - t);
}

/**
 * Blends two values linearly.
 * @param from value at weight 0.
 * @param to value at weight 1.
 * @param weight blend position, normally 0 to 1; not clamped.
 * @return from * (k_MenuBlendUnitConstants[1] - weight) + to * weight.
 * @behavior Pure computation.
 */
f32 Menu_BlendLinear(f32 from, f32 to, f32 weight) {
    return from * (k_MenuBlendUnitConstants[1] - weight) + to * weight;
}

/**
 * Gives the whole record of one clip of the current track.
 * @param key clip index, 0 to Menu_GetTrackClipCount() - 1; not checked.
 * @return address of the clip pack (eye spline, target spline, hold flags).
 * @behavior Reads the current track resource; copies nothing.
 */
void *Menu_GetPackEntry(s32 key) {
    return SetN64_GetPackSection(SetN64_GetPackSection(g_cinemaSequenceState->resource, 0), key);
}

/**
 * Gives the eye hold flag of a clip.
 * @param key clip index; not checked.
 * @return the first word of the clip's section 2; nonzero keeps the eye at the clip start.
 * @behavior Reads the current track resource only.
 */
s32 Menu_GetTrackEyeHoldFlag(s32 key) {
    return ((s32 *) SetN64_GetPackSection(SetN64_GetPackSection(SetN64_GetPackSection(g_cinemaSequenceState->resource, 0), key), 2))[0];
}

/**
 * Gives the target hold flag of a clip.
 * @param key clip index; not checked.
 * @return the second word of the clip's section 2; nonzero keeps the target at the clip start.
 * @behavior Reads the current track resource only.
 */
s32 Menu_GetTrackTargetHoldFlag(s32 key) {
    return ((s32 *) SetN64_GetPackSection(SetN64_GetPackSection(SetN64_GetPackSection(g_cinemaSequenceState->resource, 0), key), 2))[1];
}

/**
 * Gives the target spline of one clip of the current track.
 * @param key clip index; not checked.
 * @return address of the clip's section 1 inside the resource.
 * @behavior Reads the current track resource; copies nothing.
 */
void *Menu_GetTrackTargetClip(s32 key) {
    return SetN64_GetPackSection(SetN64_GetPackSection(SetN64_GetPackSection(g_cinemaSequenceState->resource, 0), key), 1);
}

/**
 * Looks up the scalar key section of the current track and discards the result.
 * @behavior Calls SetN64_GetPackSection on section 3 of the current track resource; changes nothing.
 */
void CTrackResource_AccessResourceSection(void) {
    SetN64_GetPackSection(g_cinemaSequenceState->resource, 3);
}

/**
 * Tells whether a menu item record is one that requests a track.
 * @param rec item record; field g is its kind and field b its subkind.
 * @return 1 for kind 1 with subkind 5, kind 9 with 4, or kind 10 with 3; otherwise 0.
 * @behavior Reads the record only.
 */
int Menu_IsTrackRequestItem(CMenuItem *rec) {
    int result = 0;

    switch (rec->g) {
    case 1:
        if (rec->b == 5) {
            result = 1;
        }
        break;
    case 9:
        if (rec->b == 4) {
            result = 1;
        }
        break;
    case 10:
        if (rec->b == 3) {
            result = 1;
        }
        break;
    default:
        result = 0;
        break;
    }
    return result;
}

/* Retained data for this translation unit. */

const float k_TrackDrawtrackoverlayEncodedWords[12] = {
    30.0f, 0.0f, 2147483648.0f, 1.0f, 255.0f, 2147483648.0f, 255.0f, 2147483648.0f, 255.0f,
    2147483648.0f, 255.0f, 2147483648.0f,
};

const float k_menuGetTrackStartTargetScale[1] = {
    10.0f,
};

const float k_menuGetTrackStartTargetUnit[1] = {
    1.0f,
};
