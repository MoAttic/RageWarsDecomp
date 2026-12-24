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



/* Releases the current record's track-2 timed items whose time has come (or all live ones once the
   record's end time has passed): special items (kind and subkind 1 and 5, 9 and 4, 10 and 3) go to
   Track_RequestTrackByIds_MenuProcesstrackitemevents and clear the record's pending flag, others to Link_ActivateTrigger, then each entry is
   marked spent and its item is flagged and refreshed through Scene_SetTriggerStateBit. */
/**
 * Fires the timed item events of the track.
 * @behavior Triggers each item event whose time has passed since the last call, and skips events that are late.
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
 * Finds the first point of the current track's camera path, which is pack section 0 of section 0 of the resource.
 * @return The point, or the origin with no track.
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
 * Finds the first point of the current track's target path, which is pack section 1.
 * @return The point, or 10 units along x with no track.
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

/* Pitch and heading from the track's start point toward its end point (roll 0); all zero with no active track. */
/**
 * Gives the view angles at the start of the track.
 * @return the angles, or zero angles when no track is active.
 * @behavior Derives the angles from the direction between the starting eye and target.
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

/* Returns the initial track vector or the configured fallback when no track is active. */

/**
 * Asks the cinema sequence to refresh its camera.
 * @behavior Marks the sequence end as requested so the camera is rebuilt.
 */
void Track_RequestCameraRefresh(void) {
    g_cinemaSequenceState->sequenceEndRequested = 1;
}

/* Track events 601 to 606 play once per actor. The first byte holds their low-to-high bits;
   the first trigger sets its bit and later triggers are ignored. */
/**
 * Tests a bit of a byte packed bit array.
 * @param bits Bit array.
 * @param index Bit number.
 * @return Nonzero when the bit is set.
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
 * Sets a bit of a byte packed bit array.
 * @param bits Bit array.
 * @param index Bit number.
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
 * Plays a one shot track event.
 * @param event event number from 601 to 606.
 * @behavior Plays the event once per actor and ignores later triggers of the same event.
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
 * Gives the camera eye position at the start of the track.
 * @return the eye position, or the origin when no track is active.
 * @behavior Reads the first point of the eye spline.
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
 * Gives the camera target position at the start of the track.
 * @return the target position, or the origin when no track is active.
 * @behavior Reads the first point of the target spline.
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
 * Gives the total length of the track.
 * @return the duration in seconds.
 * @behavior Adds up the durations of all clips in the track.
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
 * Gives the number of clips in the track.
 * @return the clip count.
 * @behavior Reads the count from the first section of the track resource.
 */
s32 Menu_GetTrackClipCount(void) {
    return *((s32 *)SetN64_GetPackSection(g_cinemaSequenceState->resource, 0));
}

/**
 * Gives the first section of a track clip.
 * @param key clip key.
 * @return the section of the clip.
 * @behavior Reads the section from the track resource without copying.
 */
void *Menu_GetTrackClip(s32 key) {
    return SetN64_GetPackSection(SetN64_GetPackSection(SetN64_GetPackSection(g_cinemaSequenceState->resource, 0), key), 0);
}

/**
 * Gives the cue table of the track.
 * @return the cue section.
 * @behavior Reads the section from the track resource without copying.
 */
void *Menu_GetTrackCues(void) {
    return SetN64_GetPackSection(g_cinemaSequenceState->resource, 1);
}

/**
 * Gives the payload of a track record.
 * @param value track record.
 * @return the payload that follows the record header.
 * @behavior Points eight bytes past the start of the record.
 */
void *CTrackResource_GetRecordPayload(void *value) {
    s32 *record = value;
    return record + 2;
}

/**
 * Reads one bit of a packed bit array.
 * @param actor byte array.
 * @param index bit number.
 * @return one when the bit is set, otherwise zero.
 * @behavior Reads the bit without changing the array.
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

/* Sets or clears bit n of a bitmap according to the third argument. */
/**
 * Sets or clears one bit of a packed bit array.
 * @param actor byte array.
 * @param n bit number.
 * @param set nonzero sets the bit, zero clears it.
 * @behavior Changes only the named bit.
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
 * Gives the memory that the splines of a track need.
 * @param object track resource.
 * @return the size in bytes.
 * @behavior Adds the node storage of the two spline sections to a fixed header.
 */
