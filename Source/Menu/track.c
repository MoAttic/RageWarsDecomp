#include "Common/output.h"
#include "Common/packed_callback_symbols.h"
#include "Common/texture_request.h"
#include "Menu/track_tables.h"
#include "Engine/session.h"
#include "Menu/track.h"
#include "Scene/cache_allocateresourceat.h"
#include "Common/weapon_marker_and_profile_views.h"
#include "Menu/teammenu.h"
#include "Setn64/setn64_updateframetiming.h"
#include "Track/track_drawtrackoverlay.h"
#include "Menu/menu.h"
#include "Menu/Items/Scene/scene_buildcachedgeometry.h"
#include "Menu/menu_item_views.h"
#include "Common/track_spline.h"
#include "Rsp/random_direction_and_affine_math.h"
#include "Engine/ppdecom.h"
#include "Menu/track_angles.h"

/**
 * Solves for the second derivatives of a natural cubic spline through the samples (xs[i], ys[i]).
 * @param n number of samples; sizes the scratch arrays and out.
 * @param ys n values at the samples.
 * @param xs n sample positions, expected in increasing order; a zero spacing is tolerated as noted below.
 * @param out receives n second derivatives; the first and last are 0.
 * @behavior For n equal to 1 it only writes out[0] = 0. Otherwise it allocates three scratch arrays of n words with
 * Cache_AllocateMemory, solves the tridiagonal system, writes out and frees the arrays.
 * @note A zero interval width, or a zero xs[i+1] - xs[i-1], is replaced by 1 to avoid division by zero, and then
 * every entry of out is left 0, which makes the spline piecewise linear.
 * @hazard The scratch allocations are not checked for failure.
 */
void Track_SolveSplineSecondDerivatives(s32 n, f32 *ys, f32 *xs, f32 *out) {
    f32 *diagonal;
    f32 *rhs;
    f32 *width;
    s32 singular;
    s32 i;

    singular = 0;
    if (n == 1) {
        out[0] = 0;
        return;
    }
    diagonal = Cache_AllocateMemory(n * 4);
    rhs = Cache_AllocateMemory(n * 4);
    width = Cache_AllocateMemory(n * 4);
    for (i = 1; i < n - 1; i++) {
        diagonal[i] = 2.0f * (xs[i + 1] - xs[i - 1]);
        if (diagonal[i] == 0.0f) {
            diagonal[i] = 1.0f;
            singular = 1;
        }
    }
    for (i = 0; i < n - 1; i++) {
        width[i] = xs[i + 1] - xs[i];
        if (width[i] == 0.0f) {
            width[i] = 1.0f;
            singular = 1;
        }
    }
    for (i = 1; i < n - 1; i++) {
        rhs[i] = ((ys[i + 1] - ys[i]) / width[i] - (ys[i] - ys[i - 1]) / width[i - 1]) * 6.0f;
    }
    for (i = 1; i < n - 2; i++) {
        rhs[i + 1] -= rhs[i] * width[i] / diagonal[i];
        diagonal[i + 1] -= width[i] * width[i] / diagonal[i];
    }
    for (i = 0; i < n; i++) {
        out[i] = 0;
    }
    if (!singular) {
        for (i = n - 2; i > 0; i--) {
            out[i] = (rhs[i] - width[i] * out[i + 1]) / diagonal[i];
        }
    }
    Cache_FreeMemory(diagonal);
    Cache_FreeMemory(rhs);
    Cache_FreeMemory(width);
}

/**
 * Builds a spline over 3D control points, parameterised by cumulative chord length and addressed by a per-point
 * weight.
 * @param count number of control points.
 * @param points count control positions.
 * @param weights count weights, one per point; Track_EvaluateCameraSpline searches them, so they SHOULD increase.
 * @param spline receives a header (nodeSize 36, count) and count nodes; the caller MUST supply 8 + 36 * count
 * bytes.
 * @behavior Stores each point and weight, sets each node's s to the summed distance from the first point, and
 * solves second derivatives of x, y and z over s and of s over the weight. Allocates three temporary arrays with
 * Cache_AllocateMemory and frees them.
 * @note With count equal to 1 only the point, the second derivatives and w are written (all zero but the point);
 * the node's s is left unset.
 * @bug The early return for count equal to 1 leaks the three temporary allocations.
 */
void Track_BuildWeightedSpline(s32 count, CVector3 *points, f32 *weights, Spline *spline) {
    CVector3 delta;
    f32 *ys;
    f32 *xs;
    f32 *d2;
    SplineNode *nodes;
    f32 length;
    s32 i;

    ys = Cache_AllocateMemory(count * 4);
    xs = Cache_AllocateMemory(count * 4);
    d2 = Cache_AllocateMemory(count * 4);
    nodes = spline->nodes;
    length = 0.0f;
    spline->nodeSize = 36;
    spline->count = count;
    if (count == 1) {
        spline->nodes[0].p.x = points->x;
        nodes->p.y = points->y;
        nodes->p.z = points->z;
        nodes->d2p.x = 0.0f;
        nodes->d2p.y = 0.0f;
        nodes->d2p.z = 0.0f;
        nodes->d2s = 0.0f;
        nodes->w = 0.0f;
        return;
    }
    for (i = 0; i < count; i++) {
        nodes[i].p.x = points[i].x;
        nodes[i].p.y = points[i].y;
        nodes[i].p.z = points[i].z;
        nodes[i].w = weights[i];
    }
    for (i = 0; i < count; i++) {
        nodes[i].s = length;
        if (i == count - 1) {
            break;
        }
        Graphu64_SubtractVectors(&delta, &nodes[i].p, &nodes[i + 1].p);
        length += Gu_Sqrtf(delta.x * delta.x + delta.y * delta.y + delta.z * delta.z);
    }
    for (i = 0; i < count; i++) {
        ys[i] = nodes[i].p.x;
        xs[i] = nodes[i].s;
    }
    Track_SolveSplineSecondDerivatives(count, ys, xs, d2);
    for (i = 0; i < count; i++) {
        nodes[i].d2p.x = d2[i];
    }
    for (i = 0; i < count; i++) {
        ys[i] = nodes[i].p.y;
        xs[i] = nodes[i].s;
    }
    Track_SolveSplineSecondDerivatives(count, ys, xs, d2);
    for (i = 0; i < count; i++) {
        nodes[i].d2p.y = d2[i];
    }
    for (i = 0; i < count; i++) {
        ys[i] = nodes[i].p.z;
        xs[i] = nodes[i].s;
    }
    Track_SolveSplineSecondDerivatives(count, ys, xs, d2);
    for (i = 0; i < count; i++) {
        nodes[i].d2p.z = d2[i];
    }
    for (i = 0; i < count; i++) {
        ys[i] = nodes[i].s;
        xs[i] = nodes[i].w;
    }
    Track_SolveSplineSecondDerivatives(count, ys, xs, d2);
    for (i = 0; i < count; i++) {
        nodes[i].d2s = d2[i];
    }
    Cache_FreeMemory(ys);
    Cache_FreeMemory(xs);
    Cache_FreeMemory(d2);
}



