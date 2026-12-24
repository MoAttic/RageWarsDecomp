#ifndef TRACK_TRACK_DRAWTRACKOVERLAY_H
#define TRACK_TRACK_DRAWTRACKOVERLAY_H
#include "types.h"
struct SharedTrackObject;
struct TrackRequestIds;
void Track_RequestTrackByIds(struct SharedTrackObject *owner, struct TrackRequestIds *obj);
/**
 * A trigger record read for the track and variant ids of a request.
 * @behavior The track request MUST match both ids against the cinema directory.
 */
typedef struct TrackRequestIds {
    /** Activation mask of the trigger. @behavior The request MUST NOT change it. */
    s32 mask;
    /** Track id, in the actor field of the trigger. @behavior MUST match the second id of a directory entry. */
    unsigned short trackId;
    /** Track argument of the trigger. @behavior The request MAY ignore it. */
    unsigned short trackArgument;
    /** Action of the trigger. @behavior The request MAY ignore it. */
    unsigned short action;
    /** Variant id, in the owner field of the trigger. @behavior MUST match the first id of a directory entry. */
    unsigned short variantId;
} TrackRequestIds;

#endif