s32 Menu_GetTrackSplineStorageSize(void *object) {
    struct IntPair *first = SetN64_GetPackSection(object, 0);
    struct IntPair *second = SetN64_GetPackSection(object, 2);
    s32 size = first->second * 36;

    return size + second->second * 36 + 48;
}





/* Looks up the cinema sequence's second resource through SetN64_GetPackSection
   with zero, then looks up the result again with the argument, and returns that. */
/**
 * Gives the number of cinema sequences.
 * @return the count of sequences in the directory.
 * @behavior Does not count the directory header entry.
 */
s32 Menu_GetCinemaSequenceCount(void) {
    return *g_trackResourceDirectory - 1;
}

/**
 * Requests the track bundle of the world.
 * @return the size of the bundle, or zero when it cannot be found.
 * @behavior Locates the bundle section in the track lookup of the world.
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
 * Computes the cubic blend term between two values.
 * @param from value at the start.
 * @param to value at the end.
 * @param t position between 0 and 1.
 * @return the blend term of the cubic spline formula.
 * @behavior Weights each value by the cube of its distance so the result is smooth at both ends.
 */
f32 Menu_BlendCubic(f32 from, f32 to, f32 t) {
    f32 u = k_MenuBlendUnitConstants[0] - t;

    return from * (u * u * u - u) + to * (t * t * t - t);
}

/**
 * Blends two values linearly.
 * @param from value at weight zero.
 * @param to value at weight one.
 * @param weight position between 0 and 1.
 * @return the blended value.
 * @behavior Gives from at weight 0 and to at weight 1.
 */
f32 Menu_BlendLinear(f32 from, f32 to, f32 weight) {
    return from * (k_MenuBlendUnitConstants[1] - weight) + to * weight;
}

/**
 * Gives one clip entry of the track resource.
 * @param key clip key.
 * @return the entry.
 * @behavior Reads the entry from the track resource without copying.
 */
void *Menu_GetPackEntry(s32 key) {
    return SetN64_GetPackSection(SetN64_GetPackSection(g_cinemaSequenceState->resource, 0), key);
}

/**
 * Tells whether the eye of a clip holds still.
 * @param key clip key.
 * @return the hold flag of the clip.
 * @behavior Reads the flag from the clip data only.
 */
s32 Menu_GetTrackEyeHoldFlag(s32 key) {
    return ((s32 *) SetN64_GetPackSection(SetN64_GetPackSection(SetN64_GetPackSection(g_cinemaSequenceState->resource, 0), key), 2))[0];
}

/**
 * Tells whether the target of a clip holds still.
 * @param key clip key.
 * @return the hold flag of the clip.
 * @behavior Reads the flag from the clip data only.
 */
s32 Menu_GetTrackTargetHoldFlag(s32 key) {
    return ((s32 *) SetN64_GetPackSection(SetN64_GetPackSection(SetN64_GetPackSection(g_cinemaSequenceState->resource, 0), key), 2))[1];
}

/**
 * Gives the target section of a track clip.
 * @param key clip key.
 * @return the target section.
 * @behavior Reads the section from the track resource without copying.
 */
void *Menu_GetTrackTargetClip(s32 key) {
    return SetN64_GetPackSection(SetN64_GetPackSection(SetN64_GetPackSection(g_cinemaSequenceState->resource, 0), key), 1);
}

/**
 * Touches the fourth section of the track resource.
 * @behavior Looks the section up and discards it, and changes nothing.
 */
void CTrackResource_AccessResourceSection(void) {
    SetN64_GetPackSection(g_cinemaSequenceState->resource, 3);
}

/**
 * Tells whether a directory entry is a track request item.
 * @param rec directory entry.
 * @return one when the subtype is the one its kind requires, otherwise zero.
 * @behavior Expects subtype 5 for kind 1, 4 for kind 9 and 3 for kind 10, and answers zero for every other kind.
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
