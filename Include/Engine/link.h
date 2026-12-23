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
 * The model object of a lit model resource, a vertex count and the vertices that follow it.
 *
 * @behavior Holds the vertices whose colors the light animation pulses and whose base colors are saved for it.
 */
typedef struct LitModelObject {
    s32 leadingWord; /* 0x00: not read by the vertex color code */
    s32 vertexCount; /* 0x04 */
    Vtx vertices[1]; /* 0x08: vertexCount vertices follow */
} LitModelObject;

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










void Link_AnimateVertexColors(LitModelObject *object, u8 *colors);
extern f32 Link_GetLightAnimationOffset(struct SceneLightVolume *link);
extern s32 g_gameFrameCounter;
#endif
