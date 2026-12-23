#ifndef ENGINE_LINK_H
#define ENGINE_LINK_H
#include "Ai/playerai_symbols.h"
#include "types.h"
#include "Common/vector4f.h"
#include "Common/resident_event_handler.h"
#include "Common/packed_callback_symbols.h"
#include "Common/level_actor.h"
#include "Common/world.h"
#include "Common/listheader.h"
#include "Engine/trigger_links.h"
#include "Actors/vertex_light_and_actor_views.h"

struct WorldTrigger;
struct SceneLightVolume;
struct Trigger;
/**
 * View of a mesh with vertex colors.
 *
 * @behavior Exposes the record count at offset 4 and the records after it.
 */
struct VertexColorMeshView {
    u8 pad00[4];
    s32 count;
    u8 records[1];
};
typedef struct VertexColorMeshView VertexColorMeshView;
struct TriggerActivationView;
struct TriggerActorTransformView;
struct TriggerTargetTransformView;

extern s32 Link_SumWorldSectionCounts(void);








/* A trigger record as the sound triggers read it: six bytes of header, then the sound id (play) or the track/music resource id. */
/**
 * Trigger record as the sound triggers read it.
 *
 * @behavior Skips a six byte header and holds the sound id, or the track or music resource id in the same
 *    field.
 */
typedef struct LinkTriggerRecord {
    u8 header[6];
    union {
        s16 soundId;
        u16 resourceId;
    };
} LinkTriggerRecord;










struct VertexColorMeshView;
void Link_AnimateVertexColors(struct VertexColorMeshView *object, u8 *colors);
extern f32 Link_GetLightAnimationOffset(struct SceneLightVolume *link);
extern s32 g_gameFrameCounter;
#endif