#if defined(VERSION_US_REV1)

#endif

/**
 * Appends a section to an output pack through Polytrak2_AppendOutputPackSection.
 * @param pack pack initialised with Polytrak2_InitializeOutputPack that still has a free section.
 * @param source bytes to copy into the section, or null to reserve it without writing.
 * @param size section size in bytes.
 * @return address of the new section inside the pack.
 * @behavior Records the end offset of the section in the pack and copies source into it when source is not null.
 */
static inline char *packAppend_trackLoadtracksequence(Pack *pack,const void *source,s32 size) { return Polytrak2_AppendOutputPackSection(pack,source,size); }

/**
 * Computes the size of one clip record: two splines of 36 byte nodes plus 48 bytes of pack and spline headers.
 * @param left node count of the eye spline.
 * @param right node count of the target spline.
 * @return (left + right) * 36 + 48, in bytes.
 * @behavior Pure computation.
 */
static inline s32 splineRecordSize_trackLoadtracksequence(s32 left,s32 right) { s32 a=left*9,b=right*9; return (b+a)*4+48; }

/**
 * Lowers a time to another one when the other is earlier.
 * @param dest time that may be lowered.
 * @param src time compared against dest.
 * @behavior Writes *src to *dest only when *dest is greater than *src.
 */
static inline void minTime_trackLoadtracksequence(f32 *dest,f32 *src) {
    if(*dest>*src)*dest=*src;
}

/**
 * Raises a time to another one when the other is later.
 * @param dest time that may be raised.
 * @param src time compared against dest.
 * @behavior Writes *src to *dest only when *dest is less than *src.
 */
static inline void maxTime_trackLoadtracksequence(f32 *dest,f32 *src) {
    if(*dest<*src)*dest=*src;
}

/**
 * Copies one time into three destinations.
 * @param a first destination.
 * @param b second destination.
 * @param c third destination.
 * @param t source time, read again for each store.
 * @behavior Writes *t to a, b and c in that order.
 */
static inline void setTimes_trackLoadtracksequence(f32 *a,f32 *b,f32 *c,f32 *t) {
    *a=*t;
    *b=*t;
    *c=*t;
}

/**
 * Load callback that turns a raw track resource into one holding ready-to-evaluate camera splines.
 * @param requestOwner not used.
 * @param handle resource handle of the track; its block is replaced by the built one.
 * @behavior Unpacks the resource if it is compressed, then allocates a new block holding a four section pack: one
 * record per clip (eye spline, target spline, 8 bytes of hold flags) followed by copies of source sections 1, 2 and
 * 3. Installs it with Cache_ReplaceResourceBlock.
 * @note If unpacking or the allocation fails the function returns early and the handle is not given a built block;
 * no status is reported.
 */
void Track_BuildTrackResourceSplines(s32 requestOwner, struct CacheResourceNode **handle) {
    struct CacheResourceNode *output;
    void *source, *a, *b, *c, *part, *extra;
    Pack *pack, *dest;
    SplineTable *parts;
    Pack *table;
    SplineSourceCursor p,q,r,s;
    s32 count, i, size, sa, sb, sc, np, nr, byteP, byteR;
    void *dp, *dr;
    if (!Ppdecom_UnpackResource((void **)handle, 1)) return;
    source = (*handle)->data;
    parts = SetN64_GetPackSection(source, 0);
    a = SetN64_GetPackSection(source, 1);
    b = SetN64_GetPackSection(source, 2);
    c = SetN64_GetPackSection(source, 3);
    count = parts->count;
    size = (count * 4 + 15) & ~7;
    for (i = 0; i < parts->count; i++) {
        SplineSource *firstP,*firstR;
        void *firstPart;
        s32 byteP,byteR;
        firstPart = SetN64_GetPackSection(parts, i);
        firstP = SetN64_GetPackSection(firstPart, 0);
        firstR = SetN64_GetPackSection(firstPart, 2);
        size += splineRecordSize_trackLoadtracksequence(firstP->count,firstR->count);
    }
    sc = SetN64_GetRecordBlockSize(c);
    sa = SetN64_GetRecordBlockSize(a);
    sb = SetN64_GetRecordBlockSize(b);
    output = Cache_AllocResourceBlock(0, handle, size + sa + sb + sc + 24);
    if (output == 0) return;
    pack = output->data;
    Polytrak2_InitializeOutputPack(pack, 4);
    table = (void *)packAppend_trackLoadtracksequence(pack, 0, size);
    packAppend_trackLoadtracksequence(pack, a, sa);
    packAppend_trackLoadtracksequence(pack, b, sb);
    packAppend_trackLoadtracksequence(pack, c, sc);
    Polytrak2_InitializeOutputPack(table, count);
    for (i = 0; i < count; i++) {
        s32 byteP,byteR;
        SplineSource *sizeP,*sizeR;
        part = SetN64_GetPackSection(parts, i);
        sizeP = SetN64_GetPackSection(part, 0);
        sizeR = SetN64_GetPackSection(part, 2);
        byteP = sizeP->count * 9;
        byteR = sizeR->count * 9;
        dest = (void *)packAppend_trackLoadtracksequence(table, 0, (byteR + byteP)*4 + 48);
        Polytrak2_InitializeOutputPack(dest, 3);
        p.header = SetN64_GetPackSection(part, 0);
        q.header = SetN64_GetPackSection(part, 1);
        r.header = SetN64_GetPackSection(part, 2);
        s.header = SetN64_GetPackSection(part, 3);
        extra = SetN64_GetPackSection(part, 4);
        np = p.header->count;
        nr = r.header->count;
        { s32 pointBytes,otherBytes;
        pointBytes = np * 36 + 8;
        otherBytes = nr * 36 + 8;
        dp = packAppend_trackLoadtracksequence(dest, 0, pointBytes);
        dr = packAppend_trackLoadtracksequence(dest, 0, otherBytes);
        }
        p.points = p.header->points;
        q.weights = q.header->weights;
        r.points = r.header->points;
        s.weights = s.header->weights;
        packAppend_trackLoadtracksequence(dest, extra, 8);
        Track_BuildWeightedSpline(np, p.points, q.weights, dp);
        Track_BuildWeightedSpline(nr, r.points, s.weights, dr);
    }
    Cache_ReplaceResourceBlock(0, handle, output);
}

