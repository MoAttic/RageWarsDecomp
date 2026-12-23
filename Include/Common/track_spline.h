#ifndef COMMON_TRACK_SPLINE_H
#define COMMON_TRACK_SPLINE_H
#include "types.h"
#include "Common/track_transform_keys.h"
#include "Common/sharedplayer.h"
#include "Common/runtime_declarations.h"
#include "Common/audio_callbacks.h"
#include "Common/resident_event_handler.h"
#include "Common/localdecoderange.h"

struct SplineSource;
struct Pack;
struct TriggerStateBitDescriptor;
extern CVector3 Menu_GetTrackStartEye(void);



struct TrackTimedItemEvent;
/**
 * @behavior Timed track item event with the event time, the side it applies to and an item index.
 */
struct TrackTimedItemEvent {
    f32 time;
    s32 side;
    s32 index;
};

struct RecordMenuProcessTrackItemEvents;
typedef struct RecordMenuProcessTrackItemEvents RecordMenuProcessTrackItemEvents;


struct TrackOverlayIdEntry;
typedef struct TrackOverlayIdEntry TrackOverlayIdEntry;


struct ScreenRectangle;
extern void Track_DrawTrackOverlay(struct ScreenRectangle *rectangle);

struct TriggerStateBitDescriptor;
typedef struct TriggerStateBitDescriptor TriggerStateBitDescriptor;

struct TriggerStateBitDescriptor;
/**
 * @behavior Trigger descriptor with flags, kind, subkind and the index of the persistent trigger state bit.
 */
struct TriggerStateBitDescriptor {
    char pad0[0xE];
    u8 flags;
    char padF[2];
    u8 kind;
    u8 subkind;
    u8 bitIndex; /* 0x13: persistent trigger bit */
};

struct Tables;
/**
 * @behavior Partial view of a track owner exposing two trigger state bit descriptor pointers at offset 0x11D0.
 */
struct Tables {
    char pad0[0x11D0];
    struct TriggerStateBitDescriptor *items[2];
};





struct TrackOverlayNamedEntry;
/**
 * @behavior Track overlay entry with three ids, flags and a 52 byte name string.
 */
struct TrackOverlayNamedEntry {
    s32 id0;
    s32 id4;
    s32 id8;
    s32 flags;
    char pad10[8];
    char name[52];
};

extern void Menu_AssignBit(u8 *bits, s32 n, s32 set);

extern float g_trackStartTargetFallbackX;

struct Tables;
typedef struct Tables Tables;

extern u32 Menu_TestBit(u8 *bits, s32 index);


struct Spline;
typedef struct Spline Spline;

struct TrackOverlayNamedEntry;
typedef struct TrackOverlayNamedEntry TrackOverlayNamedEntry;

extern CVector3 Menu_GetTrackStartTarget(void);

struct SplineNode;
/**
 * @behavior Spline control node with a point, its second derivative, a parameter, a weight and the parameter second derivative.
 */
struct SplineNode {
    CVector3 p;
    CVector3 d2p;
    f32 s;
    f32 w;
    f32 d2s;
};

struct SplineNode;
typedef struct SplineNode SplineNode;

struct Spline;
/**
 * @behavior Spline header with a node size and node count followed by the inline spline node array.
 */
struct Spline {
    s32 nodeSize;
    s32 count;
    SplineNode nodes[1];
};

extern f32 Menu_GetTrackDuration(void);

struct TrackTimedItemEvent;
typedef struct TrackTimedItemEvent TrackTimedItemEvent;

struct TrackOverlayIdEntry;
/**
 * @behavior Track overlay entry identified by two ids followed by opaque padding.
 */
struct TrackOverlayIdEntry {
    s32 id0;
    s32 id4;
    char pad8[0x44];
};



extern void *CTrackResource_GetRecordPayload(void *value);







extern void *Menu_GetTrackCues(void);

struct RecordMenuProcessTrackItemEvents;
/**
 * @behavior Track item record read by menu event processing with its resource, start and end times and active and pending flags.
 */
struct RecordMenuProcessTrackItemEvents {
    char pad0[4];
    s32 resource;
    char pad8[0x14];
    f32 time;
    char pad20[0x14];
    f32 endTime;
    char pad38[0x18];
    s32 active;
    char pad54[4];
    s32 pending;
};

extern s32 Menu_GetTrackClipCount(void);




extern f32 g_trackSplineOutputBounds[];


/**
 * @behavior Screen rectangle record exposing its x, y, width and height at offset 0x29C.
 */
typedef struct ScreenRectangle { char pad0[0x29c]; f32 x,y,width,height; } ScreenRectangle;

/**
 * @behavior Spline source block with a stride and count followed by inline point or weight data.
 */
typedef struct SplineSource { s32 stride,count; union { char data[0]; CVector3 points[0]; f32 weights[0]; }; } SplineSource;
/**
 * @behavior Spline table header holding the number of splines it contains.
 */
typedef struct SplineTable { s32 count; } SplineTable;
extern int SetN64_GetRecordBlockSize(int *);
extern void Polytrak2_InitializeOutputPack(struct Pack *packBuffer, s32 sectionCount);
extern char *Polytrak2_AppendOutputPackSection(struct Pack *,const void *,s32);
/**
 * @behavior Read cursor over a spline source viewed as a header, a point array or a weight array.
 */
typedef union SplineSourceCursor { struct SplineSource *header; CVector3 *points; f32 *weights; } SplineSourceCursor;

extern char g_Track_BuildTrackResourceSplinesAddress[];
extern const char s_cinemaText[];
extern void *Menu_GetTrackClip(s32);
#endif