/**
 * Loads the track of a cinema directory entry and resets the cinema sequence state to play it.
 * @param index entry number in the cinema directory, also used (plus one) as the section of the world's track
 * bundle; it is not range checked.
 * @return 1 on success; 0 when the world has no track lookup or bundle, or the track request fails.
 * @behavior Releases any active sequence, requests the track resource (built by Track_BuildTrackResourceSplines)
 * and copies the directory entry into g_cinemaSequenceState. Sets start, end and clip times from the clip durations
 * and cue times, sets the reference position and yaw, and applies or clears the pending state and its callbacks.
 * @note The mode is forced to 0 for request ids 10 to 80 and 400 to 403 of a pending load, and for id 159. A
 * non-pending load with id below 3 keeps the previous id as the request id.
 * @hazard The directory resource is dereferenced without a null check.
 */
s32 Track_LoadTrackSequence(s32 index) {
    s32 size,size2,i,count,previous,pending,loaded;
    SharedTrackObject *captured;
    Shared_World *resources;
    void **owner,**table;
    Shared_TrackCues *cues;
    PositionKey *cue;
    Shared_TrackClip *clip;
    Shared_MenuContext *context,*scanContext;
    f32 total;
    captured=g_transientPlayerList.actorList;
    pending=g_cinemaSequenceState->pendingTrackId;
    resources=&g_world;
    if(resources->trackLookup==0 || resources->trackBundle==0) {
        failed:
        return 0;
    }
    else {
        if(g_cinemaSequenceState->active!=0)Cinema_ReleaseSequenceContext();
        loaded=SetN64_LocatePackSection(resources->trackBundle,resources->trackLookup,index+1,&size);
        owner=Cache_RequestResource(0,loaded,loaded,size,51,0,g_Track_BuildTrackResourceSplinesAddress,s_cinemaText,1);
        if(owner==0)goto failed;
        g_cinemaSequenceState->owner=owner;
        g_cinemaSequenceState->resource=*owner;
        cues=Menu_GetTrackCues();
        cue=cues->cues;
        count=cues->count;
        total=0.0f;
        for(i=0;i<Menu_GetTrackClipCount();i++) {
            clip=Menu_GetTrackClip(i);
             {
                s32 n=clip->count;
                TrackTransformKey *base=clip->keys;
                if(n>0) {
                    total+=base[n-1].time;
                }
            }
        }
        g_cinemaSequenceState->start=0.0f;
        g_cinemaSequenceState->end=total;
        g_cinemaSequenceState->clipStart=0.0f;
        g_cinemaSequenceState->clipEnd=total;
        i=0;
        if(count>0) {
            scanContext=g_cinemaSequenceState;
            do {
                PositionKey *c=&cue[i];
                minTime_trackLoadtracksequence(&scanContext->clipStart,&c->time);
                maxTime_trackLoadtracksequence(&scanContext->clipEnd,&c->time);
                i++;
            }
            while(i<count);
        }
        setTimes_trackLoadtracksequence(&g_cinemaSequenceState->time,&g_cinemaSequenceState->time20,&g_cinemaSequenceState->time24,&g_cinemaSequenceState->clipStart);
        previous=g_cinemaSequenceState->spec.id8;
        loaded=SetN64_LocatePackSection(g_trackResourceDirectory,g_trackResourceDirectoryKey,0,&size2);
        if(loaded==0)table=0;
        else table=Cache_RequestResource(0,loaded,loaded,size2,51,0,0,g_cinemaDirectoryText,1);
         {
            Shared_TrackTable *entries=*table;
            TrackResourceEntry *base=entries->entries;
            g_cinemaSequenceState->pending=pending;
            g_cinemaSequenceState->active=1;
            g_cinemaSequenceState->spec=base[index];
        }
        g_cinemaSequenceState->sequenceAdvanceRequested=0;
        g_cinemaSequenceState->sequenceStarted=0;
        g_cinemaSequenceState->initialized44=0;
        g_cinemaSequenceState->closed=0;
        g_cinemaSequenceState->requestE0=g_cinemaSequenceState->spec.id8;
        if((g_cinemaSequenceState->spec.flags&1) && g_cinemaSequenceState->target!=0) {
            g_cinemaSequenceState->position=g_cinemaSequenceState->target->prefix.position;
            g_cinemaSequenceState->yaw=g_cinemaSequenceState->target->yaw+g_trackInitialYawOffset;
        }
        if(g_cinemaSequenceState->spec.flags&2) {
            if(captured!=0) {
                g_cinemaSequenceState->position=captured->prefix.position;
                g_cinemaSequenceState->yaw=captured->yaw;
            }
            else {
                g_cinemaSequenceState->position.x=0.0f;
                g_cinemaSequenceState->position.y=0.0f;
                g_cinemaSequenceState->position.z=0.0f;
                g_cinemaSequenceState->yaw=0.0f;
            }
        }
        Cache_UnlockResource(0,(void *)table);
        if(pending) {
            void (*first)();
            Shared_MenuVoidCallback second;
            context=g_cinemaSequenceState;
            first=context->callbackE4;
            second=context->callbackE8;
            context->pending=1;
            context->pendingStartFlag=0;
            context->callbackE4=0;
            context->callbackE8=0;
            context->mode=context->spec.flags&8;
            context->onClose=first;
            context->callback10=second;
            if(context->requestE0-10U<71U)context->mode=0;
            if(g_cinemaSequenceState->requestE0-400U<4U)g_cinemaSequenceState->mode=0;
        }
        else {
            if(g_cinemaSequenceState->spec.id8<3)g_cinemaSequenceState->requestE0=previous;
            g_cinemaSequenceState->pending=0;
            g_cinemaSequenceState->time=g_cinemaSequenceState->start;
        }
        if(g_cinemaSequenceState->spec.id8==159)g_cinemaSequenceState->mode=0;
        return 1;
    }
}

/**
 * Evaluates a spline built by Track_BuildWeightedSpline at a weight, easing the travel speed between nodes.
 * @param nodes spline nodes with increasing w and s.
 * @param count number of nodes.
 * @param w weight (track time within a clip) to evaluate at.
 * @return the point: the zero vector when count is 0, the first point when count is 1 or w is not above the first
 * weight, the last point when w reaches the last weight, otherwise the interpolated point.
 * @behavior Blends the arc length across the weight segment with a cubic whose end slopes are limited by the
 * neighbouring segment lengths (zero at both ends of the spline), then interpolates x, y and z in the matching arc
 * length segment with the stored second derivatives. Reads only.
 */
CVector3 Track_EvaluateCameraSpline(SplineNode *nodes, s32 count, f32 w) {
    CVector3 out;
    SplineNode *a;
    SplineNode *b;
    s32 i;
    f32 before;
    f32 across;
    f32 after;
    f32 inSlope;
    f32 outSlope;
    f32 u;
    f32 aw;
    f32 bw;
    f32 as;
    f32 bs;
    f32 s;
    f32 start;
    f32 h;
    f32 hi;
    f32 lo;
    f32 h2;

    a = 0;
    b = 0;
    if (count == 0) {
        out.x = 0.0f;
        out.y = 0.0f;
        out.z = 0.0f;
    } else if (count == 1 || w <= nodes[0].w) {
        out.x = nodes[0].p.x;
        out.y = nodes[0].p.y;
        out.z = nodes[0].p.z;
    } else if (nodes[count - 1].w <= w) {
        out.x = nodes[count - 1].p.x;
        out.y = nodes[count - 1].p.y;
        out.z = nodes[count - 1].p.z;
    } else {
        for (i = 0; i < count - 1; i++) {
            a = &nodes[i];
            b = &nodes[i + 1];
            if (a->w <= w && w < b->w) {
                break;
            }
        }
        across = 0.0f;
        before = 0.0f;
        after = 0.0f;
        if (i > 0) {
            before = nodes[i].s - nodes[i - 1].s;
        }
        if (i < count - 1) {
            across = nodes[i + 1].s - nodes[i].s;
        }
        if (i < count - 2) {
            after = nodes[i + 2].s - nodes[i + 1].s;
        }
        inSlope = across;
        if (!(inSlope <= before)) {
            inSlope = before;
        }
        outSlope = after;
        if (!(outSlope <= across)) {
            outSlope = across;
        }
        aw = a->w;
        bw = b->w;
        as = a->s;
        bs = b->s;
        if (aw != bw) {
            u = (w - aw) / (bw - aw);
        } else {
            u = 0.0f;
        }
        s = as * (1.0f - u) + bs * u + (inSlope - (bs - as)) * (u - (u + u) * u + u * u * u) + (outSlope - (bs - as)) * (u * u * u - u * u);
        for (i = 0; i < count - 1; i++) {
            a = &nodes[i];
            b = &nodes[i + 1];
            if (a->s <= s && s < b->s) {
                break;
            }
        }
        start = a->s;
        h = b->s - start;
        hi = 0.0f;
        if (h != 0.0f) {
            hi = (s - start) / h;
        }
        h2 = h * h;
        lo = 1.0f - hi;
        out.x = a->p.x * lo + b->p.x * hi + (a->d2p.x * (lo * lo * lo - lo) + b->d2p.x * (hi * hi * hi - hi)) * h2 * 0.16666667f;
        out.y = a->p.y * lo + b->p.y * hi + (a->d2p.y * (lo * lo * lo - lo) + b->d2p.y * (hi * hi * hi - hi)) * h2 * 0.16666667f;
        out.z = a->p.z * lo + b->p.z * hi + (a->d2p.z * (lo * lo * lo - lo) + b->d2p.z * (hi * hi * hi - hi)) * h2 * 0.16666667f;
    }
    return out;
}

/**
 * Evaluates the color keys (section 1 of the current track resource) at a time.
 * @param t time in sequence time units.
 * @return the color as x, y, z; zero when there are no keys, the first or last key's color outside their range,
 * otherwise a linear blend of the two surrounding keys.
 * @behavior Reads g_cinemaSequenceState->resource, which MUST hold a loaded track; changes nothing.
 */
CVector3 Track_EvaluateTrackColor(f32 t) {
    s32 *track;
    PositionKey *key;
    s32 count;
    f32 u;
    CVector3 result;
    CVector3 a;
    CVector3 b;

    track = SetN64_GetPackSection(g_cinemaSequenceState->resource, 1);
    count = track[1];
    key = (PositionKey *)(track + 2);
    if (count == 0) {
        result.x = 0.0f;
        result.y = 0.0f;
        result.z = 0.0f;
        return result;
    } else if (t <= key[0].time) {
        result.x = key[0].x;
        result.y = key[0].y;
        result.z = key[0].z;
        return result;
    } else if (key[count - 1].time <= t) {
        result.x = key[count - 1].x;
        result.y = key[count - 1].y;
        result.z = key[count - 1].z;
        return result;
    } else {
        while (key->time < t) {
            key++;
        }
        u = (t - key[-1].time) / (key->time - key[-1].time);
        a.x = key[-1].x;
        a.y = key[-1].y;
        a.z = key[-1].z;
        b.x = key->x;
        b.y = key->y;
        b.z = key->z;
        Graphu64_ScaleVector(&a, &a, (1.0f) - u);
        Graphu64_ScaleVector(&b, &b, u);
        Graphu64_AddVec3(&result, &a, &b);
    }
    return result;
}

#if defined(VERSION_DE) || defined(VERSION_EU) || defined(VERSION_EU_X) || defined(VERSION_US)

#endif


/**
 * Draws the outline around the visible area between the letterbox bands.
 * @param inset height in pixels of each band; the outlined area starts at this row and is the viewport height minus
 * twice this tall.
 * @behavior Invalidates the geometry material keys and appends display list commands: four 2 pixel strips in
 * 1-cycle mode with primitive color and alpha 0, then four black 1 pixel lines in fill mode (color 0x10001).
 * @note The first four strips use primitive alpha 0 with a translucent render mode, so they do not change the
 * picture. The display list is left in fill cycle mode.
 */
void Track_DrawLetterboxBorder(s32 inset) {
    f32 left;
    f32 top;
    f32 width;
    f32 height;
    Geometry_InvalidateMaterialKeys();
    left = 0.0f;
    top = (f32)inset;
    gDPPipeSync(g_displayListCursor++);
    gDPSetCycleType(g_displayListCursor++, G_CYC_1CYCLE);
    gDPSetCombineLERP(g_displayListCursor++, 0, 0, 0, PRIMITIVE, 0, 0, 0, PRIMITIVE, 0, 0, 0, PRIMITIVE, 0, 0, 0, PRIMITIVE);
    gDPSetRenderMode(g_displayListCursor++, G_RM_XLU_SURF, G_RM_XLU_SURF2);
    width = (f32)g_hudReferenceViewportWidth;
    gDPSetPrimColor(g_displayListCursor++, 0, 0, 0, 0, 0, 0);
    height = (f32)(g_hudReferenceViewportHeight - inset * 2);
    gDPFillRectangle(g_displayListCursor++, left, top, (width - 1.0f), (top + (2.0f)));
    gDPFillRectangle(g_displayListCursor++, left, ((top + height) - (2.0f)), ((left + width) - (1.0f)), ((top + height) - (1.0f)));
    gDPFillRectangle(g_displayListCursor++, left, top, (left + (2.0f)), ((top + height) - 1.0f));
    gDPFillRectangle(g_displayListCursor++, ((left + width) - (2.0f)), top, ((left + width) - (1.0f)), ((top + height) - (1.0f)));
    gDPPipeSync(g_displayListCursor++);
    gDPSetCycleType(g_displayListCursor++, G_CYC_FILL);
    gDPSetCombineLERP(g_displayListCursor++, 0, 0, 0, SHADE, 0, 0, 0, SHADE, 0, 0, 0, SHADE, 0, 0, 0, SHADE);
    gDPSetRenderMode(g_displayListCursor++, 0, 0);
    gDPSetFillColor(g_displayListCursor++, 0x10001);
    gDPFillRectangle(g_displayListCursor++, left, top, ((left + width) - 1.0f), top);
    gDPFillRectangle(g_displayListCursor++, left, ((top + height) - (1.0f)), ((left + width) - (1.0f)), ((top + height) - (1.0f)));
    gDPFillRectangle(g_displayListCursor++, left, top, left, ((top + height) - (1.0f)));
    gDPFillRectangle(g_displayListCursor++, ((left + width) - (1.0f)), top, (left + width), ((top + height) - (1.0f)));
}


#define MENU_CLAMP_PIXEL(value) \
    ({ s32 edge = (value); if (edge < 0) edge = 0; edge; })
#define MENU_CLAMP_HEIGHT(value) \
    ({ f32 edge = (value); if (!(edge >= 0.0f)) edge = 0.0f; edge; })

/**
 * Draws the black top and bottom letterbox bands of the current sequence and their outline.
 * @behavior Sizes each band to half the difference between the viewport height and viewport width divided by the
 * sequence aspect ratio. Before the start and after the end of the sequence the height shrinks to zero over 0.3
 * time units. Appends both fill rectangles to the display list and calls Track_DrawLetterboxBorder.
 */
void Track_DrawLetterboxBands(void) {
    f32 fade = 1.0f;
    f32 height, span;
    height = ((f32)g_hudReferenceViewportHeight - (f32)g_hudReferenceViewportWidth / g_cinemaSequenceState->spec.aspectRatio) * 0.5f;
    span = 0.3f;
    if (g_cinemaSequenceState->time < g_cinemaSequenceState->start) {
        fade = g_cinemaSequenceState->start - g_cinemaSequenceState->time;
        fade /= span;
        if (1.0f < fade) fade = 1.0f;
        fade = 1.0f - fade;
    }
    if (g_cinemaSequenceState->time > g_cinemaSequenceState->end) {
        fade = g_cinemaSequenceState->time - g_cinemaSequenceState->end;
        fade /= span;
        if (1.0f < fade) fade = 1.0f;
        fade = 1.0f - fade;
    }
    height = height * fade;
    gDPPipeSync(g_displayListCursor++);
    gDPSetCycleType(g_displayListCursor++, G_CYC_1CYCLE);
    Geometry_SetModePreset(19);
    Geometry_SetCombineMode(25);
    gDPSetPrimColor(g_displayListCursor++, 255, 255, 0, 0, 0, 255);
    gDPFillRectangle(g_displayListCursor++, 0, 0, MENU_CLAMP_PIXEL(g_hudReferenceViewportWidth), MENU_CLAMP_PIXEL((s32)height));
    gDPFillRectangle(g_displayListCursor++, 0, (u32)MENU_CLAMP_HEIGHT((f32)g_hudReferenceViewportHeight - height), MENU_CLAMP_PIXEL(g_hudReferenceViewportWidth), MENU_CLAMP_PIXEL(g_hudReferenceViewportHeight));
    Track_DrawLetterboxBorder((s32)height);
}

#undef MENU_CLAMP_PIXEL
#undef MENU_CLAMP_HEIGHT
#undef MENU_CLAMP_PIXEL
#undef MENU_CLAMP_HEIGHT

/**
 * Converts a float to an unsigned word with the signed-conversion idiom.
 * @param v value to convert.
 * @param limit the constant 2^31.
 * @return v truncated to a word; for v at or above limit, the truncation of v - limit with the top bit set.
 * @behavior Pure computation.
 */
static inline u32 toUnsigned_trackDrawtrackoverlay(f32 v,f32 limit) { u32 result; if(!(limit<=v)) result=(u32)(s32)v; else { v-=limit; result=(u32)(s32)v; result|=0x80000000U; } return result; }
/**
 * Converts the unsigned overlay left coordinate to a float.
 * @param v value treated as an unsigned word.
 * @return v as a float.
 * @behavior Converts as signed and, when the top bit is set, adds g_trackOverlayWidthUnsignedBias. Reads that
 * constant only.
 */
static inline f32 unsignedWidth_trackDrawtrackoverlay(u32 v) { f64 d=(s32)v; if((s32)v<0)d+=g_trackOverlayWidthUnsignedBias; return (f32)d; }
/**
 * Converts the unsigned overlay top coordinate to a float.
 * @param v value treated as an unsigned word.
 * @return v as a float.
 * @behavior Converts as signed and, when the top bit is set, adds g_trackOverlayHeightUnsignedBias. Reads that
 * constant only.
 */
static inline f32 unsignedHeight_trackDrawtrackoverlay(u32 v) { f64 d=(s32)v; if((s32)v<0)d+=g_trackOverlayHeightUnsignedBias; return (f32)d; }
/**
 * Tints a view with the track's color and opacity at the current time, then draws the letterbox if enabled.
 * @param rectangle view whose width and height fields hold the left and top edge and whose x and y fields hold the
 * extent added to them.
 * @behavior While a sequence is active, evaluates color and opacity, and while a fade is requested scales the color
 * by the fade (floored at 0) and adds one minus the fade to the opacity; draws through SetN64_DrawColorRectangle,
 * which skips zero alpha. Calls Track_DrawLetterboxBands when g_cinemaLetterboxEnabled is set, active or not.
 */
void Track_DrawTrackOverlay(ScreenRectangle *rectangle) {
    CVector3 color,baseColor;
    u8 rgba[4];
    u32 width,height,right,bottom;
    f32 alpha,scale,value;
    if(g_cinemaSequenceState->active) {
        value=rectangle->width;
        if(!(((f32 *)&g_trackOverlayHeightUnsignedThreshold)[-1]<=value)) width=(u32)(s32)value;
        else {value-=((f32 *)&g_trackOverlayHeightUnsignedThreshold)[-1]; width=(u32)(s32)value; width|=0x80000000U;}
        value=rectangle->height;
        if(!(g_trackOverlayHeightUnsignedThreshold<=value)) height=(u32)(s32)value;
        else {value-=g_trackOverlayHeightUnsignedThreshold; height=(u32)(s32)value; height|=0x80000000U;}
        value=unsignedWidth_trackDrawtrackoverlay(width)+rectangle->x;
        if(!(((f32 *)&g_trackOverlayWidthUnsignedBias)[2]<=value)) right=(u32)(s32)value;
        else {value-=((f32 *)&g_trackOverlayWidthUnsignedBias)[2]; right=(u32)(s32)value; right|=0x80000000U;}
        value=unsignedHeight_trackDrawtrackoverlay(height)+rectangle->y;
        if(!(g_trackOverlayBottomUnsignedThreshold<=value)) bottom=(u32)(s32)value;
        else {value-=g_trackOverlayBottomUnsignedThreshold; bottom=(u32)(s32)value; bottom|=0x80000000U;}
        baseColor=Track_EvaluateTrackColor(g_cinemaSequenceState->time);
        alpha=Track_EvaluateTrackOpacity(g_cinemaSequenceState->time);
        color=baseColor;
        if(g_cinemaSequenceState->fadeRequested) {
            scale=g_cinemaSequenceState->fade;
            if(scale<0.0f)scale=0.0f;
            color.x=baseColor.x*scale;
            color.y=baseColor.y*scale;
            color.z=baseColor.z*scale;
            alpha+=g_trackOverlayAlphaAndColorScales-scale;
        }
        value=color.x*((f32 *)&g_trackOverlayAlphaAndColorScales)[1];
        if(!(value<=((f32 *)&g_trackOverlayAlphaAndColorScales)[1]))value=((f32 *)&g_trackOverlayAlphaAndColorScales)[1];
        if(!(0.0f<=value))value=0.0f;
        rgba[0]=(u8)toUnsigned_trackDrawtrackoverlay(value,((f32 *)&g_trackOverlayGreenScale)[-1]);
        value=color.y*g_trackOverlayGreenScale;
        if(!(value<=g_trackOverlayGreenScale))value=g_trackOverlayGreenScale;
        if(!(0.0f<=value))value=0.0f;
        rgba[1]=(u8)toUnsigned_trackDrawtrackoverlay(value,((f32 *)&g_trackOverlayGreenScale)[1]);
        value=color.z*g_trackOverlayBlueAndAlphaScales;
        if(!(value<=g_trackOverlayBlueAndAlphaScales))value=g_trackOverlayBlueAndAlphaScales;
        if(!(0.0f<=value))value=0.0f;
        rgba[2]=(u8)toUnsigned_trackDrawtrackoverlay(value,((f32 *)&g_trackOverlayBlueAndAlphaScales)[1]);
        value=alpha*((f32 *)&g_trackOverlayBlueAndAlphaScales)[2];
        if(!(value<=((f32 *)&g_trackOverlayBlueAndAlphaScales)[2]))value=((f32 *)&g_trackOverlayBlueAndAlphaScales)[2];
        if(!(0.0f<=value))value=0.0f;
        rgba[3]=(u8)toUnsigned_trackDrawtrackoverlay(value,((f32 *)&g_trackOverlayAlphaAndColorScales)[8]);
        value=0.0f;
        SetN64_DrawColorRectangle(&g_gameSession,rgba,width,height,right,bottom);
    }
    if(g_cinemaLetterboxEnabled)Track_DrawLetterboxBands();
}

/**
 * Queues the cinema directory entry that matches the two ids of a trigger.
 * @param owner object the sequence is tied to; stored as the sequence target and MAY be null.
 * @param obj supplies trackId (matched with the entry's id4) and variantId (matched with id0).
 * @behavior Does nothing unless g_cinemaPlaybackFlag is set. Searches the directory and, on a match (the last one
 * wins), stores target, targetD8 and resourceDC and sets pendingTrackId to 1 so the sequence update loads it.
 * Unlocks the directory.
 * @hazard The directory resource is dereferenced without a null check.
 */
void Track_RequestTrackByIds(struct SharedTrackObject *owner, TrackRequestIds *obj) {
    s32 size;
    s32 **table;
    s32 key;
    s32 found;
    s32 i;
    s32 n;
    TrackOverlayIdEntry *entry;
    s32 id4;
    s32 idA;

    found = -1;
    if (g_cinemaPlaybackFlag != 0) {
        id4 = obj->trackId;
        idA = obj->variantId;
        key = SetN64_LocatePackSection(g_trackResourceDirectory, g_trackResourceDirectoryKey, 0, &size);
        if (key == 0) {
            table = 0;
        } else {
            table = Cache_RequestResource(0, key, key, size, 51, 0, 0, g_cinemaDirectoryText, 1);
        }
        n = *g_trackResourceDirectory - 1;
        entry = (TrackOverlayIdEntry *)(*table + 2);
        for (i = 0; i < n; i++, entry++) {
            if (entry->id4 == id4 && entry->id0 == idA) {
                found = i;
            }
        }
        if (found != -1) {
            g_cinemaSequenceState->target = owner;
            g_cinemaSequenceState->targetD8 = idA;
            g_cinemaSequenceState->resourceDC = found;
            g_cinemaSequenceState->pendingTrackId = 1;
        }
        Cache_UnlockResource(0, table);
    }
}

/**
 * Queues the first cinema directory entry whose id8 equals a key.
 * @param key track request id.
 * @return 0 when playback is disabled, otherwise the sequence's targetD8 after the search, which is unchanged if
 * nothing matched.
 * @behavior On a match stores requestE0, resourceDC and pendingTrackId, and also targetD8 = entry id0 when entry
 * flag bits 0 and 1 are both clear. Always unlocks the directory and clears the cinema message count.
 * @hazard The directory resource is dereferenced without a null check.
 */
s32 Track_RequestTrackByKey(s32 key) {
    s32 size;
    s32 **table;
    s32 loaded;
    s32 i;
    s32 n;
    TrackResourceEntry *entries;

    if (g_cinemaPlaybackFlag == 0) {
        return 0;
    }
    loaded = SetN64_LocatePackSection(g_trackResourceDirectory, g_trackResourceDirectoryKey, 0, &size);
    if (loaded == 0) {
        table = 0;
    } else {
        table = Cache_RequestResource(0, loaded, loaded, size, 51, 0, 0, g_cinemaDirectoryText, 1);
    }
    i = 0;
    entries = (TrackResourceEntry *)(*table + 2);
    n = *g_trackResourceDirectory - 1;
    for (; i < n; i++) {
        if (entries[i].id8 == key) {
            if ((entries[i].flags & 3) == 0) {
                g_cinemaSequenceState->targetD8 = entries[i].id0;
            }
            g_cinemaSequenceState->requestE0 = key;
            g_cinemaSequenceState->resourceDC = i;
            g_cinemaSequenceState->pendingTrackId = 1;
            break;
        }
    }
    Cache_UnlockResource(0, table);
    Cinema_ClearMessageCount();
    return g_cinemaSequenceState->targetD8;
}

/**
 * Queues the first cinema directory entry with a given name.
 * @param name NUL terminated track name.
 * @behavior Does nothing unless g_cinemaPlaybackFlag is set. On a match stores requestE0, targetD8, resourceDC and
 * pendingTrackId; an unknown name changes no sequence state. Unlocks the directory.
 * @hazard The directory resource is dereferenced without a null check.
 */
void Track_RequestTrackByName(char *name) {
    s32 size;
    s32 **table;
    s32 loaded;
    s32 i;
    s32 id;
    s32 n;
    TrackOverlayNamedEntry *entries;

    if (g_cinemaPlaybackFlag != 0) {
        loaded = SetN64_LocatePackSection(g_trackResourceDirectory, g_trackResourceDirectoryKey, 0, &size);
        if (loaded == 0) {
            table = 0;
        } else {
            table = Cache_RequestResource(0, loaded, loaded, size, 51, 0, 0, g_cinemaDirectoryText, 1);
        }
        i = 0;
        entries = (TrackOverlayNamedEntry *)(*table + 2);
        n = *g_trackResourceDirectory - 1;
        for (; i < n; i++) {
            if (((s32 (*)(char *, char *))SetN64_CompareByteStrings)(name, entries[i].name) == 0) {
                g_cinemaSequenceState->requestE0 = entries[i].id8;
                id = entries[i].id0;
                g_cinemaSequenceState->resourceDC = i;
                g_cinemaSequenceState->pendingTrackId = 1;
                g_cinemaSequenceState->targetD8 = id;
                break;
            }
        }
        Cache_UnlockResource(0, table);
    }
}

/**
 * Tells whether none of the track's timed item events refers to a track request item.
 * @return 0 when some event's item has kind and subkind 1 and 5, 9 and 4, or 10 and 3; otherwise 1.
 * @behavior Reads section 2 of the current track resource and looks up each event's item in the world's primary
 * (side 0) or alternate record array. Changes nothing.
 * @hazard Event item indices are not range checked.
 */
s32 Track_HasNoTrackRequestItems(void) {
    s32 found;
    s32 *track;
    Triple *refs;
    TriggerStateBitDescriptor *item;
    s32 i;
    s32 n;
    s32 hit;

    Shared_World *tables;
    found = 0;
    track = SetN64_GetPackSection(g_cinemaSequenceState->resource, 2);
    n = track[1];
    refs = (Triple *)(track + 2);
    for (i = 0; i < n; i++) {
        tables = &g_world;
        if (refs[i].y == 0) {
            item = &((TriggerStateBitDescriptor *)tables->recordArray)[refs[i].z];
        } else {
            item = &((TriggerStateBitDescriptor *)tables->alternateRecordArray)[refs[i].z];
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
            found = 1;
        }
    }
    return found ^ 1;
}

#if defined(VERSION_US_REV1)

#endif

/**
 * Gives the camera eye position of the current track at a time.
 * @param t time from the start of the track.
 * @return the point on the eye spline of the clip that spans t; times before or after the track give its first or
 * last point.
 * @behavior Sums clip durations to find the clip; when that clip's first hold flag is set the eye stays at the
 * clip's start. Reads the current track resource only.
 * @hazard The track MUST have at least one clip and every clip at least one node.
 */
CVector3 Track_GetTrackEyePosition(f32 t) {
    s32 i;
    s32 idx;
    s32 count;
    TrackTransformKey *keys;
    s32 *clip;
    f32 start;
    f32 end;

    start = 0.0f;
    count = 0;
    keys = 0;
    idx = 0;
    i = 0;
    end = start;
    while (i < *((s32 *)SetN64_GetPackSection(g_cinemaSequenceState->resource, 0))) {
        idx = i;
        clip = SetN64_GetPackSection(SetN64_GetPackSection(SetN64_GetPackSection(g_cinemaSequenceState->resource, 0), idx), 0);
        count = clip[1];
        keys = (TrackTransformKey *)(clip + 2);
        start = end;
        end = start + keys[count - 1].time;
        if (idx == 0 && t <= start) {
            break;
        }
        if (idx == *((s32 *)SetN64_GetPackSection(g_cinemaSequenceState->resource, 0)) - 1 && end < t) {
            break;
        }
        i = idx + 1;
        if (start <= t && t <= end) {
            break;
        }
    }
    if (*((s32 *)SetN64_GetPackSection(SetN64_GetPackSection(SetN64_GetPackSection(g_cinemaSequenceState->resource, 0), idx), 2)) != 0) {
        t = start;
    }
    return Track_EvaluateCameraSpline((SplineNode *)keys, count, t - start);
}

/**
 * Gives the camera look-at position of the current track at a time.
 * @param t time from the start of the track.
 * @return the point on the target spline of the clip that spans t; times before or after the track give its first
 * or last point.
 * @behavior Sums clip durations to find the clip; when that clip's second hold flag is set the target stays at the
 * clip's start. Reads the current track resource only.
 * @hazard The track MUST have at least one clip and every clip at least one node.
 */
CVector3 Track_GetTrackTargetPosition(f32 t) {
    s32 i;
    s32 idx;
    s32 count;
    TrackTransformKey *keys;
    s32 *clip;
    f32 start;
    f32 end;

    start = 0.0f;
    count = 0;
    keys = 0;
    idx = 0;
    i = 0;
    end = start;
    while (i < *((s32 *)SetN64_GetPackSection(g_cinemaSequenceState->resource, 0))) {
        idx = i;
        clip = SetN64_GetPackSection(SetN64_GetPackSection(SetN64_GetPackSection(g_cinemaSequenceState->resource, 0), idx), 1);
        count = clip[1];
        keys = (TrackTransformKey *)(clip + 2);
        start = end;
        end = start + keys[count - 1].time;
        if (idx == 0 && t <= start) {
            break;
        }
        if (idx == *((s32 *)SetN64_GetPackSection(g_cinemaSequenceState->resource, 0)) - 1 && end < t) {
            break;
        }
        i = idx + 1;
        if (start <= t && t <= end) {
            break;
        }
    }
    if (((s32 *)SetN64_GetPackSection(SetN64_GetPackSection(SetN64_GetPackSection(g_cinemaSequenceState->resource, 0), idx), 2))[1] != 0) {
        t = start;
    }
    return Track_EvaluateCameraSpline((SplineNode *)keys, count, t - start);
}

/* The copied prefix is exactly 0x50 bytes. */

/* The two adjacent track constants are consumed at base and base+4. */

/**
 * Evaluates the opacity of the color keys (section 1 of the current track resource) at a time.
 * @param t time in sequence time units.
 * @return an opacity of at least 0 and at most g_trackSplineOutputBounds[0] (1.0).
 * @behavior Takes 0 with no keys, holds the first or last key outside their range and blends linearly between, then
 * stretches the value by g_trackSplineRangeScale about the range and clamps it. Changes nothing.
 */
f32 Track_EvaluateTrackOpacity(f32 t) {
    s32 *track;
    TrackOpacityKey *key;
    s32 count;
    f32 u;
    f32 v;

    track = SetN64_GetPackSection(g_cinemaSequenceState->resource, 1);
    count = track[1];
    key = (TrackOpacityKey *)(track + 2);
    if (count == 0) {
        v = 0.0f;
    } else if (t <= key[0].time) {
        v = key[0].value;
    } else if (key[count - 1].time <= t) {
        v = key[count - 1].value;
    } else {
        while (key->time < t) {
            key++;
        }
        u = (t - key[-1].time) / (key->time - key[-1].time);
        v = key[-1].value * ((*(&g_trackLinearInterpolationConstants + 1)) - u) + key->value * u;
    }
    v *= 2.0f * g_trackSplineRangeScale + g_trackSplineOutputBounds[0];
    v -= g_trackSplineRangeScale;
    if (g_trackSplineOutputBounds[0] < v) {
        v = g_trackSplineOutputBounds[0];
    }
    if (v < 0.0f) {
        v = 0.0f;
    }
    return v;
}



/**
 * Evaluates the scalar keys (section 3 of the current track resource) at a time.
 * @param t time in sequence time units.
 * @return g_trackSplineOutputBounds[1] (47.5) with no keys, the first or last key's value outside their range,
 * otherwise a smoothstep blend of the two surrounding values.
 * @behavior Reads the current track resource only.
 */
f32 Track_EvaluateTrackScalar(f32 t) {
    s32 *track;
    ScalarPair *key;
    s32 count;
    s32 i;
    f32 u;
    track = SetN64_GetPackSection(g_cinemaSequenceState->resource, 3);
    key = (ScalarPair *)(track + 2);
    count = track[1];
    for (i = 0; i < count; i++) {
    }
    if (count == 0) {
        return g_trackSplineOutputBounds[1];
    }
    if (t <= key[0].second) {
        return key[0].first;
    }
    if (key[count - 1].second <= t) {
        return key[count - 1].first;
    }
    while (key->second < t) {
        key++;
    }
    u = (t - key[-1].second) / (key->second - key[-1].second);
    u = u * (u * g_trackSmoothQuadraticCoefficient) - 2.0f * u * u * u;
    return key[-1].first * (g_trackSmoothWeightUnit - u) + key->first * u;
}


/**
 * Drives a camera from the current track's eye and target splines.
 * @param camera receives position, pitch and, in the distance field, the heading.
 * @behavior Does nothing outside an active sequence's start to end window. Draws queued cinema messages, scales
 * both spline points by 10.24 and, for relative sequences (flags 1 with a target, or 2), rotates them by the
 * sequence yaw, offsets them by its position and pulls the eye back to any collision between target and eye.
 * @note The collision test moves the first player's position block temporarily and restores it. The view angles are
 * computed before the eye is corrected.
 */
void Track_UpdateTrackCamera(SharedTrackCamera *camera) {
    CVector3 eye;
    CVector3 target;
    CVector3 delta;
    SharedTrackObjectPrefix saved;
    f32 matrix[16];
    CVector3 rotated;
    SharedTrackObject *actor;
    s32 collisionHit;
    f32 yaw;
    f32 pitch;
    f32 scale;

    if (g_cinemaSequenceState->active == 0) {
        return;
    }
    if (Cinema_IsSequenceInWindow() == 0) {
        return;
    }
    if (g_cinemaSequenceState->time < g_cinemaSequenceState->start || g_cinemaSequenceState->end < g_cinemaSequenceState->time) {
        return;
    }
    if (g_cinemaSequenceState->messageCount > 0) {
        CCinema_DrawMessages();
    }
    eye = Track_GetTrackEyePosition(g_cinemaSequenceState->time);
    target = Track_GetTrackTargetPosition(g_cinemaSequenceState->time);
    scale = g_trackCameraScaleAndYawOffset[0];
    Graphu64_ScaleVector(&eye, &eye, scale);
    Graphu64_ScaleVector(&target, &target, scale);
    camera->distance = 0.0f;
    Graphu64_SubtractVectors(&delta, &target, &eye);
    if (((g_cinemaSequenceState->spec.flags & 1) && g_cinemaSequenceState->target != 0) || (g_cinemaSequenceState->spec.flags & 2)) {
        actor = g_transientPlayerList.actorList;
        if ((g_cinemaSequenceState->spec.flags & 1) && g_cinemaSequenceState->target != 0) {
            g_cinemaSequenceState->position = g_cinemaSequenceState->target->prefix.position;
            g_cinemaSequenceState->yaw = g_cinemaSequenceState->target->yaw + g_trackCameraScaleAndYawOffset[1];
        }
        if (g_cinemaSequenceState->spec.flags & 2) {
            if (actor != 0) {
                g_cinemaSequenceState->position = actor->prefix.position;
                g_cinemaSequenceState->yaw = actor->yaw;
            } else {
                g_cinemaSequenceState->position.x = 0.0f;
                g_cinemaSequenceState->position.y = 0.0f;
                g_cinemaSequenceState->position.z = 0.0f;
                g_cinemaSequenceState->yaw = 0.0f;
            }
        }
        Graphu64_IdentityMatrix(matrix);
        Graphu64_MatrixFromEulerXYZ(matrix, 0.0f, g_cinemaSequenceState->yaw, 0.0f);
        Graphu64_TransformPoint(matrix, &target, &rotated);
        target = rotated;
        Graphu64_TransformPoint(matrix, &eye, &rotated);
        eye = rotated;
        Graphu64_AddVec3(&target, &target, &g_cinemaSequenceState->position);
        Graphu64_AddVec3(&eye, &eye, &g_cinemaSequenceState->position);
        Graphu64_SubtractVectors(&delta, &target, &eye);
        if (actor != 0) {
            saved = actor->prefix;
            actor->prefix.position = target;
            Scene_RequestVisibleGridSections(&g_world);
            collisionHit = Unicol_MoveActorWithCollision(actor, eye, (u32 *)&g_defaultProbeMotionSettings);
            Scene_UnlockActiveSectionResources(&g_world);
            actor->prefix = saved;
            if (collisionHit != 0) {
                __builtin_memcpy(&eye, &((CCollisionResults *)&g_currentActorInstance)->vec8, sizeof(eye));
            }
        }
    }
    yaw = Graphu64_GetHorizontalAngle(&delta);
    pitch = Graphu64_GetVerticalAngle(&delta);
    camera->distance += yaw;
    camera->pitch = -pitch;
    camera->position = eye;
}

/* Retained data for this translation unit. */
#if defined(VERSION_US_REV1)
const char s_cinemaResourceTagUsRev1[7] =
    "Cinema";
#endif
f32 k_trackCameraInterpolationUnit = 1.0f;
f32 g_trackSplineOutputBounds[2] = { 1.0f, 47.5f };
f32 g_trackSmoothQuadraticCoefficient = 3.0f;
f32 g_trackSmoothWeightUnit = 1.0f;
f32 g_trackCameraScaleAndYawOffset[2] = { 10.24f, 1.57079637f };
#if defined(VERSION_US_REV1)
const float g_trackOverlayUnsignedThresholdsUsRev1[2] = {
    2147483648.0f, 2147483648.0f,
};
#endif

const char g_cinemaDirectoryText[17] =
    "Cinema Directory";
#if !(defined(VERSION_US_REV1))
const char s_cinemaText[7] =
    "Cinema";
#endif

float g_trackInitialYawOffset = 1.57079637f;
