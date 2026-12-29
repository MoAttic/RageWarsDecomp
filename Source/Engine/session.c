#include "Data/Overlays/Debug/constants.h"
#include "LIBC.H"
#include "Engine/session.h"
#include "Engine/Cache/read_messages.h"
#include "Render/material_color_and_fog_views.h"
#include "World/barrel_spawnactoreffect_data.h"
#include "Gobjinst/gameobject_movetoxzkeepheight.h"
#include "Menu/Items/Scene/scene_registeractorinscenelists.h"
#include "types.h"
#include "Control/control_cycleactorsnapshotmode.h"
#include "Engine/Audio/T2soundelement/sound_context_control.h"
#if defined(VERSION_DE)
#endif
#if defined(VERSION_DE)
#include "Engine/scene_drawopaqueactors.h"
#endif
#if defined(VERSION_DE)
#include "Geometry/geometry_drawblendparts.h"
#endif
#if defined(VERSION_DE)
#include "Menu/Items/Scene/scene_findactortriggerrange.h"
#endif
#if defined(VERSION_DE)
#endif
#if defined(VERSION_DE)
#endif
#if defined(VERSION_DE)
#endif
#if defined(VERSION_DE)
#endif
#if defined(VERSION_DE)
#include "Weapons/weapon_switch_actions.h"
#endif
#include "Common/font_style_and_glyph_operations.h"
#include "Onscrn/onscreen_drawscaledmaskedtilegrid.h"
#include "Ai/Player/playerai_findtransientplayer.h"
#include "Camera/camera.h"
#include "Ovlgame/scene_dispatchandrecyclequeuedtriggers.h"
#include "Render/setn64_updatefadetransition.h"
#include "Audio/sprintf.H"
#include "Ui/XFiles/x_plus.h"
#include "Common/pak_profile_load.h"
#include "Ovlgame/render_buffer_resources.h"
#include "Menu/Pak/note.h"
#include "Resmgr/tsmos_updatefrontend.h"
#include "Texture/cartridge_dma_and_audio_timing_views.h"
#include "Common/packed_callback_symbols.h"
#include "System/engine_data_source.h"
#include "Data/Gfxdata/audio_decodeframe_data.h"
#include "Menu/Items/Scene/ovlscene_loadsceneresources.h"
#include "Ovlgame/ovlgame_initializeplayerpool.h"
#include "Setn64/setn64_updateframetiming.h"
#include "LibgultraInferred/libultra_exchangedebuglinkwords.H"
#include "Engine/Unicol/collide.h"
#include "Engine/defs.h"
#include "Common/pakqueuestate.h"
#include "Camera/ccinema_updatesequence.h"
#include "Scene/cache_allocateresourceat.h"
#include "Menu/Items/Scene/ovlscene_findplacedobjectsbykey.h"
#include "Menu/Items/Scene/scene_buildplacedactors.h"
#include "Menu/Items/Scene/scene_updatependingobjects.h"
#include "Engine/Cinema/cinema.h"
#include "Camera/gsky.h"
#include "Render/timed_session_transitions.h"
#include "Render/control_cycleactorsnapshotmode.h"
#include "Render/resident_texture_menu_views.h"
#include "Ai/player.h"
#if defined(VERSION_EU)
#endif
#if defined(VERSION_EU)
#include "Engine/scene_drawopaqueactors.h"
#endif
#if defined(VERSION_EU)
#include "Geometry/geometry_drawblendparts.h"
#endif
#if defined(VERSION_EU)
#include "Menu/Items/Scene/scene_findactortriggerrange.h"
#endif
#if defined(VERSION_EU)
#endif
#if defined(VERSION_EU)
#endif
#if defined(VERSION_EU)
#endif
#if defined(VERSION_EU)
#endif
#if defined(VERSION_EU)
#include "Weapons/weapon_switch_actions.h"
#endif
#if defined(VERSION_EU_X)
#endif
#if defined(VERSION_EU_X)
#include "Engine/scene_drawopaqueactors.h"
#endif
#if defined(VERSION_EU_X)
#include "Geometry/geometry_drawblendparts.h"
#endif
#if defined(VERSION_EU_X)
#include "Menu/Items/Scene/scene_findactortriggerrange.h"
#endif
#if defined(VERSION_EU_X)
#endif
#if defined(VERSION_EU_X)
#endif
#if defined(VERSION_EU_X)
#endif
#if defined(VERSION_EU_X)
#endif
#if defined(VERSION_EU_X)
#include "Weapons/weapon_switch_actions.h"
#endif
#if defined(VERSION_US)
#endif
#if defined(VERSION_US)
#include "Engine/scene_drawopaqueactors.h"
#endif
#if defined(VERSION_US)
#include "Geometry/geometry_drawblendparts.h"
#endif
#if defined(VERSION_US)
#include "Menu/Items/Scene/scene_findactortriggerrange.h"
#endif
#if defined(VERSION_US)
#endif
#if defined(VERSION_US)
#endif
#if defined(VERSION_US)
#endif
#if defined(VERSION_US)
#endif
#if defined(VERSION_US)
#endif
#if defined(VERSION_US)
#include "Weapons/weapon_switch_actions.h"
#endif
#if defined(VERSION_US_REV1)
#endif
#if defined(VERSION_US_REV1)
#include "Engine/scene_drawopaqueactors.h"
#endif
#if defined(VERSION_US_REV1)
#include "Geometry/geometry_drawblendparts.h"
#endif
#if defined(VERSION_US_REV1)
#include "Menu/Items/Scene/scene_findactortriggerrange.h"
#endif
#if defined(VERSION_US_REV1)
#endif
#if defined(VERSION_US_REV1)
#endif
#if defined(VERSION_US_REV1)
#endif
#if defined(VERSION_US_REV1)
#endif
#if defined(VERSION_US_REV1)
#endif
#if defined(VERSION_US_REV1)
#include "Weapons/weapon_switch_actions.h"
#endif
#include "Engine/scene_grid_and_geometry_operations.h"
#include "Engine/Instance/simpinst.h"
#include "Engine/engine_address_symbols.h"
#include "Graphu64/graphu64_buildlookatmatrix.h"
#include "Menu/track_angles.h"
#include "Ui/Tsmos/tsmos_activatecontrollerstate.h"

/* SETN64.CPP */

/**
 * Returns the total size of a pack.
 *
 * @behavior Reads the pack size through SetN64_GetPackBaseAndSize. Writes nothing.
 * @param bitSet Pack directory: a count word followed by byte offsets from the pack start.
 * @return The offset stored after the last section, which is the size in bytes.
 */
s32 SetN64_GetPackSize(s32 *bitSet) {
    s32 *packBase;
    s32 packSize;
    SetN64_GetPackBaseAndSize(bitSet, &packBase, &packSize);
    return packSize;
}

/**
 * Returns the address of a pack section.
 *
 * @behavior Adds the stored offset of the section to the pack address. Writes nothing.
 * @param table Pack directory: a count word followed by byte offsets from the pack start.
 * @param index Section index, not checked against the count.
 * @return Address of the section.
 */
void *SetN64_GetPackSection(void *table, s32 index) {
    s32 *entry = (s32 *)table + index;
    return (char *)table + entry[1];
}

/**
 * Returns the address and size of a section of a loaded pack.
 *
 * @behavior Takes the size as the next offset minus the section offset.
 * @param packAddress Address of the pack directory.
 * @param sectionIndex Section index, not checked against the count.
 * @param sectionSizeOut Receives the section size in bytes.
 * @return Address of the section.
 */
s32 SetN64_GetSizedPackSection(s32 packAddress, s32 sectionIndex, s32 *sectionSizeOut) {

    s32 *next = (s32 *)(packAddress + ((sectionIndex + 1) * 4));
    s32 *entry = (s32 *)(packAddress + (sectionIndex * 4));
    *sectionSizeOut = next[1] - entry[1];
    return packAddress + entry[1];
}

/**
 * Returns the size of a pack section.
 *
 * @behavior Subtracts the section offset from the next offset. Writes nothing.
 * @param table Pack directory: a count word followed by byte offsets from the pack start.
 * @param index Section index, not checked against the count.
 * @return The section size in bytes.
 */
s32 SetN64_GetPackSectionSize(s32 *table, s32 index) {
    s32 nextIndex = index + 1;
    s32 *next = &table[nextIndex];
    s32 *entry = &table[index];
    s32 size;
    s32 *output = &size;
    *output = next[1] - entry[1];
    return size;
}

/**
 * Rebases a directory entry onto another address.
 *
 * @behavior Adds the offset of the entry to the bank offset. Writes nothing.
 * @param directory Pack directory: a count word followed by byte offsets from the pack start.
 * @param bankOffset Address of the pack data, for example in ROM.
 * @param level Entry index.
 * @return The bank offset plus the entry offset.
 */
int SetN64_GetDirectoryEntry(int *directory, int bankOffset, int level) {
    directory += level;
    return bankOffset + directory[1];
}

/**
 * Locates a section of a pack whose data lies at another address than its directory.
 *
 * @behavior Takes the size from the neighbouring offsets and rebases the section offset.
 * @param directory Loaded copy of the pack directory.
 * @param bankOffset Address of the pack data.
 * @param sectionIndex Section index, not checked against the count.
 * @param sectionSizeOut Receives the section size in bytes.
 * @return The bank offset plus the section offset.
 */
s32 SetN64_LocatePackSection(void *directory, s32 bankOffset, s32 sectionIndex, s32 *sectionSizeOut) {

    s32 *next = (s32 *)(directory + ((sectionIndex + 1) * 4));
    s32 *entry = (s32 *)(directory + (sectionIndex * 4));
    *sectionSizeOut = next[1] - entry[1];
    return bankOffset + entry[1];
}

/**
 * Returns the offset and size of a pack section.
 *
 * @behavior Takes the size from the neighbouring offsets.
 * @param directoryAddress Address of the pack directory.
 * @param sectionIndex Section index, not checked against the count.
 * @param sectionSizeOut Receives the section size in bytes.
 * @return Offset of the section from the pack start.
 */
s32 SetN64_GetPackSectionOffsetAndSize(s32 directoryAddress, s32 sectionIndex, s32 *sectionSizeOut) {

    s32 *next = (s32 *)(directoryAddress + ((sectionIndex + 1) * 4));
    s32 *entry = (s32 *)(directoryAddress + (sectionIndex * 4));
    *sectionSizeOut = next[1] - entry[1];
    return entry[1];
}

/**
 * Returns the base and total size of a pack.
 *
 * @behavior Stores the directory address as the base and the offset after the last section as the size.
 * @param directory Pack directory: a count word followed by byte offsets from the pack start.
 * @param packBaseOut Receives the base address.
 * @param packSizeOut Receives the size in bytes.
 */
void SetN64_GetPackBaseAndSize(int *directory, int **packBaseOut, int *packSizeOut) {
    int *p;
    *packBaseOut = directory;
    p = directory + *directory;
    *packSizeOut = p[1];
}

/**
 * Returns the byte size of a record block.
 *
 * @behavior Multiplies the two header words and adds the 8-byte header. Writes nothing.
 * @param recordHeader Block header of record size and record count.
 * @return The block size in bytes.
 */
int SetN64_GetRecordBlockSize(int *recordHeader) {
    return recordHeader[0] * recordHeader[1] + 8;
}

/**
 * Returns the storage span of a chunk.
 *
 * @behavior Outputs the chunk address and entry size times entry count plus the 8-byte header.
 * @param chunk Chunk header.
 * @param storageOut Receives the chunk address.
 * @param sizeOut Receives the byte size.
 */
void SetN64_GetChunkStorage(struct ActorAnimationEventTable *chunk, void **storageOut, s32 *sizeOut) {
    *storageOut = chunk;
    *sizeOut = (((chunk)->entrySize) * ((chunk)->entryCount)) + 8;
}

/**
 * Returns the payload of a chunk and its size.
 *
 * @behavior Outputs the product of the two header words and points past the header.
 * @param chunk Chunk header.
 * @param sizeOut Receives the payload size in bytes.
 * @return Address of the payload.
 */
void *SetN64_GetChunkPayload(int *chunk, int *sizeOut) {
    *sizeOut = chunk[0] * chunk[1];
    return &((ResidentDataChunk *)(chunk))->data[0];
}


/**
 * Transposes a byte matrix of fixed size records into columns.
 *
 * @behavior Copies the 8-byte header, then writes each column of the source in turn. With copyBack it copies header and matrix over the source.
 * @param sourceBlock Header of row count and row width followed by the matrix.
 * @param destinationBlock Output of the same size; it MUST NOT overlap the source.
 * @param copyBack Nonzero to copy the result back into the source.
 */
void SetN64_TransposeRecords(void *sourceBlock, void *destinationBlock, s32 copyBack)
{
  struct IntPair *intPair = (struct IntPair *) sourceBlock;
  char *data = &((ResidentDataChunk *)(sourceBlock))->data[0];
  s32 columnCount;
  int firstColumn;
  s32 rowCount;
  s32 rowIndex;
  s32 columnIndex;
  s32 sourceOffset;
  u8 *sourceByte;
  u8 *destinationByte;
  firstColumn = 0;
  Libc_CopyBytes(destinationBlock, sourceBlock, 8);
  destinationByte = destinationBlock + 8;
  columnCount = intPair->second;
  rowCount = intPair->first;
  columnIndex = firstColumn;
  if (columnCount > firstColumn)
  {
    do
    {
      rowIndex = 0;
      if (rowCount > 0)
      {
        sourceOffset = columnIndex;
        do
        {
          sourceByte = data + sourceOffset;
          sourceOffset += columnCount;
          rowIndex += 1;
          *destinationByte = *sourceByte;
          destinationByte += 1;
        }
        while (rowIndex < rowCount);
      }
      columnIndex += 1;
    }
    while (columnIndex < columnCount);
  }
  if (copyBack != 0)
  {
    Libc_CopyBytes(sourceBlock, destinationBlock, (columnCount * rowCount) + 8);
  }
}






struct EffectSlot; void SetN64_RecycleEffectNode(void *container, struct EffectSlot *node);



/**
 * Spawns a short lived model effect in a pool.
 *
 * @behavior Does nothing when screen images are off or the model is unknown. Otherwise it takes a slot, recycling the tail if none is free, and fills model, position raised by 10.24, rotation, owner, lifetime, default or local-setting definition and an 81.92 half-extent box. It increments the reference counter and samples world lighting.
 * @param container Effect pool.
 * @param referenceCounter Live effect counter, or 0.
 * @param modelId Model id of the effect.
 * @param rotation Copied into the slot rotation vector.
 * @param position Spawn position in world units.
 * @param effectOwner Stored as the slot owner; callers pass a ground polygon.
 * @param initialLifetime Lifetime in fifteenths of a second; 0 or less never times out.
 * @return The effect slot, or null when nothing was spawned.
 */
void *SetN64_SpawnModelEffect(char *container, s32 *referenceCounter, s32 modelId, CVector3 rotation, CVector3 position, struct Node75 *effectOwner, f32 initialLifetime)
{
  CVector3 center;
  s32 type;
  f32 farZ;
  s32 modelResource;
  char *effectActor;
  SceneEffect *previousActiveHead;
  if (((g_screenImageResourcesEnabled) == 0) || ((type = Scene_FindModelIdIndex(&g_world, modelId), type == (-1))))
  {
    return 0;
  }
  if ((((EffectSlotPool *)container)->free) == 0)
  {
    SetN64_RecycleEffectNode(container, ((EffectSlotPool *)container)->tail);
  }
  effectActor = ((EffectSlotPool *)(container))->free;
  previousActiveHead = ((EffectSlotPool *)(container))->head;
  ((EffectSlotPool *)(container))->free = (void *) (((EffectSlot *)(effectActor))->next);
  if (previousActiveHead != 0)
  {
    ((EffectSlot *)(previousActiveHead))->prev = effectActor;
  }
  { char *next = ((EffectSlotPool *)(container))->head;
  ((EffectSlot *)(effectActor))->prev = 0;
  ((EffectSlot *)(effectActor))->next = next; }
  ((EffectSlotPool *)(container))->head = effectActor;
  if ((((EffectSlotPool *)(container))->tail) == 0)
  {
    ((EffectSlotPool *)container)->tail = effectActor;
  }
  ((EffectSlot *)(effectActor))->state = (s32) ((((EffectSlot *)(effectActor))->state) | 1);
  GameObject_ResetActorMotion(effectActor);
  ((EffectSlot *)(effectActor))->lifetime = 0;
  modelResource = Scene_GetIndexedModelResource(&g_world, type);
  ((EffectSlot *)(effectActor))->counter = referenceCounter;
  if (referenceCounter != 0)
  {
    *referenceCounter += 1;
  }
  if (g_gameSettings.local != 0)
  {
    ((EffectSlot *)(effectActor))->definition = &g_boundedEffectDefinition.header;
  }
  else
  {
    ((EffectSlot *)(effectActor))->definition = &g_defaultEffectDefinition;
  }
  ((EffectSlot *)(effectActor))->lifetime = initialLifetime;
  ((EffectSlot *)(effectActor))->lifetimeState = 0;
  ((EffectSlot *)(effectActor))->model = type;
  position.y += 10.24f;
  ((EffectSlot *)(effectActor))->position = position;
  ((EffectSlot *)(effectActor))->angle = 0;
  ((EffectSlot *)(effectActor))->angleState = 0;
  ((EffectSlot *)(effectActor))->collisionState = 0;
  ((EffectSlot *)(effectActor))->collisionScale = 1.0f;
  ((EffectSlot *)(effectActor))->collisionFlags = 0;
  ((EffectSlot *)(effectActor))->minX = (f32) (position.x - 81.92f);
  ((EffectSlot *)(effectActor))->minY = (f32) (position.y - 81.92f);
  ((EffectSlot *)(effectActor))->minZ = (f32) (position.z - 81.92f);
  ((EffectSlot *)(effectActor))->maxX = (f32) (position.x + 81.92f);
  ((EffectSlot *)(effectActor))->maxY = (f32) (position.y + 81.92f);
  farZ = position.z;
  ((EffectSlot *)(effectActor))->resource = modelResource;
  ((EffectSlot *)(effectActor))->animation = -1;
  ((EffectSlot *)(effectActor))->frame = 0;
  ((EffectSlot *)(effectActor))->frameState = 0;
  ((EffectSlot *)(effectActor))->owner = effectOwner;
  ((EffectSlot *)(effectActor))->boundsState = 0;
  ((EffectSlot *)(effectActor))->flags = 0x1A;
  ((EffectSlot *)(effectActor))->maxZ = (f32) (farZ + 81.92f);
  ((EffectSlot *)(effectActor))->rotation = rotation;
  ((EffectSlot *)(effectActor))->effectState = 0;
  center.x = ((EffectSlot *)(effectActor))->position.x;
  center.y = (((EffectSlot *)(effectActor))->position.y) + (Gobjinst_GetActorHeight(effectActor) * 0.5f);
  center.z = ((EffectSlot *)(effectActor))->position.z;
  Scene_SampleWorldLighting(&g_world, &center, &((ObjB *)effectActor)->lights);
  return effectActor;
}


/**
 * Ages and moves every active effect of a pool.
 *
 * @behavior Subtracts the frame time from positive lifetimes. An effect that times out, or leaves g_cameraVolumeBounds without flag 0x200, returns to the free list and lowers its counter. Others update motion and bounds.
 * @param world Effect pool.
 */
void SetN64_UpdateEffectPool(EffectSlotPool *world) {
    EffectSlot *actor;
    EffectSlot *next;
    s32 expired;
    f32 lifetime;

    next = world->head;
    if (next == 0) {
        return;
    }
    do {
        actor = next;
        next = actor->next;
        expired = 0;
        if (actor->lifetime > 0.0f) {
            lifetime = actor->lifetime - g_frameElapsedTime;
            actor->lifetime = lifetime;
            if (lifetime <= 0.0f) {
                expired = 1;
            }
        }
        if (!((g_cameraVolumeBounds.max.x > actor->minX) && (g_cameraVolumeBounds.min.x < actor->maxX) &&
              (g_cameraVolumeBounds.max.z > actor->minZ) && (g_cameraVolumeBounds.min.z < actor->maxZ) &&
              (g_cameraVolumeBounds.max.y > actor->minY) && (g_cameraVolumeBounds.min.y < actor->maxY))) {
            if (!(actor->flags & 0x200)) {
                expired = 1;
            }
        }
        if (expired) {
            if (actor->state & 1) {
                actor->state &= ~1;
                if (actor->counter != 0) {
                    (*actor->counter)--;
                }
                if (actor->prev != 0) {
                    actor->prev->next = actor->next;
                }
                if (actor->next != 0) {
                    actor->next->prev = actor->prev;
                }
                if (world->head == actor) {
                    world->head = actor->next;
                }
                if (world->tail == actor) {
                    world->tail = actor->prev;
                }
                actor->next = world->free;
                actor->prev = 0;
                world->free = actor;
            }
        } else {
            SetN64_UpdateEffectMotionAndBounds(actor);
        }
    } while (next != 0);
}

/**
 * Initializes an effect slot.
 *
 * @behavior Sets the default effect definition, active to 3 and state to 0.
 * @param effectSlot Slot to initialize.
 */
void SetN64_InitializeEffectSlot(struct EffectSlot *effectSlot) {
    effectSlot->definition = &g_defaultEffectDefinition;
    effectSlot->active = 3;
    effectSlot->state = 0;
}





/**
 * Moves an effect for the frame and rebuilds its bounds.
 *
 * @behavior Counts down a positive hold time, updates model and scale, zeroes the rotation vector for a non-default definition and moves the effect with collision, using the secondary context for gate flag 4. The box is rebuilt from g_effectDefaultRadius.
 * @param effect Effect to update.
 */
void SetN64_UpdateEffectMotionAndBounds(EffectSlot *effect)
{
  void *collisionContext;
  f32 motionHoldTime;
  f32 radius;
  f32 x;
  CVector3 saved;
  collisionContext = g_secondaryCollisionContext;
  if (!(effect->definition->gate & 4))
  {
    collisionContext = &g_primaryCollisionContext;
  }
  motionHoldTime = effect->lifetimeState;
  if (motionHoldTime > 0.0f)
  {
    effect->lifetimeState = (f32) (motionHoldTime - g_frameElapsedTime);
    saved = effect->position;
  }
  Simpinst_UpdateModelAndScale(effect);
  if (effect->definition != (&g_defaultEffectDefinition))
  {
    effect->rotation.x = 0.0f;
    effect->rotation.y = 0.0f;
    effect->rotation.z = 0.0f;
  }
  Unicol_MoveActorWithCollision(effect, effect->position, collisionContext);
  x = effect->position.x;
  radius = g_effectDefaultRadius;
  effect->minX = (f32) (x - radius);
  effect->minY = (f32) (effect->position.y - radius);
  effect->minZ = (f32) (effect->position.z - radius);
  effect->maxX = (f32) (effect->position.x + radius);
  {
    f32 z = effect->position.z + radius;
    f32 y = effect->position.y + radius;
    effect->maxY = y;
    effect->maxZ = z;
  }
}

/* 8028FD2C_12.CPP */

/**
 * Returns an effect of the global pool to its free list.
 *
 * @behavior For a slot in use it clears the flag, lowers its counter, unlinks it from the global active list and pushes it on the global free list. Otherwise it does nothing.
 * @param node Effect to recycle.
 */
void SetN64_RecycleGlobalEffectNode(EffectSlot *node) {
    EffectSlot *oldHead;

    if (node->state & 1) {
        node->state &= ~1;
        if (node->counter != 0) {
            (*node->counter)--;
        }
        if (node->prev != 0) {
            node->prev->next = node->next;
        }
        if (node->next != 0) {
            node->next->prev = node->prev;
        }
        if (g_effectPoolActiveHead == node) {
            g_effectPoolActiveHead = node->next;
        }
        if (g_effectPoolActiveTail == node) {
            g_effectPoolActiveTail = node->prev;
        }
        oldHead = g_effectPoolFreeHead;
        node->prev = 0;
        *(EffectSlot *volatile *) &node->next = oldHead;
        g_effectPoolFreeHead = node;
    }
}

/**
 * Draws the effects of a pool that the camera can see.
 *
 * @behavior Queues each active effect that overlaps the clip bounds and frustum as a cached model in one batch. A lifetime above 0 and up to g_effectDefaultUpperBound sets the model fill alpha to fade it.
 * @param effectPool Effect pool.
 * @param view Gameplay camera.
 */
void SetN64_DrawVisibleEffects(char *effectPool, char *view) {
    EffectSlotPool *world = (void *)effectPool;
    GameplayCamera *camera = (void *)view;
    EffectSlot *entry;
    f32 value;
    f32 upper;
    f32 scale;
    f32 zero;

    Geometry_BeginModelBatch();
    entry = world->head;
    if (entry != 0) {
        zero = 0.0f;
        upper = g_effectDefaultUpperBound;
        scale = g_effectDefaultScale;
        do {
            if ((camera->clipBounds[1].x > entry->minX) &&
                (camera->clipBounds[0].x < entry->maxX) &&
                (camera->clipBounds[1].z > entry->minZ) &&
                (camera->clipBounds[0].z < entry->maxZ) &&
                (camera->clipBounds[1].y > entry->minY) &&
                (camera->clipBounds[0].y < entry->maxY) &&
                (Visdata_TestBoxAgainstFrustum(camera->clipPlanes, &entry->minX) != 0)) {
                value = entry->lifetime;
                g_menuModelFillEnabled = 0;
                if ((value > zero) && (value <= upper)) {
                    g_menuModelFillEnabled = 1;
                    g_menuModelFillColor[3] = value * scale;
                }
                Simple_DrawCachedModel((struct ObjB *)entry);
                g_menuModelFillEnabled = 0;
            }
            entry = entry->next;
        } while (entry != 0);
    }
    Geometry_FlushModelBatch();
}

/**
 * Adds the interactive effects in view to the world list.
 *
 * @behavior Clears every active effect cached resource. Effects with visibility bits 0x30000 equal to 0x20000, no flag 0x100, an allowed interaction and bounds overlapping g_cameraVolumeBounds are appended until the list holds 512.
 * @param effectPool Effect pool.
 * @param results World receiving the interactive entries.
 */
void SetN64_CollectVisibleEffectNodes(EffectSlotPool *effectPool, Shared_World *results) {
    f32 *bounds;
    s32 count;
    s32 mask;
    s32 required;
    s32 limit;
    EffectSlot *node;

    node = effectPool->head;
    if (node != 0) {
        mask = 0x30000;
        required = 0x20000;
        bounds = &g_cameraVolumeBounds.max;
        limit = 512;
        do {
            Simpinst_ClearCachedResource(node);
#if defined(__BYTE_ORDER__) && __BYTE_ORDER__ == __ORDER_LITTLE_ENDIAN__
            if (((node->flags & (mask >> 16)) == (required >> 16)) &&
                (InstHdr_CanActorReceiveInteraction(node) != 0) &&
                !(node->flags & 0x100) &&
#else
            if (((node->visibilityFlags & mask) == required) &&
                (InstHdr_CanActorReceiveInteraction(node) != 0) &&
                !(node->flags & 0x100) &&
#endif
                (bounds[0] > node->minX) &&
                (bounds[-3] < node->maxX) &&
                (bounds[2] > node->minZ) &&
                (bounds[-1] < node->maxZ) &&
                (bounds[1] > node->minY) &&
                (bounds[-2] < node->maxY)) {
                count = results->interactiveCount;
                if (count != limit) {
                    results->interactive[count] = (LevelActor *)node;
                    results->interactiveCount = count + 1;
                }
            }
            node = node->next;
        } while (node != 0);
    }
}

/**
 * Takes an actor from an effect pool.
 *
 * @behavior Recycles the tail actor when none is free, moves the first free slot to the front of the active list, marks it in use, resets its motion and zeroes its lifetime.
 * @param container Effect pool with at least one slot.
 * @return The actor.
 */
void *SetN64_AllocateActorFromPool(EffectSlotPool *container)
{
  void *actor;
  void *node;
  struct EffectSlot *next;
  if ((((EffectSlotPool *)container)->free) == 0)
  {
    SetN64_RecycleEffectNode(container, ((EffectSlotPool *)container)->tail);
  }
  node = ((EffectSlotPool *)container)->free;
  next = ((EffectSlotPool *)container)->head;
  ((EffectSlotPool *)container)->free = ((EffectSlot *)(node))->next;
  if (next != 0)
  {
    next->prev = node;
  }
  actor = ((EffectSlotPool *)container)->head;
  ((EffectSlot *)(node))->prev = 0;
  ((EffectSlot *)(node))->next = actor;
  ((EffectSlotPool *)container)->head = node;
  if ((((EffectSlotPool *)container)->tail) == 0)
  {
    ((EffectSlotPool *)container)->tail = node;
  }
  ((EffectSlot *)(node))->state |= 1;
  GameObject_ResetActorMotion(node);
  ((EffectSlot *)(node))->lifetime = 0.0f;
  return node;
}





/* SETN64_RECYCLEEFFECTNODE.CPP */

/**
 * Returns an effect to the free list of its pool.
 *
 * @behavior For a slot in use it clears the flag, lowers its counter, unlinks it from the pool active list and pushes it on the free list. Otherwise it does nothing.
 * @param container Effect pool that holds the effect.
 * @param actor Effect to recycle.
 */
void SetN64_RecycleEffectNode(void *container, EffectSlot *actor) {
    struct EffectSlot *freeNode;

    if (actor->state & 1) {
        actor->state &= ~1;
        if (actor->counter != 0) {
            (*actor->counter)--;
        }
        if (actor->prev != 0) {
            actor->prev->next = actor->next;
        }
        if (actor->next != 0) {
            actor->next->prev = actor->prev;
        }
        if (((EffectSlotPool *)container)->head == actor) {
            ((EffectSlotPool *)container)->head = actor->next;
        }
        if (((EffectSlotPool *)container)->tail == actor) {
            ((EffectSlotPool *)container)->tail = actor->prev;
        }
        freeNode = ((EffectSlotPool *)container)->free;
        actor->prev = 0;
        actor->next = freeNode;
        ((EffectSlotPool *)container)->free = actor;
    }
}

/* SETN64_ONWORLDVIEWDRAW.CPP */

/**
 * Perform the no-op callback.
 *
 * @behavior Does nothing.
 */
void SetN64_OnWorldViewDraw(void) {
}

/* SETN64_SETFRAMEDIRECTION.CPP */

/**
 * Clears the direction of a frame.
 *
 * @behavior Sets the x and y of the frame direction to 0.
 * @param frame Frame to clear.
 */
void SetN64_ClearFrameDirection(Frame *frame) {
    frame->direction.x = 0.0f;
    frame->direction.y = 0.0f;
}

/**
 * Hook called when a frame completes.
 *
 * @behavior Does nothing.
 * @param schedule Scheduler task.
 */
void SetN64_OnFrameComplete(void *schedule) {}


/**
 * Sets and normalizes the direction of a frame.
 *
 * @behavior Copies the vector into the frame and normalizes it.
 * @param frame Frame to update.
 * @param directionStorage Direction vector.
 */
void SetN64_SetFrameDirection(Frame *frame, CVector3 *directionStorage) {
    frame->direction = *directionStorage;
    Graphu64_NormalizeVec3(&frame->direction.x);
}

/**
 * Reads a player motion word and position into separate outputs.
 *
 * @behavior Stores the second actor motion word and the position z, x and y.
 * @param source Player to read.
 * @param word Receives actorMotionWords[1].
 * @param third Receives the position x.
 * @param fourth Receives the position y.
 * @param second Receives the position z.
 */
void SetN64_GetRecordOutputs(Player *source, int *word, float *third, float *fourth, float *second) {
    *word = source->actorMotionWords[1];
    *second = source->pos.z;
    *third = source->pos.x;
    *fourth = source->pos.y;
}

#if defined(VERSION_US)
/**
 * Perform no operation.
 *
 * @behavior Does nothing.
 */
void SetN64_EmptyFrameDirectionHookUs(void) {
}

/**
 * Perform no operation.
 *
 * @behavior Does nothing.
 */
void SetN64_EmptyFrameDirectionHookSecondUs(void) {
}
#endif

#if defined(VERSION_EU)
/**
 * Perform no operation.
 *
 * @behavior Does nothing.
 */
void SetN64_EmptyFrameDirectionHookEu(void) {
}

/**
 * Perform no operation.
 *
 * @behavior Does nothing.
 */
void SetN64_EmptyFrameDirectionHookSecondEu(void) {
}
#endif

/* SETN64_EMPTYSESSIONHOOKDEA.CPP */

#if defined(VERSION_US_REV1)
/**
 * First empty session hook of the US rev 1 build.
 *
 * @behavior Does nothing.
 */
void SetN64_EmptySessionHookRev1A(void) {
}

/**
 * Second empty session hook of the US rev 1 build.
 *
 * @behavior Does nothing.
 */
void SetN64_EmptySessionHookRev1B(void) {
}

/**
 * Third empty session hook of the US rev 1 build.
 *
 * @behavior Does nothing.
 */
void SetN64_EmptySessionHookRev1C(void) {
}

#endif

#if defined(VERSION_DE)
/**
 * First empty session hook of the DE build.
 *
 * @behavior Does nothing.
 */
void SetN64_EmptySessionHookDeA(void) {

}

/* Bytes the original holds up to the next 16-byte object boundary; no instruction reads them. */

#endif

#if defined(VERSION_DE)
/**
 * Perform no operation.
 *
 * @behavior Does nothing.
 */
void SetN64_EmptySessionHookDeB(void) {
}
#endif

/* SETN64_SETUPLOADINGBACKDROP.CPP */

#if defined(VERSION_DE)


/**
 * Draws the loading backdrop with its spinning model.
 *
 * @behavior Turns off the fog effect and model fill. When model 3600 exists it sets up the view, yaws the model by the transition time, draws it and draws the backdrop text of this build.
 * @param state Game session.
 */
void SetN64_SetupLoadingBackdrop(GameSession *state) {
    s32 handle, h2;
    u8 matrix[64];

    g_geometryFogEffectEnabled = 0;
    handle = Scene_FindModelIdIndex(&g_world, 3600);
    g_menuModelFillEnabled = 0;
    g_menuModelFillColor[0] = g_backdropModelFillValue;
    g_menuModelFillColor[1] = g_backdropModelFillValue;
    g_menuModelFillColor[2] = g_backdropModelFillValue;
    g_menuModelFillColor[3] = g_backdropModelFillValue;
    if (handle != -1) {
        Camera_SetupViewportAndFog(&g_fallbackScreenMessageEmitter);
        Graphu64_BuildTranslationMatrix(matrix, 0.0f, -100.0f, -500.0f);
        YawMatrixLocal(matrix, state->transitionTime * g_backdropYawRate);
        SwapMatrixUpForward(matrix);
        Graphu64_ConvertMatrixToFixed(matrix, VIEW_MATRICES + g_lightingBufferIndex * 64);
        h2 = Scene_GetIndexedModelResource(&g_world, handle);
        Geometry_BeginModelBatch();
        Geometry_QueueDirectModel(h2, VIEW_MATRICES + g_lightingBufferIndex * 64, &g_defaultParticleLighting, 0, -1);
        Geometry_FlushModelBatch();
        SetN64_DrawTextLines(state, 0, (void *)g_backdropTextLinesDe, g_hudReferenceViewportWidth / 2, 190, 10, g_backdropTextScalePair, (&g_backdropTextScalePair)[1]);
    }
}
#endif

/* SETN64_DRAWFULLSCREENBACKDROP.CPP */


/**
 * Draws the full screen backdrop image.
 *
 * @behavior Clears the depth rectangle, fills the frame with black and draws the sprite resource 902 scaled to
 *    the screen when it has a size.
 * @param session Game session.
 */
void SetN64_DrawFullscreenBackdrop(void *session) {
    Frame *frame = g_gameSession.ring.current;
    s32 width;
    s32 height;
    SetN64_ClearDepthRect(session, 0, SCREEN_WD, 0, SCREEN_HT, 0);
    width = 0;
    height = 0;
    gDPSetScissor(g_displayListCursor++, G_SC_NON_INTERLACE, 0, 0, SCREEN_WD - 1, SCREEN_HT - 1);
    gDPSetColorImage(g_displayListCursor++, G_IM_FMT_RGBA, G_IM_SIZ_16b, SCREEN_WD, (u32)((frame->colorImage)));
    gDPSetCycleType(g_displayListCursor++, G_CYC_FILL);
    gDPSetCombineLERP(g_displayListCursor++, 0, 0, 0, SHADE, 0, 0, 0, SHADE, 0, 0, 0, SHADE, 0, 0, 0, SHADE);
    gDPSetRenderMode(g_displayListCursor++, ((0)), 0);
    gDPSetFillColor(g_displayListCursor++, ((0x10001)));
    gDPFillRectangle(g_displayListCursor++, 0, 0, (SCREEN_WD), (SCREEN_HT));
    OnScreen_GetImageDimensions(902, 0, &width, &height);
    if (width != 0 && height != 0) {
        Onscrn_SetupSpriteMode(0xFF);
        OnScreen_DrawSpriteResource(902, 0, 0, 0, (f32)SCREEN_WD / (f32)width, (f32)SCREEN_HT / (f32)height, 1);
    }
}

/* SETN64_DRAWCREDITSLINES.CPP */

/**
 * Draws the visible lines of the scrolling credits.
 *
 * @behavior Sets up text drawing and walks lines from the current one, stepping down the screen until past the bottom. Alpha is 16 times y, capped at 255, so lines fade near the top. EU builds pick the language table.
 * @param session Unused session word.
 * @note The top edge is a zero-valued local, which keeps 0.0f in one saved register as the ROM does.
 */
void SetN64_DrawCreditsLines(s32 session) {
    s32 line;
    f32 y;
    char *text;
    f32 fade;
    s32 alpha;
    f32 top;

    top = 0.0f;
    line = g_creditsCurrentLine;
    y = g_creditsScrollPosition;
    OnScreen_SetupTextRendering();
    OnScreen_LoadTextTileModeTwo();
    OnScreen_SetTextScale(1.0f, 1.0f);
    do {
        #if defined(VERSION_EU) || defined(VERSION_EU_X)
        text = g_creditsLocalizedLines[g_gameSettings.language][line];
#else
        text = g_creditsLocalizedLines[0][line];
#endif
        if (text != 0) {
            fade = top;
            if (!(y < top)) {
                if (!(16.0f < y)) {
                    if (!(y < top)) {
                        fade = y * 16.0f;
                    }
                } else {
                    fade = 256.0f;
                }
            }
            if (fade > 255.0f) {
                fade = 255.0f;
            }
            alpha = fade;
            OnScreen_SetTextColors(0xFF, 0xFF, 0xFF, alpha, alpha, alpha);
            if (y >= top) {
                OnScreen_DrawTextWithShadow(text, (f32)(g_hudReferenceViewportWidth * 14 / 284), (f32)(s32)y,
                              g_hudReferenceViewportWidth * 0.0028169013f, g_hudReferenceViewportHeight * 0.0045045046f, 1, alpha,
                              g_creditsTextDrawingEnabled);
            }
            line++;
        }
        y += g_hudReferenceViewportHeight * 0.045045048f;
    } while (y <= g_hudReferenceViewportHeight);
}

/* CCREDITS_UPDATESCROLL.CPP */

#if !(defined(VERSION_EU) || defined(VERSION_EU_X))



/**
 * Scrolls the credits by one frame.
 *
 * @behavior While a skip is pending it counts down the timer, then selects the spawn after credits or fades to mode 1 and marks the credits seen. Otherwise it raises the scroll, steps to the next line past the boundary and requests the skip at the end of the list.
 * @param session Game session.
 */
void CCredits_UpdateScroll(void *session) {
    f32 remainingTime;
    f32 scrollBoundary;
    s32 nextLine;

    if (g_creditsSkipRequested != 0) {
        remainingTime = g_creditsLineTimer - g_frameElapsedTime;
        g_creditsLineTimer = remainingTime;
        if (remainingTime <= 0.0f) {
            Playerai_GetFirstPlayer(&g_playerViewRenderContext);
            if (g_creditsSelectSpawnOnExit != 0) {
                if (g_creditsReturnToFrontend == 0) {
                    SetN64_SelectSpawnAfterCredits(session, 1999);
                    return;
                }
                goto block_6;
            }
            if (g_creditsReturnToFrontend != 0) {
block_6:
                SetN64_SetTransitionTarget(session, 1);
                g_gameSettings.counters.m_bCreditsSeenOnce = 1;
            }
        }
    } else {
        if (g_hudReferenceViewportHeight >= 223) {
            g_creditsScrollPosition -= g_creditsNormalScrollStep;
        } else {
            g_creditsScrollPosition -= g_creditsFastScrollStep;
        }
        scrollBoundary = (f32)g_hudReferenceViewportHeight * g_creditsViewportHeightScale;
        if (g_creditsScrollPosition <= -scrollBoundary) {
            nextLine = g_creditsCurrentLine + 1;
            g_creditsCurrentLine = nextLine;
            g_creditsScrollPosition += scrollBoundary;
            if (g_creditsLocalizedLines[0][nextLine] == 0) {
                g_creditsSkipRequested = 1;
                g_creditsLineTimer = g_creditsNextLineDelay;
            }
        }
    }
}
#endif

/* SETN64.CPP */

/**
 * Initializes the scheduler, the frame ring and the sound context.
 *
 * @behavior Starts the scheduler thread and registers the game client, begins the fade in, resets the sky matrix and cinema state, resets the options on a cold boot, links each frame of the ring with its colour buffer, advances the display and initializes sound.
 * @param state Render state of the session.
 */
void SetN64_InitFrameRing(RenderState *state) {
    u32 i, count, previous, next;
    CGameStatus *counters;
    Frame *view;
    osCreateMesgQueue(&g_gameSchedulerMessageQueue, (s32)g_gameSchedulerMessages, 4096);
    XPlus_FillMemory((char *)g_schedulerThreadStack, 7, 0x2000);
    Sched_InitializeSchedulerThread((void *)&g_systemScheduler, (s32)&g_schedulerThreadStack[0x2000 / sizeof(u64)], g_schedulerThreadPriority, 0, 1);
    osScAddClient(&g_systemScheduler, &g_gameSchedulerClient, &g_gameSchedulerMessageQueue);
    state->handle = -1;
    SetN64_BeginSessionFadeIn(state);
    g_displayListCursor = 0;
    guMtxIdent((void *)&g_skyEffectProjectionMatrix);
    if (g_systemBootMarkerComparison) {
        Control_ResetActorSnapshot();
        Items_ResetGameOptions(&g_gameSettings);
    }
    i = 0;
    CCinema_ResetSequenceContext();
    Match_InitParticleQuad();
    Ovlgame_InitializeRenderDirection(&state->settings);
    count = g_renderFrameBufferCount;
    state->transitionBlocked = 0;
    state->enabled = 1;
    state->reservedTransitionState = 0;
    state->clockPaused = 0;
    counters = &g_gameSettings.counters;
    counters->first = 0;
    counters->m_bCreditsSeenOnce = 0;
    view = state->ring.views;
    if (count) do {
        previous = count - 1;
        previous = (i + previous) % count;
        next = count + 1;
        next = (i + next) % count;
        view->done.type = 2;
        view->colorImage = g_colorImageBuffers[i];

        view->previous = &state->ring.views[previous];
        view->next = &state->ring.views[next];
        SetN64_ClearFrameDirection(view++);
        ++i;
        count = g_renderFrameBufferCount;

    } while (i < count);
    SetN64_AdvanceDisplayFrame(&state->ring.display);
    SoundElement_InitializeContext();
}



/**
 * Returns the game settings record.
 *
 * @behavior Returns the address of g_gameSettings and writes nothing.
 * @return The game settings.
 */
static inline Shared_Game *currentGame(void) {
    return &g_gameSettings;
}
/**
 * Returns the round counters of the game settings.
 *
 * @behavior Returns the address of the counters and writes nothing.
 * @return The round counters.
 */
static inline CGameStatus *gameStatus(void) {
    return &g_gameSettings.counters;
}
/**
 * Runs the main game thread: brings up video and the game, then serves the scheduler forever.
 *
 * @behavior Sets up heap and video, hangs on an unsupported TV type, allocates buffers, builds the frame ring, player pools and frontend. Then it loops on messages: 1 updates the game mode, 2 records the finished frame and times the next, 4 (pre-reset) stops controllers and fades to mode 20.
 * @param session Game session driven by the loop.
 */
void SetN64_RunGameLoop(GameSession *session) {
    u32 i;
    s16 *msg;
    Audiomgr_InitHeap();
#if defined(VERSION_EU)
    System_CreateVideoManagerEu(254);
#else
    System_CreateVideoManager(254);
#endif
    osViBlack(1);
#if defined(VERSION_US) || defined(VERSION_US_REV1)
    if (g_consoleTvType != 1 && g_consoleTvType != 2) {
#else
    if (g_consoleTvType != 0) {
#endif
        for (;;) {
        }
    }
    Note_ClearRenderRecord(&g_renderResourceRecord);
    Note_AllocateRenderBuffers(&g_renderResourceRecord);
    osViSwapBuffer((s32)g_colorImageBuffers[0]);
    osViBlack(0);
    if (g_consoleTvType == 0) {
        g_displayedFramebufferAndRefreshRate[1] = 50.0f;
    } else {
        g_displayedFramebufferAndRefreshRate[1] = 60.0f;
    }
    g_gameSchedulerMessage = 0;
    g_gameModeTransitionFrames = 2;
    g_schedulerRetracesSinceSwap = 0;
    g_lastFrameRetraceCount = 0;
    g_previousFrameRetraceCount = 0;
    g_secondPreviousFrameRetraceCount = 0;
    g_thirdPreviousFrameRetraceCount = 0;
    g_schedulerSwapPending = 0;
    g_schedulerFrameQueueWriteIndex = 0;
    g_schedulerQueuedFrameCount = 0;
    g_schedulerFrameQueueReadIndex = 0;
    g_displayedFramebufferAndRefreshRate[0] = 0.0f;
    g_schedulerPendingFramebuffer = 0;
    SetN64_InitFrameRing((RenderState *)session);
#if defined(VERSION_US_REV1)
    /* the callback is passed as its physical address, without the KSEG0 bit */
    Libultra_SetDebugLinkCallback((int)addrLow_Tengine_QueryArtsendOverride);
    osSendMesg((OSMesgQueue *)g_debugLinkNotificationQueue, (OSMesg)CARTRIDGE_START_DEBUG_TIMER, 0);
#endif
    for (i = 0; i < g_renderFrameBufferCount; i++) {
        XPlus_FillMemory(g_colorImageBuffers[i], 0, g_hudReferenceViewportWidth * g_hudReferenceViewportHeight * 2);
    }
    Pools_ResetPlayers(session->players);
    Player_ResetMenuPool(session->menu);
    CCollision_Initialize();
    session->resource = Defs_ReadResourceWord(24) & 0x3FFFFFFF;
    Pools_ResetActorPools(session->players, 0);
    Player_InitializePlayerPool(session->menu, 0, 0);
    Scene_LoadSceneResources(&g_world, session->resource);
    if (g_controllerPresenceBits[0] == 0) {
        Ovlgame_InitializeControllerSession();
    }
    Hud_ResetHudCharTables(&session->hud);
    Note_AllocateScratchBuffer();
    Tsmos_InitFrontendOnce();
    SmXlate_SwitchScreen(2);
    g_frontendEntryState = 3;
    g_pakScanActive = 0;
    g_pakRecheckRequested = 0;
    g_pakRequestLatched = 0;
    g_pakUsable = 1;
    g_pakProbeRequested = 0;
    Control_EnableAllControllerPaks();
    gameStatus()->transitionActive = 0;
    SetN64_BeginModeTransition(session, SESSION_MODE_FRONTEND_START);
    for (;;) {
        Shared_Game *game = currentGame();
        osRecvMesg(&g_gameSchedulerMessageQueue, (OSMesg *)&g_gameSchedulerMessage, 1);
        msg = g_gameSchedulerMessage;
        switch (*msg) {
        case 1:
            SetN64_UpdateGameMode(session);
            break;
        case 2:
            if (msg == &session->ring.frames[0].done.type) {
                g_currentTaskFrame = &session->ring.frames[0];
            } else if (msg == &session->ring.frames[1].done.type) {
                g_currentTaskFrame = &session->ring.frames[1];
            } else if (msg == &session->ring.frames[2].done.type) {
                g_currentTaskFrame = &session->ring.frames[2];
            }
            if (session->mode == 20) {
                g_gameModeTransitionFrames++;
            } else {
                SetN64_UpdateFrameTiming(session);
            }
            /* The ROM keeps only the hoisted &g_gameSettings of this test: the store is dead (the next receive overwrites msg). */
            if (game->flags) {
                msg = 0;
            }
            break;
        case 4:
            g_systemBootMarker[0] = 0;
            Control_ResetControllerProfiles();
            Control_SetControllerMode(0);
            session->fastFade = 1;
            session->transitionBlocked = 1;
            SetN64_SetTransitionTarget(session, 20);
            break;
        }
    }
}



/**
 * Starts the display list of the current frame.
 *
 * @behavior Points the cursor at the ring frame commands and emits segment 0, two setup lists, the depth image, a full screen viewport and scissor.
 * @param world Unused.
 */
void SetN64_BeginFrameDisplayList(void *world) {
    Vp *viewport;
    g_displayListCursor = g_gameSession.ring.current->commands;
    gSPSegment(g_displayListCursor++, 0, 0);
    gSPDisplayList(g_displayListCursor++, g_cameraViewDisplayListPrimary);
    gSPDisplayList(g_displayListCursor++, g_cameraViewDisplayListSecondary);
    viewport = &g_fullScreenViewports[g_lightingBufferIndex];
    gDPSetDepthImage(g_displayListCursor++, g_depthImageBuffer);
    viewport->vp.vscale[0] = SCREEN_WD * 2;
    viewport->vp.vscale[1] = SCREEN_HT * 2;
    viewport->vp.vscale[2] = 1023;
    viewport->vp.vscale[3] = 0;
    viewport->vp.vtrans[0] = SCREEN_WD * 2;
    viewport->vp.vtrans[1] = SCREEN_HT * 2;
    viewport->vp.vtrans[2] = 0;
    viewport->vp.vtrans[3] = 0;
    gSPViewport(g_displayListCursor++, viewport);
    gDPSetScissor(g_displayListCursor++, G_SC_NON_INTERLACE, 0, 0, SCREEN_WD - 1, SCREEN_HT - 1);
}

/* rspboot text is 0xD0 bytes: it ends where the first graphics microcode text (g_graphicsMicrocodeText) starts. */


/**
 * Sends the graphics tasks of a frame to the scheduler and advances the ring.
 *
 * @behavior Fills the frame task, and the second task of a dual frame with the alternate microcode, writes back the data cache and submits them. It bumps the frame counters, flips the buffer index and assigns the next frame its command buffers.
 * @param display Display ring to advance.
 * @param frame Built frame to submit.
 */
void SetN64_SubmitFrameTasks(Display *display, Frame *frame)
{
    OSScTask *task;
    task = &frame->task;
    {
        s32 size, bytes;
        u64 *base;
        task->list.t.data_ptr = (u64 *)frame->commands;
        bytes = frame->commandBytes;
        size = g_graphicsMicrocodeTextSize;
        task->list.t.type = 1;
        task->list.t.ucode_boot = rspbootTextStart;
        base = g_graphicsMicrocodeDataSize;
        task->list.t.ucode_boot_size = RSP_BOOT_TEXT_SIZE;
        task->list.t.ucode_size = 0x1000;
        task->list.t.ucode_data_size = 0x800;
        task->list.t.yield_data_ptr = (u64 *)&g_graphicsTaskYieldBuffer;
        task->list.t.yield_data_size = 3072;
        task->list.t.ucode = (u64 *)g_graphicsMicrocodeText;
        task->list.t.ucode_data = (u64 *)g_graphicsMicrocodeData;
        task->list.t.flags = 0;
        task->list.t.dram_stack = 0;
        task->list.t.dram_stack_size = 0;
        task->list.t.output_buff = base;
        task->list.t.output_buff_size = (u64 *)((u8 *)base + size);
        task->list.t.data_size = bytes;
    }
    frame->task.next = 0;
    task->msgQ = &g_gameSchedulerMessageQueue;
    task->msg = &frame->done;
    task->framebuffer = frame->colorImage;
    if (frame->dual) task->flags = 3; else task->flags = 0x23;
    if (frame->dual) {
        s32 size, bytes;
        u64 *base;
        task = &frame->secondTask;
        task->list.t.data_ptr = (u64 *)frame->secondCommands;
        bytes = frame->secondCommandBytes;
        size = g_graphicsMicrocodeTextSize;
        task->list.t.type = 1;
        task->list.t.ucode_boot = rspbootTextStart;
        base = g_graphicsMicrocodeDataSize;
        task->list.t.ucode_boot_size = RSP_BOOT_TEXT_SIZE;
        task->list.t.ucode_size = 0x1000;
        task->list.t.ucode_data_size = 0x800;
        task->list.t.yield_data_ptr = (u64 *)&g_graphicsTaskYieldBuffer;
        task->list.t.yield_data_size = 3072;
        task->list.t.ucode = (u64 *)g_alternateGraphicsMicrocodeText;
        task->list.t.ucode_data = (u64 *)g_alternateGraphicsMicrocodeData;
        task->list.t.flags = 0;
        task->list.t.dram_stack = 0;
        task->list.t.dram_stack_size = 0;
        task->list.t.output_buff = base;
        task->list.t.output_buff_size = (u64 *)((u8 *)base + size);
        task->list.t.data_size = bytes;
        frame->secondTask.next = 0;
        task->flags = 0x23;
        task->msgQ = &g_gameSchedulerMessageQueue;
        task->msg = &frame->done;
        task->framebuffer = frame->colorImage;
    }
    osWritebackDCacheAll();
    Sched_SendSchedulerTask(&g_systemScheduler, &frame->task);
    if (frame->dual) Sched_SendSchedulerTask(&g_systemScheduler, &frame->secondTask);
    g_gameFrameCounter++;
    g_gameLoopFrameCount++;
    g_lightingBufferIndex ^= 1;
    display->current = &display->frames[g_gameFrameCounter % g_renderFrameBufferCount];
    display->current->commands = g_lightingBufferIndex ? g_displayListBuffers[1] : g_displayListBuffers[0];
    display->current->secondCommands = g_lightingBufferIndex ? g_secondaryDisplayListBufferZero : g_secondaryDisplayListBufferAlternate;
}

/* SETN64_CLEARDEPTHRECT.CPP */


/**
 * Clears a rectangle of the depth buffer by drawing into it.
 *
 * @behavior Targets the depth image in fill mode and fills the far value. Interlaced, it alternates far and 0 by single lines in video mode 0, else by line pairs. It restores the frame colour image and leaves 2-cycle mode.
 * @param session Unused.
 * @param ulx Left x in pixels.
 * @param lrx Right x in pixels.
 * @param uly Top y in pixels.
 * @param lry Bottom y in pixels.
 * @param interlaced Nonzero selects the alternating line pattern.
 */
void SetN64_ClearDepthRect(void *session, s32 ulx, s32 lrx, s32 uly, s32 lry, s32 interlaced) {
    s32 y;

    gDPPipeSync(g_displayListCursor++);
    Geometry_SetModePreset(20);
    gDPSetColorImage(g_displayListCursor++, G_IM_FMT_RGBA, G_IM_SIZ_16b, g_hudReferenceViewportWidth, (u32)((g_depthImageBuffer)));
    gDPPipeSync(g_displayListCursor++);
    gDPSetCycleType(g_displayListCursor++, G_CYC_FILL);
    if (!interlaced) {
        gDPSetFillColor(g_displayListCursor++, ((0xFFFCFFFC)));
        gDPFillRectangle(g_displayListCursor++, (ulx), (uly), (lrx), (lry));
    } else if (g_frontendCurrentVideoModeIndex == 0) {
        gDPSetFillColor(g_displayListCursor++, ((0xFFFCFFFC)));
        for (y = uly; y < lry; y += 2) {
            gDPFillRectangle(g_displayListCursor++, (ulx), (y), (lrx), (y));
        }
        gDPSetFillColor(g_displayListCursor++, ((0)));
        for (y = uly + 1; y < lry; y += 2) {
            gDPFillRectangle(g_displayListCursor++, (ulx), (y), (lrx), (y));
        }
    } else {
        gDPSetFillColor(g_displayListCursor++, ((0xFFFCFFFC)));
        for (y = uly; y < lry; y++) {
            if ((y & 3) < 2) {
                gDPFillRectangle(g_displayListCursor++, (ulx), (y), (lrx), (y));
            }
        }
        gDPSetFillColor(g_displayListCursor++, ((0)));
        for (y = uly; y < lry; y++) {
            if ((y & 3) >= 2) {
                gDPFillRectangle(g_displayListCursor++, (ulx), (y), (lrx), (y));
            }
        }
    }
    gDPSetColorImage(g_displayListCursor++, G_IM_FMT_RGBA, G_IM_SIZ_16b, g_hudReferenceViewportWidth, (u32)((g_gameSession.ring.current->colorImage)));
    gDPPipeSync(g_displayListCursor++);
    gDPSetCycleType(g_displayListCursor++, G_CYC_2CYCLE);
}

/**
 * Draws a list of centered text lines, optionally on a black screen.
 *
 * @behavior Scales y to the screen height, can clear depth and fill the screen black first, sets grey-white text with a one pixel shadow and draws each line.
 * @param state Session, passed on to the depth clear.
 * @param drawBackdrop Nonzero fills a black backdrop first.
 * @param lines Null terminated string list.
 * @param x Center x in pixels.
 * @param y First line y on a 222-line screen.
 * @param lineStep Line spacing, multiplied by the computed y scale.
 * @param scaleX Horizontal text scale factor.
 * @param scaleY Vertical text scale factor.
 */
void SetN64_DrawTextLines(void *state, s32 drawBackdrop, char **lines, s32 x, s32 y, s32 lineStep, f32 scaleX, f32 scaleY) {
    Frame *frame = g_gameSession.ring.current;
    s32 i;
    char *text;

    y = y * g_hudReferenceViewportHeight / 222;
    if (drawBackdrop) {
        SetN64_ClearDepthRect(state, 0, g_hudReferenceViewportWidth, 0, g_hudReferenceViewportHeight, 0);
        gDPSetScissor(g_displayListCursor++, G_SC_NON_INTERLACE, 0, 0, g_hudReferenceViewportWidth - 1, g_hudReferenceViewportHeight - 1);
        gDPSetColorImage(g_displayListCursor++, G_IM_FMT_RGBA, G_IM_SIZ_16b, g_hudReferenceViewportWidth, (u32)frame->colorImage);
        gDPSetCycleType(g_displayListCursor++, G_CYC_FILL);
        gDPSetCombineLERP(g_displayListCursor++, 0, 0, 0, SHADE, 0, 0, 0, SHADE, 0, 0, 0, SHADE, 0, 0, 0, SHADE);
        gDPSetRenderMode(g_displayListCursor++, 0, 0);
        gDPSetFillColor(g_displayListCursor++, 0x00010001);
        gDPFillRectangle(g_displayListCursor++, 0, 0, g_hudReferenceViewportWidth, g_hudReferenceViewportHeight);
    }
    OnScreen_SetupTextRendering();
    OnScreen_SetTextColors(0xFF, 0xFF, 0xFF, 200, 200, 200);
    scaleX = scaleX * g_hudReferenceViewportWidth * (1.0f / 284.0f);
    scaleY = scaleY * g_hudReferenceViewportHeight * (1.0f / 222.0f);
    scaleX *= (g_hudReferenceViewportHeight >= 223) ? 0.8f : 0.85f;
    scaleY *= 0.5f;
    OnScreen_SetTextScale(scaleX, scaleY);
    g_gameSession.hud.shadowX = 1;
    g_gameSession.hud.shadowY = 1;
    for (i = 0; lines[i] != 0; i++) {
        text = lines[i];
        Onscrn_DrawText(text, x, y, 0xFF, 1, 1, 1.0f, 1.0f);
        y = y + lineStep * scaleY;
    }
}

/* SETN64_BUILDANDSUBMITSESSIONFRAME.CPP */


/**
 * Tells whether a screen fade is running.
 *
 * @behavior Reads the mode byte and writes nothing.
 * @param mode Fade mode byte.
 * @return 1 when nonzero, otherwise 0.
 */
static __inline__ s32 hasFadeMode(u8 *mode) { return *mode != 0; }
/**
 * Builds, times and submits one frame, then advances the screen fade.
 *
 * @behavior Builds the display list through the mode draw handler and fade overlay, records its size and build time, and submits it, or posts the done message when the cache slot says not to. Fade mode 1 fades in; mode 2 fades out and then enters mode 20. It then updates the cinema sequence.
 * @param world Session being drawn.
 */
void SetN64_BuildAndSubmitSessionFrame(TimingWorld *world) {
    u8 color[4];
    void (*draw)(TimingWorld *);
    f32 updatedFade;
    f32 fadeLimit;
    f32 fade;
    f32 step;
    f32 speed;
    f32 fadeOutSpeed;
    f32 nextFade;
    f32 elapsed;
    s32 alpha;
    u32 previousMode;
    u32 listBytes;
    u32 maxListBytes;
    u64 start;
    u64 end;
    u64 duration;
    u64 startTime;
    u8 fadeMode;

    start = osGetTime();
    previousMode = (u32) start;
    startTime = start;
    g_currentTaskFrame = g_gameSession.ring.current;
    Cache_SelectResourceSlot(0, g_lightingBufferIndex);
    TextLoad_ResetTextureCache();
    Geometry_InitializeModelRenderState();
    SetN64_BeginFrameDisplayList(world);
    Defs_ToggleSavedFlag();
    Control_TrackControllerPakChanges();
    Camera_UpdateViewportLayoutAndBounds(&world->viewport);
    SetN64_CommitSessionInputs(world);
    draw = g_sessionDrawHandlers[world->currentMode].draw;
    if (draw != 0) {
        draw(world);
    }
    if (g_currentTaskFrame->dual == 0) {
        color[0] = 0;
        color[1] = 0;
        color[2] = 0;
        fadeLimit = world->fade;
        alpha = 0xFF;
        if (!(fadeLimit < 0.0f)) {
            alpha = 0;
            if (!(g_sessionFrameFadeLimit < fadeLimit)) {
                alpha = 0xFF;
                if (!(fadeLimit < 0.0f)) {
                    alpha = ~(s32) (fadeLimit * g_sessionFrameFadeAlphaScale);
                }
            }
        }
        color[3] = alpha;
        SetN64_DrawColorRectangle(world, &color[0], 0, 0, g_hudReferenceViewportWidth, g_hudReferenceViewportHeight);
    }
    if (g_selectionMessageStage != 0) {
        if (g_selectionMessageStage == 20) {
            Frontend_AdvanceVideoMode();
        }
        SetN64_ClearDepthRect(world, 0, 480, 0, 360, 0);
        gDPSetScissorFrac(g_displayListCursor++,0,0,0,0x77C,0x59C);
        gDPSetColorImage(g_displayListCursor++,G_IM_FMT_RGBA,G_IM_SIZ_16b,480,g_currentTaskFrame->colorImage);
        gDPSetCycleType(g_displayListCursor++,G_CYC_FILL);
        gDPSetCombineLERP(g_displayListCursor++,0,0,0,SHADE,0,0,0,SHADE,0,0,0,SHADE,0,0,0,SHADE);
        gDPSetRenderMode(g_displayListCursor++,G_RM_NOOP,G_RM_NOOP2);
        gDPSetFillColor(g_displayListCursor++,0x10001);
        gDPFillRectangle(g_displayListCursor++,0,0,480,360);
        g_selectionMessageStage--;
    }
    gDPFullSync(g_displayListCursor++);
    gSPEndDisplayList(g_displayListCursor++);
    maxListBytes = g_maximumDisplayListBytes;
    listBytes = (u8 *)g_displayListCursor - (u8 *)g_currentTaskFrame->commands;
    g_currentTaskFrame->commandBytes = listBytes;
    if (maxListBytes < listBytes) {
        maxListBytes = listBytes;
    }
    g_maximumDisplayListBytes = maxListBytes;
    g_currentTaskFrame->dual = 0;
    g_currentTaskFrame->ticks = (s32) g_frameTimingTicks;
    end = osGetTime();
    duration = ((end - startTime) << 6) / 3;
    elapsed = (f32)duration;
    rwFrameBuildSeconds = elapsed * g_frameBuildTickScale;
    if (Cache_FinishResourceSlot(0) != 0) {
        SetN64_SubmitFrameTasks(world, g_currentTaskFrame);
    } else {
        osSendMesg(&g_gameSchedulerMessageQueue, &g_currentTaskFrame->done, 1);
    }
    if (hasFadeMode(&world->fadeMode)) {
        speed = g_sessionFrameFadeRate;
        if(world->fadeFast) speed = g_sessionFrameFastFadeRate;
        fadeOutSpeed = speed;
        fadeMode = world->fadeMode;
        if (fadeMode != 1) {
            if (fadeMode == 2) {
                fade = world->fade;
                step = 0.0f;
                if (fade > step) {
                    speed = g_frameElapsedTime;
                    updatedFade = fade - (fadeOutSpeed * speed);
                    world->fade = updatedFade;
                    if (updatedFade < step) {
                        world->fade = 0.0f;
                    }
                } else {
                    world->fade = fade - g_sessionFrameFadeHoldStep;
                }
                if (world->fade < g_sessionFrameFadeTransitionThreshold) {
                    previousMode = world->currentMode;
                    world->currentMode = 20;
                    world->fade = 0;
                    world->fadeMode = 1;
                    world->previousMode = previousMode;
                }
            }
        } else {
            step = g_frameElapsedTime;
            fade = world->fade;
            if (step < g_sessionFrameMinimumFadeStep) {
                nextFade = fade + (speed * g_sessionFrameMinimumFadeStep);
            } else {
                nextFade = fade + (speed * step);
            }
            fadeLimit = g_sessionFrameFadeMaximum;
            world->fade = nextFade;
            if (fadeLimit <= nextFade) {
                world->fadeMode = 0;
                world->fade = fadeLimit;
                world->fadeFast = 0;
            }
        }
    }
    CCinema_UpdateSequence();
}

/* SETN64_UPDATEFRAMETIMING.CPP */

/**
 * Averages the recent frame retrace counts while ignoring the largest.
 *
 * @behavior Sums the last four counts, removes the maximum, adds 2 and divides by 3. Writes nothing.
 * @return The rounded up mean of the three smallest counts.
 */
static inline u32 averageFour(void) {
 s32 sum;
 s32 maximum;
 sum=g_lastFrameRetraceCount+g_previousFrameRetraceCount+g_secondPreviousFrameRetraceCount+g_thirdPreviousFrameRetraceCount;
 maximum=g_thirdPreviousFrameRetraceCount;
 if((u32)maximum<g_secondPreviousFrameRetraceCount)maximum=g_secondPreviousFrameRetraceCount;
 if((u32)maximum<g_previousFrameRetraceCount)maximum=g_previousFrameRetraceCount;
 if((u32)maximum<g_lastFrameRetraceCount)maximum=g_lastFrameRetraceCount;
 { s32 adjusted=maximum-2; return ((u32)sum-(u32)adjusted)/3; }
}
/**
 * Tells whether the paused final sequence should lead to the credits.
 *
 * @behavior While no team wheel node is live and sequence request 120 is in its window, the first idle frame sets the round counters flag and requests a camera refresh. With the flag set it reports the playback pause state.
 * @param world Session; its live menu node count gates the flag.
 * @return 1 when the flag is involved and playback is paused, otherwise 0.
 */
static inline s32 idlePause(TimingWorld *world) {
 if(Menu_CountLiveNodes(&g_matchEndingTeamWheelClose)==0 && Cinema_IsSequenceInWindow()!=0 && Cinema_GetSequenceRequest()==120) {
 if(g_gameSettings.counters.first==0) {
 if(world->menuNodeCount==0) { g_gameSettings.counters.first=1;Track_RequestCameraRefresh(); }
 goto checkFlag;
 }
 goto active;
 }
 checkFlag:
 if(g_gameSettings.counters.first!=0) {
 active:
 if(Cinema_GetPlaybackPauseState()!=0) return 1;
 }
 return 0;
}
/**
 * Sets the frame time step, renders a frame and advances the session clocks.
 *
 * @behavior Derives ticks from recent retrace counts (at least 2, or 4 during a sequence outside the short-screen credits) and g_frameElapsedTime in fifteenths of a second, real time during a sequence. It compacts the cache, draws, advances clocks and may start a fade to the credits.
 * @param world Session being updated.
 */
void SetN64_UpdateFrameTiming(TimingWorld *world) {
    f32 scaledFrameTime;
    f32 unusedTimingFloat1;
    s32 unusedTimingWord2;
    s32 unusedTimingWord3;
    s32 unusedTimingWord4;
    s32 unusedTimingWord5;
    s32 unusedTimingWord6;
    s32 unusedTimingWord7;
    s32 unusedTimingWord8;
    s32 unusedTimingWord9;
    s32 idle;
    u32 unusedTimingWord10;
    u32 unusedTimingWord11;
    u32 unusedTimingWord12;
    u32 sessionMode;
    u32 unusedTimingWord13;
    u32 unusedTimingWord14;
    u32 unusedTimingWord15;
    u32 unusedTimingWord16;
    u32 unusedTimingWord17;
    u32 unusedTimingWord18;
    u64 nowTicks;
    u64 elapsedUnits;
    u64 unusedTimingTicks19;

    nowTicks = osGetTime();
    elapsedUnits = __udivdi3((nowTicks-g_previousFrameSystemTime)<<6,3000);
#if defined(VERSION_DE)
    scaledFrameTime = (f32)elapsedUnits * g_systemTimeFrameScale * g_systemTimeFrameRateDe;
#else
    scaledFrameTime = (f32)elapsedUnits * g_systemTimeFrameScale * g_systemTimeFrameRate;
#endif
    g_previousFrameSystemTime = nowTicks;
    if (Tsmos_IsFrontendActive() == 0) {
        if (SetN64_IsModeThirteen() == 0) {
            world->menuNodeCount = 0;
        } else {
            world->menuNodeCount = Menu_CountLiveNodes(&world->viewport.self.messageList.head);
        }
    }
    if (g_initialMatchStartPending != 0) {
        sessionMode = world->currentMode;
        if (sessionMode == 11) {
            world->menuNodeCount = 1;
            goto block_10;
        }
    } else {
block_10:
        sessionMode = world->currentMode;
    }
 switch(sessionMode) { case 1: case 3: case 4: {
 g_frameTimingTicks=averageFour()>1 ? averageFour():2;
 break; } default: {
 g_frameTimingTicks=averageFour()>1 ? averageFour():2;
 if(Cinema_IsSequenceInWindow()!=0) {
 if((u32)(world->currentMode-16)<2 && g_hudReferenceViewportHeight<223) {
 g_frameTimingTicks=averageFour()>1 ? averageFour():2;
 } else {
 g_frameTimingTicks=averageFour()>3 ? averageFour():4;
 }
 }
 }
 }
    g_frameElapsedTime = (f32) (g_frameTimingTicks * 15) / g_displayedFramebufferAndRefreshRate[1];
    if (Cinema_IsSequenceInWindow() != 0) {
        g_frameElapsedTime = scaledFrameTime;
    }
#if defined(VERSION_DE)
    if (Cinema_IsSequenceInWindow() != 0) {
        g_frameElapsedTime = g_frameElapsedTime * g_systemTimeFrameRate;
    }
#endif
    Cache_RunCompactionPasses(0);
    g_currentTaskFrame = g_gameSession.ring.current;
    SetN64_BuildAndSubmitSessionFrame(world);
    world->elapsedTime = world->elapsedTime + g_frameElapsedTime;
    SetN64_AdvanceGameClock(world);
    idle=idlePause(world);
    if ((idle != 0) && (world->currentMode != 16) && (world->pendingMode != 16)) {
        world->fadeMode = 2;
        world->pendingMode = 16;
    }
}

/* SETN64_STARTSESSIONTHREADS.CPP */

/**
 * Starts the bootstrap thread of the game.
 *
 * @behavior Passes g_gameSession to SetN64_StartBootstrapThread.
 */
void SetN64_StartSessionThreads(void) {
    SetN64_StartBootstrapThread((s32 *)&g_gameSession);
}

/* SETN64_ADVANCEDISPLAYFRAME.CPP */


/**
 * Creates and starts the bootstrap thread.
 *
 * @behavior Zero fills its stack, creates thread 0 running SetN64_RunBootstrapThread with a zero argument and starts it.
 * @param session Unused.
 */
void SetN64_StartBootstrapThread(s32 *session) {
    XPlus_FillMemory((s32)g_bootstrapThreadStack, 0, 128);
    osCreateThread((s32)g_bootstrapThread, 0, addrLow_SetN64_RunBootstrapThread, 0, (s32)&g_bootstrapThreadStack[0x80 / sizeof(u64)], g_bootstrapThreadPriority);
    osStartThread(g_bootstrapThread);
}

/**
 * Starts the game thread and turns the caller into the idle thread.
 *
 * @behavior Creates and starts thread 1 running SetN64_RunGameThread, clears the session enabled flag, sets the caller priority to g_videoFrameSchedulingMode and loops forever.
 * @param gameSession Game session.
 * @param threadArgument Argument handed to the game thread.
 * @note Never returns.
 */
void SetN64_StartGameThreadAndIdle(s32 *gameSession, s32 threadArgument) {
    XPlus_FillMemory((s32)g_gameThreadStack, 1, 0x8000);
    osCreateThread((s32)g_gameThread, 1, addrLow_SetN64_RunGameThread, threadArgument, (s32)g_schedulerThreadStack, g_gameThreadPriority);
    osStartThread(g_gameThread);
    {
        s32 schedulingPriority = g_videoFrameSchedulingMode;
        ((GameSession *)gameSession)->enabled = 0;
        osSetThreadPri(0, schedulingPriority);
    }
loop_1:
    goto loop_1;
}
/**
 * Selects the next frame of the display ring.
 *
 * @behavior Bumps the frame counters, flips the buffer index, makes the next ring frame current and assigns its primary and secondary command buffers.
 * @param display Display ring.
 */
void SetN64_AdvanceDisplayFrame(Display *display) {
 unsigned int index; Frame *frame;
 index=++g_gameFrameCounter%g_renderFrameBufferCount;
 g_gameLoopFrameCount++;
 g_lightingBufferIndex^=1;
 display->current=&display->frames[index];
 display->current->commands = g_lightingBufferIndex ? g_displayListBuffers[1] : g_displayListBuffers[0];
 frame = display->current;
 frame->secondCommands = g_lightingBufferIndex ? g_secondaryDisplayListBufferZero : g_secondaryDisplayListBufferAlternate;
}

/* SETN64_DRAWCOLORRECTANGLE.CPP */




/**
 * Draws a blended rectangle of one colour.
 *
 * @behavior Does nothing for zero alpha. Otherwise it emits 1-cycle state, the primitive colour and a fill rectangle with negative coordinates clamped to 0.
 * @param session Unused.
 * @param color Four bytes of red, green, blue and alpha.
 * @param left Left x in pixels.
 * @param top Top y.
 * @param right Right x.
 * @param bottom Bottom y.
 */
void SetN64_DrawColorRectangle(void *session, u8 *color, s32 left, s32 top, s32 right, s32 bottom) {
    if (color[3] != 0) {
        gDPPipeSync(g_displayListCursor++);
        gDPSetCycleType(g_displayListCursor++, G_CYC_1CYCLE);
        Geometry_SetModePreset(19);
        Geometry_SetCombineMode(25);
        gDPSetPrimColor(g_displayListCursor++, 255, 255, color[0], color[1], color[2], color[3]);
        {
            Gfx *cmd = g_displayListCursor++;
            s32 x, y, x0, y0;
            u32 high, low, high0;
            x = right;
            if (x < 0) x = 0;
            y = bottom;
            high = _SHIFTL(x,14,10);
            if (y < 0) y = 0;
            low = _SHIFTL(y,2,10) | _SHIFTL(G_FILLRECT,24,8);
            cmd->words.w0 = high | low;
            x0 = left;
            if (x0 < 0) x0 = 0;
            y0 = top;
            high0 = _SHIFTL(x0,14,10);
            if (y0 < 0) y0 = 0;
            cmd->words.w1 = high0 | _SHIFTL(y0,2,10);
        }
    }
}

/**
 * Commits the controller input of the frame.
 *
 * @behavior Calls Control_CommitControllerInputs.
 * @param session Unused.
 */
void SetN64_CommitSessionInputs(void *session) {
    Control_CommitControllerInputs();
}

/**
 * Picks a spawn and starts a new round with a reset clock.
 *
 * @behavior Falls back to 0 when no placed object has the key, zeroes the game clock and first flag, then stores the selector and begins a fade to the round mode.
 * @param gameSession Game session.
 * @param target Spawn key.
 */
void SetN64_SelectSpawnAndStartSession(GameSession *gameSession, s32 target) {
    Shared_Placed spawn;
    s32 selectionValues;

    selectionValues = target;
    if (Scene_FindPlacedObjectsByKey(&g_world, -1, selectionValues, &spawn, 1) == 0) {
        selectionValues = 0;
    }
    g_gameSettings.counters.m_GameTimeFifteenth = 0;
    g_gameSettings.counters.m_GameTimeSeconds = 0;
    g_gameSettings.counters.m_GameTimeMinutes = 0;
    g_gameSettings.counters.m_GameTimeHours = 0;
    g_gameSettings.counters.first = 0;
    gameSession->phase = 2;
    gameSession->selector = selectionValues;
    gameSession->selectionActive = 1;
    gameSession->target = SESSION_MODE_ROUND;
}

/**
 * Rebuilds the camera and player pools of a session.
 *
 * @behavior Calls Pools_ResetActorPools and Player_InitializePlayerPool.
 * @param owner Game session.
 * @param count Number of players, 0 to only free.
 * @param forceActive Nonzero forces the single player active.
 */
void SetN64_ResetSessionPlayerPools(GameSession *owner, s32 count, s32 forceActive) {
    Pools_ResetActorPools(owner->players, count);
    Player_InitializePlayerPool(owner->menu, count, forceActive);
}

/* SETN64_UPDATEFADETRANSITION.CPP */















/**
 * Draws the black overlay of the session fade.
 *
 * @behavior Maps the session timer to alpha, opaque at 0 or below and clear above the fade limit, and draws it over the screen.
 * @param session Game session.
 */
void SetN64_DrawSessionFade(struct GameSession *session) {
    s8 color[4];
    f32 value;
    s32 alpha;

    color[0] = 0;
    color[1] = 0;
    color[2] = 0;
    value = session->timer;
    alpha = 0xFF;
    if (!(value < 0)) {
        alpha = 0;
        if (!((&g_systemTimeFrameRate)[1] < value)) {
            alpha = 0xFF;
            if (!(value < 0)) {
                alpha = ~(s32)(value * g_sessionFadeAlphaScale);
            }
        }
    }
    color[3] = alpha;
    SetN64_DrawColorRectangle(session, color, 0, 0, SCREEN_WD, SCREEN_HT);
}

/**
 * Compares two byte strings lexicographically.
 *
 * @behavior Compares unsigned bytes up to the first terminator. Writes nothing.
 * @param a NUL terminated string.
 * @param b NUL terminated string.
 * @return -1 when a sorts first or either pointer is null, 1 when b sorts first, 0 when equal.
 */
int SetN64_CompareByteStrings(u8 *a, u8 *b) {
 if (!a || !b) return -1;
 while (*a && *b) {
  if (*a < *b) return -1;
  if (*a > *b) return 1;
  a++; b++;
 }
 if (*a) return 1;
 if (*b) return -1;
 return 0;
}

/**
 * Copies a NUL terminated byte string.
 *
 * @behavior Copies bytes including the terminator, without a length limit.
 * @param destination Buffer large enough for the string.
 * @param source String to copy.
 * @return The destination.
 * @hazard No bounds check.
 */
u8 *SetN64_CopyString(u8 *destination, u8 *source)
{
  u8 *readCursor;
  u8 *writeCursor;
  u8 firstByte;
  u8 copiedByte;
 do { firstByte = *source; readCursor = source + 1; } while (0);
  *destination = firstByte;
  writeCursor = destination - -1;
  if (firstByte & 0xFF)
  {
    do
    {
      copiedByte = *readCursor;
      readCursor += 1;
      *writeCursor = copiedByte;
      writeCursor += 1;
    }
    while (copiedByte & 0xFF);
  }
  return destination;
}

/**
 * Tells whether the session is in the round mode (13).
 *
 * @behavior Reads g_gameSession.mode and writes nothing.
 * @return 1 for mode 13, otherwise 0.
 */
int SetN64_IsModeThirteen(void) {
    return g_gameSession.mode == 13;
}

/**
 * Entry of the bootstrap thread.
 *
 * @behavior Calls SetN64_StartGameThreadAndIdle with g_gameSession.
 * @param threadArgument Thread argument, passed to the game thread.
 */
void SetN64_RunBootstrapThread(s32 threadArgument) {
    SetN64_StartGameThreadAndIdle(&g_gameSession, threadArgument);
}

/**
 * Entry of the game thread.
 *
 * @behavior Formats the build version text, enables the FPU divide by zero exception and runs the game loop.
 */
void SetN64_RunGameThread(void) {
    Libc_FormatString(g_buildVersionTextBuffer, g_buildVersionFormat, g_buildTimestampText, g_buildVersionSuffix);
    __osSetFpcCsr(__osGetFpcCsr() | 0x400);
    SetN64_RunGameLoop(&g_gameSession);
}

/**
 * Starts a fade in from black.
 *
 * @behavior Sets phase 1, timer 0 and the normal fade rate.
 * @param gameSession Game session.
 */
void SetN64_BeginSessionFadeIn(struct GameSession *gameSession) {
    gameSession->phase = 1;
    gameSession->timer = 0;
    gameSession->fastFade = 0;
}

/**
 * Steps the session fade by the frame time.
 *
 * @behavior Phase 2 lowers the timer to 0, then by 1 per call until below -4, and switches to mode 20 fading in. Phase 1 raises it to 1 and ends. The rate is 0.1, or 0.5 when fast, per time unit.
 * @param session Game session.
 */
void SetN64_UpdateFadeTransition(GameSession *session) {
    f32 step;
    f32 rate;
    f32 timer;
    f32 next;

    if (session->phase == 0) {
        return;
    }
    step = 0.1f;
    if (session->fastFade != 0) {
        step = 0.5f;
    }
    rate = step;
    switch (session->phase) {
    case 2:
        timer = session->timer;
        if (timer > 0.0f) {
            step = g_frameElapsedTime;
            next = timer - rate * step;
            session->timer = next;
            if (next < 0.0f) {
                session->timer = 0.0f;
            }
        } else {
            session->timer = timer - 1.0f;
        }
        if (session->timer < -4.0f) {
            s32 saved = session->mode;
            session->mode = SESSION_MODE_TRANSITION;
            session->timer = 0.0f;
            session->phase = 1;
            session->previousMode = saved;
        }
        break;
    case 1:
        timer = session->timer;
        if (g_frameElapsedTime < 0.5f) {
            next = timer + step * 0.5f;
        } else {
            next = timer + step * g_frameElapsedTime;
        }
        session->timer = next;
        if (next >= 1.0f) {
            session->phase = 0;
            session->timer = 1.0f;
            session->fastFade = 0;
        }
        break;
    }
}

/* SETN64_UPDATEGAMEMODE.CPP */

/**
 * Enters the transition mode on the way to a target mode.
 *
 * @behavior Saves the previous mode, switches to mode 20 with a fade in and stores the target. With an actor snapshot active the timer starts at g_snapshotModeTransitionTimer.
 * @param session Game session.
 * @param targetMode Mode to enter after the transition.
 */
void SetN64_BeginModeTransition(GameSession *session, s32 targetMode) {
    s32 saved;

    saved = session->mode;
    session->phase = 1;
    session->timer = 0;
    session->mode = SESSION_MODE_TRANSITION;
    session->target = targetMode;
    session->previousMode = saved;
    if (Control_IsSnapshotActive() != 0) {
        session->timer = g_snapshotModeTransitionTimer;
    }
}

/**
 * Starts a fade out toward a mode.
 *
 * @behavior Sets phase 2 and the target mode.
 * @param object Game session.
 * @param value Target session mode.
 */
void SetN64_SetTransitionTarget(GameSession *object, int value) {
    object->phase = 2;
    object->target = value;
}

typedef void (*SessionUpdateHandler)(void *);

/**
 * Runs one scheduler tick of the current session mode.
 *
 * @behavior Ticks the snapshot countdown, calls the mode update handler and, outside mode 20, consumes one counted frame by running the frame timing. It counts the update.
 * @param session Game session.
 */
void SetN64_UpdateGameMode(GameSession *session) {
    s32 field;
    SessionUpdateHandler fn;

    if (g_sessionUpdateResetFlag != 0) {
        g_sessionUpdateResetFlag = 0;
    }
    Control_TickSnapshotCountdown();
    field = (session)->mode;
    fn = ((SessionHandlerRow *)g_sessionUpdateHandlers)[field].update;
    if (fn != 0) {
        fn(session);
        field = (session)->mode;
    }
    if (field != 20 && g_gameModeTransitionFrames != 0) {
        g_gameModeTransitionFrames -= 1;
        SetN64_UpdateFrameTiming(session);
    }
    g_sessionUpdateCount += 1;
}

/**
 * Leaves a timed screen on a button press or a timeout.
 *
 * @behavior On any pressed button, when a skip target is given, it fades to it and clears the press. Past the duration it fades to the timeout target.
 * @param session Game session.
 * @param duration Timeout in seconds.
 * @param eight Mode entered on timeout.
 * @param inputTargetMode Mode entered on a press, or -1 to ignore buttons.
 * @return 1 when a fade was started, otherwise 0.
 */
s32 SetN64_CheckTimedSessionTransition(GameSession *session, f32 duration, s32 eight, s32 inputTargetMode) {
    s32 *flag = (s32 *)&g_combinedControllerProfile.pressedButtons;

    if ((*flag != 0) && (inputTargetMode != -1)) {
        session->phase = 2;
        session->target = inputTargetMode;
        *flag = 0;
        return 1;
    }
    if ((duration * g_timedTransitionDurationScale) < session->transitionTime) {
        session->phase = 2;
        session->target = eight;
        return 1;
    }
    return 0;
}

/* SETN64_RESETPLAYERITEMS.CPP */









/**
 * Sets up one player and the scene for a cinema or credits track.
 *
 * @behavior Rebuilds the pools for one player, requests the track, selects the complement of its target id and loads both preview buffers.
 * @param sessionAddress Game session address.
 * @param selectionKey Track request key.
 */
void SetN64_ResetPlayerItems(s32 sessionAddress, s32 selectionKey) {
    GameSession *object = (void *)sessionAddress;
    Pools_ResetActorPools(object->players, 1);
    Player_InitializePlayerPool(object->menu, (void *)1, 0);
    Scene_SetSelection(&g_world, ~Track_RequestTrackByKey(selectionKey), 0);
    Scene_LoadPreviewBufferA(&g_world);
    Scene_LoadPreviewBufferB(&g_world);
}

/* SETN64_DRAWSESSIONWITHATTRACTTIMEOUT.CPP */


/**
 * Handles skipping and finishing of a cinema mode.
 *
 * @behavior START, ignored in modes 11 and 12, fades to the skip target. Otherwise, once the cinema is idle, it enters mode 20 toward the end target.
 * @param session Game session.
 * @param cancelTarget Mode entered when the cinema has ended.
 * @param target Mode entered on START, or -1 for no skip.
 */
void SetN64_HandleSessionTransitionInput(GameSession *session, s32 cancelTarget, s32 target) {
    s32 pending;
    s32 *flags;

    flags = (s32 *)&g_combinedControllerProfile.pressedButtons;
    pending = *flags & 0x1000;
    if ((unsigned)(session->mode - 11) < 2) {
        pending = 0;
    }
    if (pending != 0 && target != -1) {
        session->phase = 2;
        session->target = target;
        *flags = 0;
        return;
    }
    if (Cinema_IsSequenceIdle() != 0) {
        s32 mode = session->mode;

        session->phase = 1;
        session->timer = 0;
        session->mode = SESSION_MODE_TRANSITION;
        session->target = cancelTarget;
        session->previousMode = mode;
        if (Control_IsSnapshotActive() != 0) {
            session->timer = (1.0f);
        }
    }
}


/**
 * Draws a cinema session and ends the attract loop when due.
 *
 * @behavior With the attract timeout enabled and past its start time, the finish time returns to the intro and a held button opens the main menu, starting the frontend. It then draws the world, status bars and fade.
 * @param session Game session.
 */
void SetN64_DrawSessionWithAttractTimeout(void *session) {
    GameSession *state;
    f32 value;

    state = session;
    if (g_attractTimeoutEnabled == 1) {
        value = state->transitionTime;
        if (g_attractTimeoutBegin < value) {
            if (g_attractTimeoutFinish < value) {
                g_attractTimeoutEnabled = 0;

#if defined(VERSION_EU)
Tsmos_InitializeEuropeanFrontend
#else
InitFrontendMenus
#endif
();
                SmXlate_SwitchScreen(2);
                Frontend_RequestScreenMode(0);
                SetN64_BeginModeTransition(state, SESSION_MODE_INTRO);
                state->transitionTime = 0;
            } else if (g_combinedControllerProfile.buttons != 0) {
                g_attractTimeoutEnabled = 0;

#if defined(VERSION_EU)
Tsmos_InitializeEuropeanFrontend
#else
InitFrontendMenus
#endif
();
                SmXlate_SwitchScreen(2);
                SetN64_BeginModeTransition(state, SESSION_MODE_MAIN_MENU);
                state->transitionTime = 0;
            }
        }
    }
    Scene_UpdateAndDrawWorld(&state->world);
    Gsky_DrawPlayerListNoOp(state->players);
    OnScreen_DrawStatusBars(&state->hud);
    /* Only us-rev1 makes this call: us, eu, eu-x and de go straight on to SetN64_DrawSessionFade, two
       instructions shorter, as each cartridge's own bytes show. */
#ifdef VERSION_US_REV1
    Tengine_UpdateArtsendTexturePreview();
#endif
    SetN64_DrawSessionFade(state);
}


/**
 * Advances the game clock by the frame time.
 *
 * @behavior Unless paused it adds the frame time to the fifteenths and carries at most once into seconds, minutes and hours.
 * @param world Game session.
 */
void SetN64_AdvanceGameClock(GameSession *world) {
    f32 elapsedTicks;
    f32 elapsedSeconds;
    f32 elapsedMinutes;

    if (world->clockPaused == 0) {
        elapsedTicks = g_gameSettings.counters.m_GameTimeFifteenth + g_frameElapsedTime;
        g_gameSettings.counters.m_GameTimeFifteenth = elapsedTicks;
        if (g_gameClockTickRate <= elapsedTicks) {
            elapsedSeconds = g_gameSettings.counters.m_GameTimeSeconds + g_gameClockUnitIncrement;
            g_gameSettings.counters.m_GameTimeFifteenth = elapsedTicks - g_gameClockTickRate;
            g_gameSettings.counters.m_GameTimeSeconds = elapsedSeconds;
            if (g_gameClockSecondsPerMinute <= elapsedSeconds) {
                elapsedMinutes = g_gameSettings.counters.m_GameTimeMinutes + g_gameClockUnitIncrement;
                g_gameSettings.counters.m_GameTimeSeconds = elapsedSeconds - g_gameClockSecondsPerMinute;
                g_gameSettings.counters.m_GameTimeMinutes = elapsedMinutes;
                if (g_gameClockSecondsPerMinute <= elapsedMinutes) {
                    g_gameSettings.counters.m_GameTimeMinutes = elapsedMinutes - g_gameClockSecondsPerMinute;
                    g_gameSettings.counters.m_GameTimeHours = g_gameSettings.counters.m_GameTimeHours + g_gameClockUnitIncrement;
                }
            }
        }
    }
}


/**
 * Draws a round or menu session and applies its idle timeout.
 *
 * @behavior While counters.transitionActive is 1 and past the start time, the finish time returns to the intro and a held button opens the main menu, restarting the frontend. It then draws the world, status bars and fade.
 * @param session Game session.
 */
void SetN64_DrawSessionWithRoundTimeout(GameSession *session) {
    CGameStatus *counters = &g_gameSettings.counters;
    f32 time;
    if (counters->transitionActive == 1) {
        time = session->transitionTime;
        if (g_roundTimeoutBegin < time) {
            if (g_roundTimeoutFinish < time) {
                counters->transitionActive = 0;
                stopRoundPlatform();
                SmXlate_SwitchScreen(2);
                Frontend_RequestScreenMode(0);
                SetN64_BeginModeTransition(session, SESSION_MODE_INTRO);
                session->transitionTime = 0;
            } else if (g_combinedControllerProfile.buttons != 0) {
                counters->transitionActive = 0;
                stopRoundPlatform();
                SmXlate_SwitchScreen(2);
                SetN64_BeginModeTransition(session, SESSION_MODE_MAIN_MENU);
                session->transitionTime = 0;
            }
        }
    }
    Scene_UpdateAndDrawWorld(&session->world);
    Gsky_DrawPlayerListNoOp(session->players);
    OnScreen_DrawStatusBars(&session->hud);
#ifdef VERSION_US_REV1
    Tengine_UpdateArtsendTexturePreview();
#endif
    SetN64_DrawSessionFade(session);
}

/* SETN64_DRAWINTROBACKDROP.CPP */






/**
 * Empty hook after the opening cinema draw.
 *
 * @behavior Does nothing.
 * @param session Unused.
 */
void SetN64_OnOpeningCinemaDrawn(s32 session) {
}

/**
 * Initializes the frontend start mode.
 *
 * @behavior Resets the intro selection and pak flags, requests screen mode 0, sets the fade timer and switches to screen 29.
 * @param gameSession Game session.
 */
void SetN64_InitializeFrontendScreenState(GameSession *gameSession) {
    g_introSelectedItem = -1;
    g_introSelectionState = 0;
    Frontend_RequestScreenMode(0);
    g_frontendScreenInitialized = 1;
    g_pakRequestLatched = 1;
    g_pakStartButtonLatched = 1;
    g_pakScanActive = 0;
    gameSession->timer = g_introInitialFadeTimer;
    SmXlate_SwitchScreen(29);
}

/**
 * Updates the frontend start mode.
 *
 * @behavior Once g_pakRecheckRequested is set it fades to mode 1 and disables all controller paks.
 * @param session Game session.
 */
void SetN64_ExitSessionAndDisablePaks(void *session) {
    if (g_pakRecheckRequested != 0) {
        SetN64_SetTransitionTarget(session, 1);
        Control_DisableAllControllerPaks();
    }
}

/**
 * Draw handler of the frontend start mode.
 *
 * @behavior Calls SetN64_DrawSessionWithRoundTimeout.
 * @param session Game session.
 */
void SetN64_DrawRoundTimeoutSession(GameSession *session) {
    SetN64_DrawSessionWithRoundTimeout(session);
}

/**
 * Initializes the intro mode with an empty scene.
 *
 * @behavior Fades out the music, clears the round flags, sets three bytes of the menu data ahead of the counters, frees the player pools, loads level 0, gives the menu object one camera and turns off its monochrome flag and the texture effect.
 * @param owner Game session.
 */
void SetN64_ResetSceneForIntro(void *owner) {
    s8 *menuDataBase;
    ScreenMessageOwner *menuObjectBase;
    int memoryBytes;

    SoundElement_SetMusicPlaybackEnabled(0);
    memoryBytes = 1496;
    menuDataBase = ((s8 *)(&g_gameSettings.counters)) - memoryBytes;
    ((struct IntegerStateB0 *)((&g_gameSettings.counters)))->transitionActive = 0;
    ((struct IntegerStateB0 *)((&g_gameSettings.counters)))->first = 0;
    menuDataBase[178] = 1;
    menuDataBase[29] = 0;
    menuDataBase[30] = 1;
    SetN64_ResetSessionPlayerPools(owner, 0, 0);
    Scene_LoadLevelResources(&g_world, 0, 0);
    menuObjectBase = ((s8 *)(&g_gameSettings.counters)) - (offsetof(Shared_MenuData, game.counters) - offsetof(Shared_MenuData, object));
    Pools_ResetActorPools(menuObjectBase, 1);
    (menuObjectBase)->self.monochrome = 0;
    Textload_SetTextureEffect(0);
}

/**
 * Updates the intro mode.
 *
 * @behavior Times out after 12 seconds to mode 4, or mode 3 with more than 4 MiB while the expansion intro is enabled. Buttons skip only after the delay, once no exit is pending.
 * @param session Game session.
 */
void SetN64_AdvanceIntroForMemorySize(GameSession *session) {
    s32 eight;
    s32 callResult;
    u32 result;

    result = Defs_GetMemorySize();
    eight = 4;
    if ((result > 0x400000U) && (g_expansionMemoryIntroEnabled != 0)) {
        eight = 3;
    }
    if (session->transitionTime > g_introTransitionDelay) {
        g_introExitPending = 0;
    }
    if (g_introExitPending != 0) {
        callResult = SetN64_CheckTimedSessionTransition(session, 12.0f, eight, -1);
    } else {
        callResult = SetN64_CheckTimedSessionTransition(session, 12.0f, eight, eight);
    }
    if (callResult != 0) {
        g_introExitPending = 0;
    }
}

/**
 * Draws the intro image across the screen.
 *
 * @behavior Sets the frame colour image and draws image 904 scaled to the viewport when it has a size.
 */
void SetN64_DrawIntroBackdrop(void) {
    s32 width;
    s32 height;
    Gfx *cmd;

    width = 0;
    height = 0;
    gDPSetColorImage(g_displayListCursor++, G_IM_FMT_RGBA, G_IM_SIZ_16b, g_hudReferenceViewportWidth, (u32)g_currentRenderFrame->colorImage);
    OnScreen_GetImageDimensions(904, 0, &width, &height);
    if ((width != 0) && (height != 0)) {
        Onscrn_SetupSpriteMode(250);
        OnScreen_DrawSpriteResource(904, 0, 0, 0, (f32)g_hudReferenceViewportWidth / (f32)width, (f32)g_hudReferenceViewportHeight / (f32)height, 1);
    }
}

/**
 * Initializes the loading backdrop mode by freeing the player pools.
 *
 * @behavior Resets the session pools to zero players.
 * @param owner Game session.
 */
void SetN64_ClearSessionPlayerPools(void *owner) {
    SetN64_ResetSessionPlayerPools(owner, 0, 0);
}

/**
 * Updates the loading backdrop mode.
 *
 * @behavior After 4 seconds or a button it fades to mode 4 and disables the expansion intro.
 * @param value Game session.
 */
void SetN64_AdvanceLoadingToSplashImage(struct GameSession *value) {
    if (SetN64_CheckTimedSessionTransition(value, 4.0f, 4, 4) != 0) {
        g_expansionMemoryIntroEnabled = 0;
    }
}

/**
 * Empty initialize hook of the intro text mode.
 *
 * @behavior Does nothing.
 */
void SetN64_InitializeIntroText(void) {
}

/**
 * Updates the intro text mode.
 *
 * @behavior After 14 seconds or a button it fades to mode 5.
 * @param session Game session.
 */
void SetN64_AdvanceIntroTextToOpeningCinema(struct GameSession *session)
{
  s32 five;
  five = 5;
  SetN64_CheckTimedSessionTransition(session, 14.0f, five, five);
}

/* SETN64_DRAWCENTEREDINTROTEXT.CPP */

#if defined(VERSION_EU) || defined(VERSION_EU_X)
/* The EU builds pick the text for the current menu language. */
#define LINES_TEXT g_introTextLinesByLanguage[g_languageIndex]
#else
#define LINES_TEXT g_introTextLines
#endif
/**
 * Draws the intro text lines on a black screen.
 *
 * @behavior Draws the list, per language in EU builds, centered with a backdrop.
 * @param state Game session.
 */
void SetN64_DrawCenteredIntroText(void *state) {
    SetN64_DrawTextLines(state, 1, LINES_TEXT, g_hudReferenceViewportWidth / 2, 5, 10, 0.75f, 1.0f);
}

/* Keep this source unit's macros local to its body. */
#undef LINES_TEXT

/* SETN64_DRAWSPLASHIMAGE.CPP */








/**
 * Initializes the splash image mode.
 *
 * @behavior Clears the splash texture effect state and turns off the texture effect.
 */
void SetN64_ResetSplashImageEffects(void) {
    g_splashImageTextureEffectState = 0;
    Textload_SetTextureEffect(0U);
}

/**
 * Updates the splash image mode.
 *
 * @behavior After 12 seconds or a button it fades to the main menu (8).
 * @param session Game session.
 */
void SetN64_AdvanceSplashImageToMainMenu(struct GameSession *session) {
    s32 eight;
    eight = 8;
    SetN64_CheckTimedSessionTransition(session, 12.0f, eight, eight);
}

/**
 * Draws the splash image across the screen.
 *
 * @behavior Turns off the fog effect and draws image 905 scaled to the viewport when it has a size.
 */
void SetN64_DrawSplashImage(void) {
    s32 width;
    s32 height;
    Gfx *cmd;

    g_geometryFogEffectEnabled = 0;
    width = 0;
    height = 0;
    gDPSetColorImage(g_displayListCursor++, G_IM_FMT_RGBA, G_IM_SIZ_16b, g_hudReferenceViewportWidth, (u32)g_currentRenderFrame->colorImage);
    OnScreen_GetImageDimensions(905, 0, &width, &height);
    if ((width != 0) && (height != 0)) {
        Onscrn_SetupSpriteMode(250);
        OnScreen_DrawSpriteResource(905, 0, 0, 0, (f32)g_hudReferenceViewportWidth / (f32)width, (f32)g_hudReferenceViewportHeight / (f32)height, 1);
    }
}

/**
 * Initializes the opening cinema mode.
 *
 * @behavior Resets the transition viewport and sets up the scene for track 90.
 * @param sessionAddress Game session address.
 */
void SetN64_StartOpeningCinema(s32 sessionAddress) {
    Scene_ResetTransitionViewport();
    ((s32 (*)(s32, s32))SetN64_ResetPlayerItems)(sessionAddress, 90);
}

/**
 * Updates the opening cinema mode.
 *
 * @behavior Both START and the end of the cinema lead to mode 7.
 * @param session Game session address.
 */
void SetN64_HandleOpeningCinemaInput(s32 session) {
    SetN64_HandleSessionTransitionInput(session, 7, 7);
}

/**
 * Draws the opening cinema mode.
 *
 * @behavior Draws with the attract timeout, then calls the empty hook.
 * @param session Game session address.
 */
void SetN64_DrawOpeningCinema(s32 session) {
    SetN64_DrawSessionWithAttractTimeout(session);
    SetN64_OnOpeningCinemaDrawn(session);
}

/**
 * Empty initialize handler of unused session mode 6.
 *
 * @behavior Does nothing.
 */
void SetN64_InitializeUnusedModeAfterOpeningCinema(void) {
}

/**
 * Empty update handler of unused session mode 6.
 *
 * @behavior Does nothing.
 */
void SetN64_UpdateUnusedModeAfterOpeningCinema(void) {
}

/**
 * Empty draw handler of unused session mode 6.
 *
 * @behavior Does nothing.
 */
void SetN64_DrawUnusedModeAfterOpeningCinema(void) {
}

/**
 * Initializes the title screen mode.
 *
 * @behavior Requests music sequence 16.
 */
void SetN64_StartTitleMusic(void) {
    SoundElement_SetMusicPlaybackEnabled(16);
}

/**
 * Updates the title screen mode.
 *
 * @behavior A button fades to the main menu (8); after 20 seconds it fades to mode 9.
 * @param session Game session.
 */
void SetN64_HandleTitleScreenInput(struct GameSession *session) {
    SetN64_CheckTimedSessionTransition(session, 20.0f, 9, 8);
}

/**
 * Initializes the main menu mode.
 *
 * @behavior Frees the player pools, loads level 0, clears the idle timeout flag, switches to screen 24 and requests music 52.
 * @param owner Game session.
 */
void SetN64_InitializeMainMenuScene(void *owner) {
    SetN64_ResetSessionPlayerPools(owner, 0, 0);
    Scene_LoadLevelResources(&g_world, 0, 0);
    g_gameSettings.counters.transitionActive = 0;
    SmXlate_SwitchScreen(24);
    SoundElement_SetMusicPlaybackEnabled(52);
}

/**
 * Empty update handler of the main menu mode.
 *
 * @behavior Does nothing.
 */
void SetN64_UpdateMainMenu(void) {
}

/**
 * Draws the main menu mode.
 *
 * @behavior Calls SetN64_DrawSessionWithRoundTimeout.
 * @param session Game session.
 */
void SetN64_DrawMainMenu(GameSession *session) {
    SetN64_DrawSessionWithRoundTimeout(session);
}


                                                  /* size = 0x18 */

/**
 * Initializes the attract cinema mode.
 *
 * @behavior Counts the start, resets the transition viewport, sets the cinema field of view override to 0.5 and sets up track 111.
 * @param sessionAddress Game session address.
 */
void SetN64_StartAttractCinema(s32 sessionAddress) {
    g_attractCinemaStartCount += 1;
    Scene_ResetTransitionViewport();
    Cinema_SetResponse(0.5f);
    SetN64_ResetPlayerItems(sessionAddress, 111);
}

/**
 * Updates the attract cinema mode.
 *
 * @behavior START leads to the main menu (8) and the end of the cinema to mode 7.
 * @param session Game session address.
 */
void SetN64_HandleAttractCinemaInput(s32 session) {
    SetN64_HandleSessionTransitionInput(session, 7, 8);
}

/**
 * Draws the attract cinema mode.
 *
 * @behavior Calls SetN64_DrawSessionWithAttractTimeout.
 * @param session Game session.
 */
void SetN64_DrawAttractCinema(void *session) {
    SetN64_DrawSessionWithAttractTimeout(session);
}

/**
 * Initializes the pre-round cinema mode.
 *
 * @behavior Resets the transition viewport and sets up track 111.
 * @param sessionAddress Game session address.
 */
void SetN64_StartPreRoundCinema(s32 sessionAddress) {
    Scene_ResetTransitionViewport();
    ((s32 (*)(s32, s32))SetN64_ResetPlayerItems)(sessionAddress, 111);
}

/* SETN64_STARTROUND.CPP */



/**
 * Updates the pre-round cinema mode.
 *
 * @behavior Both START, ignored in mode 11, and the end of the cinema target mode 12.
 * @param session Game session address.
 */
void SetN64_HandlePreRoundCinemaInput(s32 session) {
    SetN64_HandleSessionTransitionInput(session, 12, 12);
}

/**
 * Draws the pre-round cinema mode.
 *
 * @behavior Calls SetN64_DrawSessionWithAttractTimeout.
 * @param session Game session.
 */
void SetN64_DrawPreRoundCinema(void *session) { SetN64_DrawSessionWithAttractTimeout(session); }

/**
 * Initializes the skippable pre-round cinema mode.
 *
 * @behavior Resets the transition viewport and sets up track 111.
 * @param sessionAddress Game session address.
 */
void SetN64_StartSkippablePreRoundCinema(s32 sessionAddress) {
    Scene_ResetTransitionViewport();
    ((s32 (*)(s32, s32))SetN64_ResetPlayerItems)(sessionAddress, 111);
}

/**
 * Updates the skippable pre-round cinema mode.
 *
 * @behavior START leads to the main menu (8) and the end of the cinema to the round (13).
 * @param session Game session address.
 */
void SetN64_HandleSkippablePreRoundCinemaInput(s32 session) {
    SetN64_HandleSessionTransitionInput(session, 13, 8);
}

/**
 * Draws the skippable pre-round cinema mode.
 *
 * @behavior Calls SetN64_DrawSessionWithAttractTimeout.
 * @param session Game session.
 */
void SetN64_DrawSkippablePreRoundCinema(void *session) { SetN64_DrawSessionWithAttractTimeout(session); }

/**
 * Initializes the level intro cinema mode.
 *
 * @behavior Resets the transition viewport and sets up the track keyed by the selector plus 601.
 * @param sessionAddress Game session address.
 */
void SetN64_StartLevelIntroCinema(int sessionAddress) {
    Scene_ResetTransitionViewport();
    SetN64_ResetPlayerItems(sessionAddress, ((GameSession *)sessionAddress)->selector + 601);
}

/**
 * Updates the level intro cinema mode.
 *
 * @behavior Both START, ignored in mode 12, and the end of the cinema target the round (13).
 * @param session Game session address.
 */
void SetN64_HandleLevelIntroCinemaInput(s32 session) {
    SetN64_HandleSessionTransitionInput(session, 13, 13);
}

/**
 * Draws the level intro cinema mode.
 *
 * @behavior Calls SetN64_DrawSessionWithAttractTimeout.
 * @param session Game session.
 */
void SetN64_DrawLevelIntroCinema(void *session) { SetN64_DrawSessionWithAttractTimeout(session); }

/**
 * Initializes the resume mode and drops straight into the round.
 *
 * @behavior Clears the first flag and loop count, commits input, sets up collision, resets three time scales to 1, selects the stored selector and switches to mode 13.
 * @param session Game session.
 */
void SetN64_ResumeSelectedSession(GameSession *session) {
    void *dst;
    s32 field;
    f32 f;

    g_gameSettings.counters.first = 0;
    g_gameLoopFrameCount = 0;
    SetN64_CommitSessionInputs(session);
    CCollision_Initialize();
#if defined(VERSION_US_REV1)
    TextLoad_ResetArtsendTextureState();
#endif
    dst = &g_world;
#if defined(VERSION_US_REV1)
    f = (1.0f);
#else
    f = (1.0f);
#endif
    field = session->selector;
#if defined(VERSION_US_REV1)
    g_roundStartClearedWord = 0;
#endif
    g_skyRotorSpinScale = f;
    g_roundTimerStep = f;
    g_particleSimulationTimeScale = f;
    Scene_SetSelection(dst, field, 0);
    session->mode = SESSION_MODE_ROUND;
    g_initialMatchStartPending = 0;
}

/**
 * Initializes a new round.
 *
 * @behavior Takes the selector from an active snapshot, sets the local game counters, rebuilds pools for the arena player count, restores the snapshot actors, sets up collision, resets the time scales and loads the preview and selection.
 * @param session Game session.
 */
void SetN64_StartRound(GameSession *session) {
    CGameStatus *counters;
    Shared_Game *game;

    g_gameLoopFrameCount = 0;
    SetN64_CommitSessionInputs(session);
    if (Control_IsSnapshotActive() != 0) {
        session->selector = Control_GetSnapshotActorId();
    }
    counters = &g_gameSettings.counters;
    counters->state = 0;
    counters->m_FragTagSelectionType = 3;
    game = &g_gameSettings;
    game->local = 1;
    game->maxPlayers = 8;
    SetN64_ResetSessionPlayerPools(session, session->arena, 0);
    if (Control_IsSnapshotActive() != 0) {
        Control_RestoreActorSnapshot();
    }
    CCollision_Initialize();
    resetRoundExtra();
    clearRoundExtra();
    g_skyRotorSpinScale = roundTimerConstant();
    g_roundTimerStep = roundTimerConstant();
    g_particleSimulationTimeScale = roundTimerConstant();
    Scene_InitPreview(&g_world, session->resource);
    Scene_SetSelection(&g_world, session->selector, 0);
}

#if !(defined(VERSION_US_REV1))
const float literals_SetN64_StartRound[1] = {
    1.0f,
};
#endif

/* SETN64_DRAWUNUSEDMODEAFTERRESUME.CPP */

/**
 * Empty update handler of the round and resume modes.
 *
 * @behavior Does nothing.
 */
void SetN64_UpdateActiveSession(void) {
}
#if defined(VERSION_US_REV1)
/**
 * Empty initialize handler of unused session mode 15.
 *
 * @behavior Does nothing.
 */
void SetN64_InitializeUnusedModeAfterResume(void) {
}
#endif
#if defined(VERSION_US_REV1)
/**
 * Empty update handler of unused session mode 15.
 *
 * @behavior Does nothing.
 */
void SetN64_UpdateUnusedModeAfterResume(void) {
}
#endif
#if defined(VERSION_US_REV1)
/**
 * Empty draw handler of unused session mode 15.
 *
 * @behavior Does nothing.
 */
void SetN64_DrawUnusedModeAfterResume(void) {
}
#endif

#if !(defined(VERSION_US_REV1))
/**
 * Empty initialize handler of unused session mode 15.
 *
 * @behavior Does nothing.
 */
void SetN64_InitializeUnusedModeAfterResume(void) {
}
#endif

#if !(defined(VERSION_US_REV1))
/**
 * Empty update handler of unused session mode 15.
 *
 * @behavior Does nothing.
 */
void SetN64_UpdateUnusedModeAfterResume(void) {
}
#endif

#if !(defined(VERSION_US_REV1))
/**
 * Empty draw handler of unused session mode 15.
 *
 * @behavior Does nothing.
 */
void SetN64_DrawUnusedModeAfterResume(void) {
}
#endif

/* SETN64_INITIALIZESKIPPABLECREDITSROLL.CPP */
















/**
 * Picks a spawn and returns to the resumed round after the credits.
 *
 * @behavior Falls back to 0 when no placed object has the key, stores the selector and fades to mode 14.
 * @param scene Game session.
 * @param spawnIndex Spawn key.
 */
void SetN64_SelectSpawnAfterCredits(GameSession *scene, s32 spawnIndex) {
    Shared_Placed spawn;
    s32 selectionValues;

    selectionValues = spawnIndex;
    if (Scene_FindPlacedObjectsByKey(&g_world, -1, selectionValues, &spawn, 1) == 0) {
        selectionValues = 0;
    }
    scene->phase = 2;
    scene->selector = selectionValues;
    scene->target = SESSION_MODE_RESUME_ROUND;
}

/**
 * Initializes the credits mode reached from the game.
 *
 * @behavior Resets the scroll to the bottom of the screen and the skip state, clears the return and spawn flags and sets up track 130.
 * @param sessionAddress Game session address.
 */
void SetN64_InitializeCreditsRoll(s32 sessionAddress) {
    g_creditsReturnToFrontend = 0;
    g_creditsCurrentLine = 0;
    g_creditsScrollPosition = (f32)(&g_hudReferenceViewportWidth)[1];
    g_creditsSkipRequested = 0;
    Playerai_GetFirstPlayer(&g_playerViewRenderContext);
    g_creditsSelectSpawnOnExit = 0;
    Scene_ResetTransitionViewport();
    SetN64_ResetPlayerItems(sessionAddress, 130);
}

/**
 * Updates the credits mode.
 *
 * @behavior With the frontend return flag it behaves as a skippable cinema to mode 1. Otherwise START arms the skip timer once.
 * @param session Game session address.
 */
void SetN64_HandleCreditsRollInput(s32 session) {
    s32 *p;

    if (g_creditsReturnToFrontend != 0) {
        SetN64_HandleSessionTransitionInput(session, 1, 1);
        return;
    }
    p = (s32 *)&g_combinedControllerProfile.pressedButtons;
    if ((*p & 0x1000) && (g_creditsSkipRequested == 0)) {
        g_creditsSkipRequested = 1;
        *p = 0;
        g_creditsLineTimer = g_creditsInitialLineTimer;
    }
}

/**
 * Draws the credits mode.
 *
 * @behavior Draws the cinema session and credit lines, then scrolls.
 * @param session Game session address.
 */
void SetN64_DrawCreditsRoll(s32 session) {
    SetN64_DrawSessionWithAttractTimeout((void *)session);
    SetN64_DrawCreditsLines(session);
    CCredits_UpdateScroll(session);
}

/**
 * Initializes the credits mode that returns to the frontend.
 *
 * @behavior Clears the local game flag, resets the scroll and skip state, sets up track 130 and sets the frontend return flag.
 * @param sessionAddress Game session address.
 */
void SetN64_InitializeSkippableCreditsRoll(s32 sessionAddress) {
    Shared_Game *game = &g_playerViewRenderContext.game;

    game->local = 0;
    g_creditsReturnToFrontend = 0;
    g_creditsCurrentLine = 0;
    g_creditsScrollPosition = (f32)(&g_hudReferenceViewportWidth)[1];
    g_creditsSkipRequested = 0;
    Playerai_GetFirstPlayer(&g_playerViewRenderContext);
    g_creditsSelectSpawnOnExit = 0;
    Scene_ResetTransitionViewport();
    SetN64_ResetPlayerItems(sessionAddress, 130);
    g_creditsReturnToFrontend = 1;
    g_creditsSelectSpawnOnExit = 0;
}

/**
 * Updates the skippable credits mode.
 *
 * @behavior With the return flag set, as after initialization, START or the end of the cinema leads to mode 1. Otherwise START arms a 15 unit skip timer.
 * @param session Game session address.
 */
void SetN64_HandleSkippableCreditsRollInput(s32 session) {
    if (g_creditsReturnToFrontend != 0) {
        SetN64_HandleSessionTransitionInput(session, 1, 1);
        return;
    }
    if ((g_creditsControllerButtons & 0x1000) && (g_creditsSkipRequested == 0)) {
        g_creditsSkipRequested = 1;
        g_creditsControllerButtons = 0;
        g_creditsLineTimer = (15.0f);
    }
}

/**
 * Draws the skippable credits mode.
 *
 * @behavior Draws the cinema session and credit lines, then scrolls.
 * @param session Game session address.
 */
void SetN64_DrawSkippableCreditsRoll(s32 session) {
    SetN64_DrawSessionWithAttractTimeout((void *)session);
    SetN64_DrawCreditsLines(session);
    CCredits_UpdateScroll(session);
}


/* SETN64_CONFIGUREVIDEOANDENTERMODEUS.CPP */

/**
 * Empty initialize handler of the transition mode.
 *
 * @behavior Does nothing.
 */
void SetN64_InitializeTransitionMode(void) {
}

#if defined(VERSION_US)
/* View of the screen state that names only the words this step touches. */
typedef struct ScreenModeState {
    u8 unusedBeforeModeWords[0x26DB0];
    s32 modeResetPending;
    u8 unusedBeforeActiveMode[4];
    s32 activeMode;
    s32 requestedMode;
    u8 unusedBeforeVideoModeFlag[0x26DD0 - 0x26DC0];
    s32 videoModeChangeRequested;
} ScreenModeState;
/**
 * Updates the transition mode in the US build.
 *
 * @behavior Applies a requested video mode change. Otherwise, after two counted frames, it makes the requested mode active, ends the cinema, stops audio and rumble and runs the mode initialize handler.
 * @param state View of the game session.
 */
void SetN64_ConfigureVideoAndEnterModeUs(ScreenModeState *state) {
    void (*handler)(ScreenModeState *);
    s32 mode;
    if (state->videoModeChangeRequested != 0) {
        char *label = g_videoModeDefaultLabel;
        if (g_frontendCurrentVideoModeIndex == 0) {
            label = g_videoModeLabels;
        }
        osViSetMode(label);
        osViSetYScale(1.0f);
        osViSetSpecialFeatures(2);
    }
    if (g_gameModeTransitionFrames == 2 && state->videoModeChangeRequested == 0) {
        mode = state->requestedMode;
        state->modeResetPending = 0;
        state->activeMode = mode;
        Cinema_EndSequence();
        SoundElement_StopAudioExceptKey(-1);
        Control_SetControllerMode(0);
        handler = (void (*)(ScreenModeState *))g_screenModeHandlers[state->activeMode].initialize;
        if (handler != 0) {
            handler(state);
        }
    }
}
#endif

#if !(defined(VERSION_US))

/**
 * Updates the transition mode outside the US build.
 *
 * @behavior After two counted frames and unless blocked, it enters the target mode, ends the cinema, stops audio and rumble and runs the mode initialize handler.
 * @param gameSession Game session.
 */
void SetN64_EnterPendingSessionMode(void *gameSession) {
    void (*callback)(void *gameSession);
    s32 index;

    if ((g_gameModeTransitionFrames == 2) &&
        (((struct GameSession *)gameSession)->transitionBlocked == 0)) {
        index = ((struct GameSession *)gameSession)->target;
        ((struct GameSession *)gameSession)->transitionTime = 0;
        ((struct GameSession *)gameSession)->mode = index;
        Cinema_EndSequence();
        SoundElement_StopAudioExceptKey(-1);
        Control_SetControllerMode(0);
        callback = g_sessionInitializeHandlers[((struct GameSession *)gameSession)->mode].callback;
        if (callback != 0) {
            callback(gameSession);
        }
    }
}
#endif

/**
 * Empty draw handler of the transition mode.
 *
 * @behavior Does nothing.
 */
void SetN64_DrawTransitionMode(void) {
}
#if defined(VERSION_DE) || defined(VERSION_EU) || defined(VERSION_EU_X) || defined(VERSION_US_REV1)
/**
 * Empty initialize handler of unused session mode 18.
 *
 * @behavior Does nothing.
 */
void SetN64_InitializeUnusedModeAfterCredits(void) {
}
#endif
#if defined(VERSION_DE) || defined(VERSION_EU) || defined(VERSION_EU_X) || defined(VERSION_US_REV1)
/**
 * Empty update handler of unused session mode 18.
 *
 * @behavior Does nothing.
 */
void SetN64_UpdateUnusedModeAfterCredits(void) {
}
#endif
#if defined(VERSION_DE) || defined(VERSION_EU) || defined(VERSION_EU_X) || defined(VERSION_US_REV1)
/**
 * Empty draw handler of unused session mode 18.
 *
 * @behavior Does nothing.
 */
void SetN64_DrawUnusedModeAfterCredits(void) {
}
#endif
#if defined(VERSION_DE) || defined(VERSION_EU) || defined(VERSION_EU_X) || defined(VERSION_US_REV1)
/**
 * Empty initialize handler of unused session mode 19.
 *
 * @behavior Does nothing.
 */
void SetN64_InitializeUnusedModeBeforeTransition(void) {
}
#endif
#if defined(VERSION_DE) || defined(VERSION_EU) || defined(VERSION_EU_X) || defined(VERSION_US_REV1)
/**
 * Empty update handler of unused session mode 19.
 *
 * @behavior Does nothing.
 */
void SetN64_UpdateUnusedModeBeforeTransition(void) {
}
#endif
#if defined(VERSION_DE) || defined(VERSION_EU) || defined(VERSION_EU_X) || defined(VERSION_US_REV1)
/**
 * Empty draw handler of unused session mode 19.
 *
 * @behavior Does nothing.
 */
void SetN64_DrawUnusedModeBeforeTransition(void) {
}
#endif

#if defined(VERSION_US)
/**
 * Empty hook with no work to do in this build.
 *
 * @behavior Does nothing.
 */
void SetN64_EmptyVideoModeHookUs(void) {
}

/**
 * Empty hook with no work to do in this build.
 *
 * @behavior Does nothing.
 */
void SetN64_EmptyVideoModeHookSecondUs(void) {
}
#endif

/* SIMPPOOL.CPP */



#if defined(VERSION_DE)

/**
 * Tells whether the paused final sequence should lead to the credits (DE).
 *
 * @behavior While no team wheel node is live and request 120 is in its window, an unpaused clock opens the prompt once and refreshes the camera. It then reports the playback pause state when a prompt or round flag is set.
 * @param request Game session.
 * @return 1 when playback is paused under those conditions, otherwise 0.
 */
s32 Simppool_CheckSequencePromptRequest(struct GameSession *request) {
    s32 unusedInteger1;
    CGameStatus *prompt;

    if ((Menu_CountLiveNodes(&g_matchEndingTeamWheelClose) == 0) && (Cinema_IsSequenceInWindow() != 0)) {
        if (Cinema_GetSequenceRequest() == 120) {
            prompt = (CGameStatus *)((char *)&g_matchEndingTeamWheelClose + 0x1284);
            if (prompt->first == 0) {
                if (request->clockPaused == 0) {
                    prompt->first = 1;
                    Track_RequestCameraRefresh();
                }
                goto block_6;
            }
            goto block_7;
        }
    }
block_6:
    if (g_gameSettings.counters.first != 0) {
block_7:
        if (Cinema_GetPlaybackPauseState() != 0) return 1;
    }
    return 0;
}
#endif

struct Context;

#if defined(VERSION_DE)
/**
 * Stops all rumble and resets player controllers (DE).
 *
 * @behavior Frees the rumble nodes and resets the controller state of each player.
 */
void Simppool_ResetEffectsAndControllers(void) {
    Rumble_FreeAllPoolNodes(&g_controllerRumblePool);
    Playerai_ResetPlayerControllers(&g_playerViewRenderContext);
}
#endif

/* SETN64_SETUPLOADINGBACKDROP.CPP */

#if defined(VERSION_EU)


/**
 * Draws the loading backdrop with its spinning model.
 *
 * @behavior Turns off the fog effect and model fill. When model 3600 exists it sets up the view, yaws the model by the transition time, draws it and draws the backdrop text of this build.
 * @param state Game session.
 */
void SetN64_SetupLoadingBackdrop(GameSession *state) {
    s32 handle, h2;
    u8 matrix[64];

    g_geometryFogEffectEnabled = 0;
    handle = Scene_FindModelIdIndex(&g_world, 3600);
    g_menuModelFillEnabled = 0;
    g_menuModelFillColor[0] = g_backdropModelFillValue;
    g_menuModelFillColor[1] = g_backdropModelFillValue;
    g_menuModelFillColor[2] = g_backdropModelFillValue;
    g_menuModelFillColor[3] = g_backdropModelFillValue;
    if (handle != -1) {
        Camera_SetupViewportAndFog(&g_fallbackScreenMessageEmitter);
        Graphu64_BuildTranslationMatrix(matrix, 0.0f, -100.0f, -500.0f);
        YawMatrixLocal(matrix, state->transitionTime * g_backdropYawRate);
        SwapMatrixUpForward(matrix);
        Graphu64_ConvertMatrixToFixed(matrix, VIEW_MATRICES + g_lightingBufferIndex * 64);
        h2 = Scene_GetIndexedModelResource(&g_world, handle);
        Geometry_BeginModelBatch();
        Geometry_QueueDirectModel(h2, VIEW_MATRICES + g_lightingBufferIndex * 64, &g_defaultParticleLighting, 0, -1);
        Geometry_FlushModelBatch();
        SetN64_DrawTextLines(state, 0, (void *)g_backdropTextLinesByLanguage[g_languageIndex], g_hudReferenceViewportWidth / 2, 190, 10, g_backdropTextScalePair, (&g_backdropTextScalePair)[1]);
    }
}
#endif

/* CCREDITS_UPDATESCROLLEU.CPP */

#if defined(VERSION_EU) || defined(VERSION_EU_X)


/**
 * Scrolls the credits by one frame in the EU builds.
 *
 * @behavior While a skip is pending it counts down the timer, then selects the spawn after credits or fades to mode 1 and marks the credits seen. Otherwise it raises the scroll, steps to the next line of the current language and requests the skip at the end.
 * @param object Game session.
 */
void CCredits_UpdateScroll(void *object) {
    f32 time;
    f32 height;
    s32 line;
    if (g_creditsSkipRequested != 0) {
        time = g_creditsLineTimer - g_frameElapsedTime;
        g_creditsLineTimer = time;
        if (time <= 0.0f) {
            Playerai_GetFirstPlayer(&g_playerViewRenderContext);
            if (g_creditsSelectSpawnOnExit != 0) {
                if (g_creditsReturnToFrontend == 0) {
                    SetN64_SelectSpawnAfterCredits(object, 1999);
                    return;
                }
                goto advance;
            }
            if (g_creditsReturnToFrontend != 0) {
advance:
                SetN64_SetTransitionTarget(object, 1);
                g_gameSettings.counters.m_bCreditsSeenOnce = 1;
            }
        }
    } else {
        if (g_hudReferenceViewportHeight >= 223) {
            g_creditsScrollPosition -= g_creditsNormalScrollStep;
        } else {
            g_creditsScrollPosition -= g_creditsFastScrollStep;
        }
        height = (f32)g_hudReferenceViewportHeight * g_creditsViewportHeightScale;
        if (g_creditsScrollPosition <= -height) {
            line = g_creditsCurrentLine + 1;
            g_creditsCurrentLine = line;
            g_creditsScrollPosition += height;
            if (g_creditsLocalizedLines[g_languageIndex][line] == 0) {
                g_creditsSkipRequested = 1;
                g_creditsLineTimer = g_creditsNextLineDelayEu;
            }
        }
    }
}
#endif

/* SETN64_EMPTYSESSIONHOOKEUX.CPP */

#if defined(VERSION_EU_X)
/**
 * Empty hook with no work to do in this build.
 *
 * @behavior Does nothing.
 */
void SetN64_EmptySessionHookEuX(void) {
}

/**
 * Empty hook with no work to do in this build.
 *
 * @behavior Does nothing.
 */
void SetN64_EmptySessionHookSecondEuX(void) {
}
#endif

/* SETN64_SETUPLOADINGBACKDROP.CPP */

#if defined(VERSION_EU_X)


/**
 * Draws the loading backdrop with its spinning model.
 *
 * @behavior Turns off the fog effect and model fill. When model 3600 exists it sets up the view, yaws the model by the transition time, draws it and draws the backdrop text of this build.
 * @param state Game session.
 */
void SetN64_SetupLoadingBackdrop(GameSession *state) {
    s32 handle, h2;
    u8 matrix[64];

    g_geometryFogEffectEnabled = 0;
    handle = Scene_FindModelIdIndex(&g_world, 3600);
    g_menuModelFillEnabled = 0;
    g_menuModelFillColor[0] = g_backdropModelFillValue;
    g_menuModelFillColor[1] = g_backdropModelFillValue;
    g_menuModelFillColor[2] = g_backdropModelFillValue;
    g_menuModelFillColor[3] = g_backdropModelFillValue;
    if (handle != -1) {
        Camera_SetupViewportAndFog(&g_fallbackScreenMessageEmitter);
        Graphu64_BuildTranslationMatrix(matrix, 0.0f, -100.0f, -500.0f);
        YawMatrixLocal(matrix, state->transitionTime * g_backdropYawRate);
        SwapMatrixUpForward(matrix);
        Graphu64_ConvertMatrixToFixed(matrix, VIEW_MATRICES + g_lightingBufferIndex * 64);
        h2 = Scene_GetIndexedModelResource(&g_world, handle);
        Geometry_BeginModelBatch();
        Geometry_QueueDirectModel(h2, VIEW_MATRICES + g_lightingBufferIndex * 64, &g_defaultParticleLighting, 0, -1);
        Geometry_FlushModelBatch();
        SetN64_DrawTextLines(state, 0, (void *)g_backdropTextLinesByLanguage[g_languageIndex], g_hudReferenceViewportWidth / 2, 190, 10, g_backdropTextScalePair, (&g_backdropTextScalePair)[1]);
    }
}
#endif

/* SETN64_DRAWFULLSCREENBACKDROP_DATA.CPP */

#if defined(VERSION_EU) || defined(VERSION_EU_X) || defined(VERSION_DE) || defined(VERSION_US) || defined(VERSION_US_REV1)

#endif

#if defined(VERSION_US)
/**
 * Empty hook with no work to do in this build.
 *
 * @behavior Does nothing.
 */
void SetN64_EmptyBackdropHookUs(void) {
}
#endif

/* SETN64_SETUPLOADINGBACKDROP.CPP */

#if defined(VERSION_US)


/**
 * Draws the loading backdrop with its spinning model.
 *
 * @behavior Turns off the fog effect and model fill. When model 3600 exists it sets up the view, yaws the model by the transition time, draws it and draws the backdrop text of this build.
 * @param state Game session.
 */
void SetN64_SetupLoadingBackdrop(GameSession *state) {
    s32 handle, h2;
    u8 matrix[0x40];

    g_geometryFogEffectEnabled = 0;
    handle = Scene_FindModelIdIndex(&g_world, 0xE10);
    g_menuModelFillEnabled = 0;
    g_menuModelFillColor[0] = g_backdropModelFillValue;
    g_menuModelFillColor[1] = g_backdropModelFillValue;
    g_menuModelFillColor[2] = g_backdropModelFillValue;
    g_menuModelFillColor[3] = g_backdropModelFillValue;
    if (handle != -1) {
        Camera_SetupViewportAndFog(&g_fallbackScreenMessageEmitter);
        Graphu64_BuildTranslationMatrix(matrix, 0.0f, -100.0f, -500.0f);
        YawMatrixLocal(matrix, state->transitionTime * g_backdropYawRate);
        SwapMatrixUpForward(matrix);
        Graphu64_ConvertMatrixToFixed(matrix, VIEW_MATRICES + g_lightingBufferIndex * 64);
        h2 = Scene_GetIndexedModelResource(&g_world, handle);
        Geometry_BeginModelBatch();
        Geometry_QueueDirectModel(h2, VIEW_MATRICES + g_lightingBufferIndex * 64, &g_defaultParticleLighting, 0, -1);
        Geometry_FlushModelBatch();
        SetN64_DrawTextLines(state, 0, (void *)g_backdropTextLinesUs, g_hudReferenceViewportWidth / 2, 0xBE, 0xA, g_backdropTextScalePair, (&g_backdropTextScalePair)[1]);
    }
}
#endif

/* SETN64_SETUPLOADINGBACKDROP.CPP */

#if defined(VERSION_US_REV1)


/**
 * Draws the loading backdrop with its spinning model.
 *
 * @behavior Turns off the fog effect and model fill. When model 3600 exists it sets up the view, yaws the model by the transition time, draws it and draws the backdrop text of this build.
 * @param state Game session.
 */
void SetN64_SetupLoadingBackdrop(GameSession *state) {
    s32 handle, h2;
    u8 matrix[64];

    g_geometryFogEffectEnabled = 0;
    handle = Scene_FindModelIdIndex(&g_world, 3600);
    g_menuModelFillEnabled = 0;
    g_menuModelFillColor[0] = g_backdropModelFillValue;
    g_menuModelFillColor[1] = g_backdropModelFillValue;
    g_menuModelFillColor[2] = g_backdropModelFillValue;
    g_menuModelFillColor[3] = g_backdropModelFillValue;
    if (handle != -1) {
        Camera_SetupViewportAndFog(&g_fallbackScreenMessageEmitter);
        Graphu64_BuildTranslationMatrix(matrix, 0.0f, -100.0f, -500.0f);
        YawMatrixLocal(matrix, state->transitionTime * g_backdropYawRate);
        SwapMatrixUpForward(matrix);
        Graphu64_ConvertMatrixToFixed(matrix, VIEW_MATRICES + g_lightingBufferIndex * 64);
        h2 = Scene_GetIndexedModelResource(&g_world, handle);
        Geometry_BeginModelBatch();
        Geometry_QueueDirectModel(h2, VIEW_MATRICES + g_lightingBufferIndex * 64, &g_defaultParticleLighting, 0, -1);
        Geometry_FlushModelBatch();
        SetN64_DrawTextLines(state, 0, (void *)*(u32 *)g_backdropTextLines, g_hudReferenceViewportWidth / 2, 190, 10, g_backdropTextScalePair, (&g_backdropTextScalePair)[1]);
    }
}
#endif

/* EFFECT.CPP */


/* OVLGAME_INITIALIZERENDERDIRECTION_DATA.CPP */

#if !(defined(VERSION_US_REV1))
#if defined(VERSION_DE)
const float g_ovlgameInitializeRenderDirection[1] = {
    -0.667424f,
};
#endif
#if defined(VERSION_EU) || defined(VERSION_EU_X) || defined(VERSION_US)
const float g_ovlgameInitializeRenderDirection[3] = {
    -0.667424f, 0.953462f, -0.572078f,
};
#endif
#endif



#if defined(VERSION_DE)

#endif


#if defined(VERSION_US_REV1)
const float g_ovlgameInitializeRenderDirection[3] = {
    -0.667424f, 0.953462f, -0.572078f,
};
#endif

/* CCREDITS_UPDATESCROLL_DATA.CPP */



/* SETN64_UPDATEFADETRANSITION_DATA.CPP */

#if !(defined(VERSION_US_REV1))
#if defined(VERSION_DE)
const char g_buildDateTimeText[21] =
    "Oct 19 1999\00010:19:36\000";
#endif
#if defined(VERSION_EU)
const char g_buildDateTimeText[21] =
    "Oct 13 1999\00015:24:28\000";
#endif
#if defined(VERSION_EU_X)
const char g_buildDateTimeText[21] =
    "Oct 15 1999\00010:56:04\000";
#endif
#if defined(VERSION_US)
const char g_buildDateTimeText[21] =
    "Oct  8 1999\00015:39:01\000";
#endif
#endif

/* SETN64_UPDATEFRAMETIMING_DATA.CPP */



#if defined(VERSION_DE)

#endif

/* SETN64_BEGINMODETRANSITION_DATA.CPP */



/* SETN64_CHECKTIMEDSESSIONTRANSITION_DATA.CPP */



/* SETN64_DRAWSESSIONWITHATTRACTTIMEOUT_DATA.CPP */



/* SETN64_INITIALIZEFRONTENDSCREENSTATE_DATA.CPP */



/* SETN64_ADVANCEINTROFORMEMORYSIZE_DATA.CPP */



/* SETN64_HANDLECREDITSROLLINPUT_DATA.CPP */



/* SCHED_HANDLERETRACE_DATA.CPP */
#if defined(VERSION_DE) || defined(VERSION_EU) || defined(VERSION_EU_X) || defined(VERSION_US_REV1)

s32 g_schedHandleretraceWords[6] = {
    0, 0, 0, 20, 0, 0,
};
#endif

/* PARTICLE_DRAWRENDERLIST_DATA.CPP */
#if defined(VERSION_DE) || defined(VERSION_EU) || defined(VERSION_EU_X) || defined(VERSION_US_REV1)


unsigned char g_particleRenderFramePrefixByte[1] = {
    0x00,
};
#endif
#if defined(VERSION_DE) || defined(VERSION_EU) || defined(VERSION_EU_X) || defined(VERSION_US_REV1)

s32 g_particleRenderFrameState[3] = {
    0, 0, 0,
};
#endif

/* SCENE_FINDTRACKEDACTORS.CPP */

/* SCENE_14.CPP */

struct EffectSlotPool; struct Shared_World;


#if defined(VERSION_DE) || defined(VERSION_EU) || defined(VERSION_EU_X) || defined(VERSION_US)
#if defined(VERSION_DE) || defined(VERSION_EU) || defined(VERSION_EU_X)

float g_trackedActorScaleTriple[3] = {
    1.0f, 1.0f, 1.0f,
};
#endif
#endif

/* SCHED_HANDLERSPCOMPLETION_DATA.CPP */



#if !(defined(VERSION_US) || defined(VERSION_US_REV1))
#if defined(VERSION_DE)


EngineSessionHandlers g_schedHandleRspCompletionSessionHandlers[21] = {
    { (EngineSessionCallback)((u32)SetN64_InitializeFrontendScreenState - 0x80000000u), (EngineSessionCallback)((u32)SetN64_ExitSessionAndDisablePaks - 0x80000000u), (EngineSessionCallback)((u32)SetN64_DrawRoundTimeoutSession - 0x80000000u) }, { (EngineSessionCallback)((u32)SetN64_ResetSceneForIntro - 0x80000000u), (EngineSessionCallback)((u32)SetN64_AdvanceIntroForMemorySize - 0x80000000u), (EngineSessionCallback)((u32)SetN64_DrawIntroBackdrop - 0x80000000u) }, { (EngineSessionCallback)((u32)SetN64_InitializeIntroText - 0x80000000u), (EngineSessionCallback)((u32)SetN64_AdvanceIntroTextToOpeningCinema - 0x80000000u), (EngineSessionCallback)((u32)SetN64_DrawCenteredIntroText - 0x80000000u) }, { (EngineSessionCallback)((u32)SetN64_ClearSessionPlayerPools - 0x80000000u), (EngineSessionCallback)((u32)SetN64_AdvanceLoadingToSplashImage - 0x80000000u), (EngineSessionCallback)((u32)SetN64_SetupLoadingBackdrop - 0x80000000u) }, { (EngineSessionCallback)((u32)SetN64_ResetSplashImageEffects - 0x80000000u), (EngineSessionCallback)((u32)SetN64_AdvanceSplashImageToMainMenu - 0x80000000u), (EngineSessionCallback)((u32)SetN64_DrawSplashImage - 0x80000000u) }, { (EngineSessionCallback)((u32)SetN64_StartOpeningCinema - 0x80000000u), (EngineSessionCallback)((u32)SetN64_HandleOpeningCinemaInput - 0x80000000u), (EngineSessionCallback)((u32)SetN64_DrawOpeningCinema - 0x80000000u) },
    { (EngineSessionCallback)((u32)SetN64_InitializeUnusedModeAfterOpeningCinema - 0x80000000u), (EngineSessionCallback)((u32)SetN64_UpdateUnusedModeAfterOpeningCinema - 0x80000000u), (EngineSessionCallback)((u32)SetN64_DrawUnusedModeAfterOpeningCinema - 0x80000000u) }, { (EngineSessionCallback)((u32)SetN64_StartTitleMusic - 0x80000000u), (EngineSessionCallback)((u32)SetN64_HandleTitleScreenInput - 0x80000000u), (EngineSessionCallback)((u32)SetN64_DrawFullscreenBackdrop - 0x80000000u) }, { (EngineSessionCallback)((u32)SetN64_InitializeMainMenuScene - 0x80000000u), (EngineSessionCallback)((u32)SetN64_UpdateMainMenu - 0x80000000u), (EngineSessionCallback)((u32)SetN64_DrawMainMenu - 0x80000000u) }, { (EngineSessionCallback)((u32)SetN64_StartAttractCinema - 0x80000000u), (EngineSessionCallback)((u32)SetN64_HandleAttractCinemaInput - 0x80000000u), (EngineSessionCallback)((u32)SetN64_DrawAttractCinema - 0x80000000u) }, { (EngineSessionCallback)((u32)SetN64_StartSkippablePreRoundCinema - 0x80000000u), (EngineSessionCallback)((u32)SetN64_HandleSkippablePreRoundCinemaInput - 0x80000000u), (EngineSessionCallback)((u32)SetN64_DrawSkippablePreRoundCinema - 0x80000000u) }, { (EngineSessionCallback)((u32)SetN64_StartPreRoundCinema - 0x80000000u), (EngineSessionCallback)((u32)SetN64_HandlePreRoundCinemaInput - 0x80000000u), (EngineSessionCallback)((u32)SetN64_DrawPreRoundCinema - 0x80000000u) },
    { (EngineSessionCallback)((u32)SetN64_StartLevelIntroCinema - 0x80000000u), (EngineSessionCallback)((u32)SetN64_HandleLevelIntroCinemaInput - 0x80000000u), (EngineSessionCallback)((u32)SetN64_DrawLevelIntroCinema - 0x80000000u) }, { (EngineSessionCallback)((u32)SetN64_StartRound - 0x80000000u), (EngineSessionCallback)((u32)SetN64_UpdateActiveSession - 0x80000000u), (EngineSessionCallback)((u32)SetN64_DrawSessionWithRoundTimeout - 0x80000000u) }, { (EngineSessionCallback)((u32)SetN64_ResumeSelectedSession - 0x80000000u), (EngineSessionCallback)((u32)SetN64_UpdateActiveSession - 0x80000000u), (EngineSessionCallback)((u32)SetN64_DrawSessionWithRoundTimeout - 0x80000000u) }, { (EngineSessionCallback)((u32)SetN64_InitializeUnusedModeAfterResume - 0x80000000u), (EngineSessionCallback)((u32)SetN64_UpdateUnusedModeAfterResume - 0x80000000u), (EngineSessionCallback)((u32)SetN64_DrawUnusedModeAfterResume - 0x80000000u) }, { (EngineSessionCallback)((u32)SetN64_InitializeCreditsRoll - 0x80000000u), (EngineSessionCallback)((u32)SetN64_HandleCreditsRollInput - 0x80000000u), (EngineSessionCallback)((u32)SetN64_DrawCreditsRoll - 0x80000000u) }, { (EngineSessionCallback)((u32)SetN64_InitializeSkippableCreditsRoll - 0x80000000u), (EngineSessionCallback)((u32)SetN64_HandleSkippableCreditsRollInput - 0x80000000u), (EngineSessionCallback)((u32)SetN64_DrawSkippableCreditsRoll - 0x80000000u) },
    { (EngineSessionCallback)((u32)SetN64_InitializeUnusedModeAfterCredits - 0x80000000u), (EngineSessionCallback)((u32)SetN64_UpdateUnusedModeAfterCredits - 0x80000000u), (EngineSessionCallback)((u32)SetN64_DrawUnusedModeAfterCredits - 0x80000000u) }, { (EngineSessionCallback)((u32)SetN64_InitializeUnusedModeBeforeTransition - 0x80000000u), (EngineSessionCallback)((u32)SetN64_UpdateUnusedModeBeforeTransition - 0x80000000u), (EngineSessionCallback)((u32)SetN64_DrawUnusedModeBeforeTransition - 0x80000000u) }, { (EngineSessionCallback)((u32)SetN64_InitializeTransitionMode - 0x80000000u), (EngineSessionCallback)((u32)SetN64_EnterPendingSessionMode - 0x80000000u), (EngineSessionCallback)((u32)SetN64_DrawTransitionMode - 0x80000000u) },
};
#endif
#if defined(VERSION_EU)

EngineSessionHandlers g_schedHandleRspCompletionSessionHandlers[21] = {
    { (EngineSessionCallback)((u32)SetN64_InitializeFrontendScreenState - 0x80000000u), (EngineSessionCallback)((u32)SetN64_ExitSessionAndDisablePaks - 0x80000000u), (EngineSessionCallback)((u32)SetN64_DrawRoundTimeoutSession - 0x80000000u) }, { (EngineSessionCallback)((u32)SetN64_ResetSceneForIntro - 0x80000000u), (EngineSessionCallback)((u32)SetN64_AdvanceIntroForMemorySize - 0x80000000u), (EngineSessionCallback)((u32)SetN64_DrawIntroBackdrop - 0x80000000u) }, { (EngineSessionCallback)((u32)SetN64_InitializeIntroText - 0x80000000u), (EngineSessionCallback)((u32)SetN64_AdvanceIntroTextToOpeningCinema - 0x80000000u), (EngineSessionCallback)((u32)SetN64_DrawCenteredIntroText - 0x80000000u) }, { (EngineSessionCallback)((u32)SetN64_ClearSessionPlayerPools - 0x80000000u), (EngineSessionCallback)((u32)SetN64_AdvanceLoadingToSplashImage - 0x80000000u), (EngineSessionCallback)((u32)SetN64_SetupLoadingBackdrop - 0x80000000u) }, { (EngineSessionCallback)((u32)SetN64_ResetSplashImageEffects - 0x80000000u), (EngineSessionCallback)((u32)SetN64_AdvanceSplashImageToMainMenu - 0x80000000u), (EngineSessionCallback)((u32)SetN64_DrawSplashImage - 0x80000000u) }, { (EngineSessionCallback)((u32)SetN64_StartOpeningCinema - 0x80000000u), (EngineSessionCallback)((u32)SetN64_HandleOpeningCinemaInput - 0x80000000u), (EngineSessionCallback)((u32)SetN64_DrawOpeningCinema - 0x80000000u) },
    { (EngineSessionCallback)((u32)SetN64_InitializeUnusedModeAfterOpeningCinema - 0x80000000u), (EngineSessionCallback)((u32)SetN64_UpdateUnusedModeAfterOpeningCinema - 0x80000000u), (EngineSessionCallback)((u32)SetN64_DrawUnusedModeAfterOpeningCinema - 0x80000000u) }, { (EngineSessionCallback)((u32)SetN64_StartTitleMusic - 0x80000000u), (EngineSessionCallback)((u32)SetN64_HandleTitleScreenInput - 0x80000000u), (EngineSessionCallback)((u32)SetN64_DrawFullscreenBackdrop - 0x80000000u) }, { (EngineSessionCallback)((u32)SetN64_InitializeMainMenuScene - 0x80000000u), (EngineSessionCallback)((u32)SetN64_UpdateMainMenu - 0x80000000u), (EngineSessionCallback)((u32)SetN64_DrawMainMenu - 0x80000000u) }, { (EngineSessionCallback)((u32)SetN64_StartAttractCinema - 0x80000000u), (EngineSessionCallback)((u32)SetN64_HandleAttractCinemaInput - 0x80000000u), (EngineSessionCallback)((u32)SetN64_DrawAttractCinema - 0x80000000u) }, { (EngineSessionCallback)((u32)SetN64_StartSkippablePreRoundCinema - 0x80000000u), (EngineSessionCallback)((u32)SetN64_HandleSkippablePreRoundCinemaInput - 0x80000000u), (EngineSessionCallback)((u32)SetN64_DrawSkippablePreRoundCinema - 0x80000000u) }, { (EngineSessionCallback)((u32)SetN64_StartPreRoundCinema - 0x80000000u), (EngineSessionCallback)((u32)SetN64_HandlePreRoundCinemaInput - 0x80000000u), (EngineSessionCallback)((u32)SetN64_DrawPreRoundCinema - 0x80000000u) },
    { (EngineSessionCallback)((u32)SetN64_StartLevelIntroCinema - 0x80000000u), (EngineSessionCallback)((u32)SetN64_HandleLevelIntroCinemaInput - 0x80000000u), (EngineSessionCallback)((u32)SetN64_DrawLevelIntroCinema - 0x80000000u) }, { (EngineSessionCallback)((u32)SetN64_StartRound - 0x80000000u), (EngineSessionCallback)((u32)SetN64_UpdateActiveSession - 0x80000000u), (EngineSessionCallback)((u32)SetN64_DrawSessionWithRoundTimeout - 0x80000000u) }, { (EngineSessionCallback)((u32)SetN64_ResumeSelectedSession - 0x80000000u), (EngineSessionCallback)((u32)SetN64_UpdateActiveSession - 0x80000000u), (EngineSessionCallback)((u32)SetN64_DrawSessionWithRoundTimeout - 0x80000000u) }, { (EngineSessionCallback)((u32)SetN64_InitializeUnusedModeAfterResume - 0x80000000u), (EngineSessionCallback)((u32)SetN64_UpdateUnusedModeAfterResume - 0x80000000u), (EngineSessionCallback)((u32)SetN64_DrawUnusedModeAfterResume - 0x80000000u) }, { (EngineSessionCallback)((u32)SetN64_InitializeCreditsRoll - 0x80000000u), (EngineSessionCallback)((u32)SetN64_HandleCreditsRollInput - 0x80000000u), (EngineSessionCallback)((u32)SetN64_DrawCreditsRoll - 0x80000000u) }, { (EngineSessionCallback)((u32)SetN64_InitializeSkippableCreditsRoll - 0x80000000u), (EngineSessionCallback)((u32)SetN64_HandleSkippableCreditsRollInput - 0x80000000u), (EngineSessionCallback)((u32)SetN64_DrawSkippableCreditsRoll - 0x80000000u) },
    { (EngineSessionCallback)((u32)SetN64_InitializeUnusedModeAfterCredits - 0x80000000u), (EngineSessionCallback)((u32)SetN64_UpdateUnusedModeAfterCredits - 0x80000000u), (EngineSessionCallback)((u32)SetN64_DrawUnusedModeAfterCredits - 0x80000000u) }, { (EngineSessionCallback)((u32)SetN64_InitializeUnusedModeBeforeTransition - 0x80000000u), (EngineSessionCallback)((u32)SetN64_UpdateUnusedModeBeforeTransition - 0x80000000u), (EngineSessionCallback)((u32)SetN64_DrawUnusedModeBeforeTransition - 0x80000000u) }, { (EngineSessionCallback)((u32)SetN64_InitializeTransitionMode - 0x80000000u), (EngineSessionCallback)((u32)SetN64_EnterPendingSessionMode - 0x80000000u), (EngineSessionCallback)((u32)SetN64_DrawTransitionMode - 0x80000000u) },
};
#endif
#if defined(VERSION_EU_X)

EngineSessionHandlers g_schedHandleRspCompletionSessionHandlers[21] = {
    { (EngineSessionCallback)((u32)SetN64_InitializeFrontendScreenState - 0x80000000u), (EngineSessionCallback)((u32)SetN64_ExitSessionAndDisablePaks - 0x80000000u), (EngineSessionCallback)((u32)SetN64_DrawRoundTimeoutSession - 0x80000000u) }, { (EngineSessionCallback)((u32)SetN64_ResetSceneForIntro - 0x80000000u), (EngineSessionCallback)((u32)SetN64_AdvanceIntroForMemorySize - 0x80000000u), (EngineSessionCallback)((u32)SetN64_DrawIntroBackdrop - 0x80000000u) }, { (EngineSessionCallback)((u32)SetN64_InitializeIntroText - 0x80000000u), (EngineSessionCallback)((u32)SetN64_AdvanceIntroTextToOpeningCinema - 0x80000000u), (EngineSessionCallback)((u32)SetN64_DrawCenteredIntroText - 0x80000000u) }, { (EngineSessionCallback)((u32)SetN64_ClearSessionPlayerPools - 0x80000000u), (EngineSessionCallback)((u32)SetN64_AdvanceLoadingToSplashImage - 0x80000000u), (EngineSessionCallback)((u32)SetN64_SetupLoadingBackdrop - 0x80000000u) }, { (EngineSessionCallback)((u32)SetN64_ResetSplashImageEffects - 0x80000000u), (EngineSessionCallback)((u32)SetN64_AdvanceSplashImageToMainMenu - 0x80000000u), (EngineSessionCallback)((u32)SetN64_DrawSplashImage - 0x80000000u) }, { (EngineSessionCallback)((u32)SetN64_StartOpeningCinema - 0x80000000u), (EngineSessionCallback)((u32)SetN64_HandleOpeningCinemaInput - 0x80000000u), (EngineSessionCallback)((u32)SetN64_DrawOpeningCinema - 0x80000000u) },
    { (EngineSessionCallback)((u32)SetN64_InitializeUnusedModeAfterOpeningCinema - 0x80000000u), (EngineSessionCallback)((u32)SetN64_UpdateUnusedModeAfterOpeningCinema - 0x80000000u), (EngineSessionCallback)((u32)SetN64_DrawUnusedModeAfterOpeningCinema - 0x80000000u) }, { (EngineSessionCallback)((u32)SetN64_StartTitleMusic - 0x80000000u), (EngineSessionCallback)((u32)SetN64_HandleTitleScreenInput - 0x80000000u), (EngineSessionCallback)((u32)SetN64_DrawFullscreenBackdrop - 0x80000000u) }, { (EngineSessionCallback)((u32)SetN64_InitializeMainMenuScene - 0x80000000u), (EngineSessionCallback)((u32)SetN64_UpdateMainMenu - 0x80000000u), (EngineSessionCallback)((u32)SetN64_DrawMainMenu - 0x80000000u) }, { (EngineSessionCallback)((u32)SetN64_StartAttractCinema - 0x80000000u), (EngineSessionCallback)((u32)SetN64_HandleAttractCinemaInput - 0x80000000u), (EngineSessionCallback)((u32)SetN64_DrawAttractCinema - 0x80000000u) }, { (EngineSessionCallback)((u32)SetN64_StartSkippablePreRoundCinema - 0x80000000u), (EngineSessionCallback)((u32)SetN64_HandleSkippablePreRoundCinemaInput - 0x80000000u), (EngineSessionCallback)((u32)SetN64_DrawSkippablePreRoundCinema - 0x80000000u) }, { (EngineSessionCallback)((u32)SetN64_StartPreRoundCinema - 0x80000000u), (EngineSessionCallback)((u32)SetN64_HandlePreRoundCinemaInput - 0x80000000u), (EngineSessionCallback)((u32)SetN64_DrawPreRoundCinema - 0x80000000u) },
    { (EngineSessionCallback)((u32)SetN64_StartLevelIntroCinema - 0x80000000u), (EngineSessionCallback)((u32)SetN64_HandleLevelIntroCinemaInput - 0x80000000u), (EngineSessionCallback)((u32)SetN64_DrawLevelIntroCinema - 0x80000000u) }, { (EngineSessionCallback)((u32)SetN64_StartRound - 0x80000000u), (EngineSessionCallback)((u32)SetN64_UpdateActiveSession - 0x80000000u), (EngineSessionCallback)((u32)SetN64_DrawSessionWithRoundTimeout - 0x80000000u) }, { (EngineSessionCallback)((u32)SetN64_ResumeSelectedSession - 0x80000000u), (EngineSessionCallback)((u32)SetN64_UpdateActiveSession - 0x80000000u), (EngineSessionCallback)((u32)SetN64_DrawSessionWithRoundTimeout - 0x80000000u) }, { (EngineSessionCallback)((u32)SetN64_InitializeUnusedModeAfterResume - 0x80000000u), (EngineSessionCallback)((u32)SetN64_UpdateUnusedModeAfterResume - 0x80000000u), (EngineSessionCallback)((u32)SetN64_DrawUnusedModeAfterResume - 0x80000000u) }, { (EngineSessionCallback)((u32)SetN64_InitializeCreditsRoll - 0x80000000u), (EngineSessionCallback)((u32)SetN64_HandleCreditsRollInput - 0x80000000u), (EngineSessionCallback)((u32)SetN64_DrawCreditsRoll - 0x80000000u) }, { (EngineSessionCallback)((u32)SetN64_InitializeSkippableCreditsRoll - 0x80000000u), (EngineSessionCallback)((u32)SetN64_HandleSkippableCreditsRollInput - 0x80000000u), (EngineSessionCallback)((u32)SetN64_DrawSkippableCreditsRoll - 0x80000000u) },
    { (EngineSessionCallback)((u32)SetN64_InitializeUnusedModeAfterCredits - 0x80000000u), (EngineSessionCallback)((u32)SetN64_UpdateUnusedModeAfterCredits - 0x80000000u), (EngineSessionCallback)((u32)SetN64_DrawUnusedModeAfterCredits - 0x80000000u) }, { (EngineSessionCallback)((u32)SetN64_InitializeUnusedModeBeforeTransition - 0x80000000u), (EngineSessionCallback)((u32)SetN64_UpdateUnusedModeBeforeTransition - 0x80000000u), (EngineSessionCallback)((u32)SetN64_DrawUnusedModeBeforeTransition - 0x80000000u) }, { (EngineSessionCallback)((u32)SetN64_InitializeTransitionMode - 0x80000000u), (EngineSessionCallback)((u32)SetN64_EnterPendingSessionMode - 0x80000000u), (EngineSessionCallback)((u32)SetN64_DrawTransitionMode - 0x80000000u) },
};
#endif
#endif
#if defined(VERSION_US_REV1)
EngineSessionHandlers g_initialSessionHandlers[21] = {
    { (EngineSessionCallback)((u32)SetN64_InitializeFrontendScreenState - 0x80000000u), (EngineSessionCallback)((u32)SetN64_ExitSessionAndDisablePaks - 0x80000000u), (EngineSessionCallback)((u32)SetN64_DrawRoundTimeoutSession - 0x80000000u) },
    { (EngineSessionCallback)((u32)SetN64_ResetSceneForIntro - 0x80000000u), (EngineSessionCallback)((u32)SetN64_AdvanceIntroForMemorySize - 0x80000000u), (EngineSessionCallback)((u32)SetN64_DrawIntroBackdrop - 0x80000000u) },
    { (EngineSessionCallback)((u32)SetN64_InitializeIntroText - 0x80000000u), (EngineSessionCallback)((u32)SetN64_AdvanceIntroTextToOpeningCinema - 0x80000000u), (EngineSessionCallback)((u32)SetN64_DrawCenteredIntroText - 0x80000000u) },
    { (EngineSessionCallback)((u32)SetN64_ClearSessionPlayerPools - 0x80000000u), (EngineSessionCallback)((u32)SetN64_AdvanceLoadingToSplashImage - 0x80000000u), (EngineSessionCallback)((u32)SetN64_SetupLoadingBackdrop - 0x80000000u) },
    { (EngineSessionCallback)((u32)SetN64_ResetSplashImageEffects - 0x80000000u), (EngineSessionCallback)((u32)SetN64_AdvanceSplashImageToMainMenu - 0x80000000u), (EngineSessionCallback)((u32)SetN64_DrawSplashImage - 0x80000000u) },
    { (EngineSessionCallback)((u32)SetN64_StartOpeningCinema - 0x80000000u), (EngineSessionCallback)((u32)SetN64_HandleOpeningCinemaInput - 0x80000000u), (EngineSessionCallback)((u32)SetN64_DrawOpeningCinema - 0x80000000u) },
    { (EngineSessionCallback)((u32)SetN64_InitializeUnusedModeAfterOpeningCinema - 0x80000000u), (EngineSessionCallback)((u32)SetN64_UpdateUnusedModeAfterOpeningCinema - 0x80000000u), (EngineSessionCallback)((u32)SetN64_DrawUnusedModeAfterOpeningCinema - 0x80000000u) },
    { (EngineSessionCallback)((u32)SetN64_StartTitleMusic - 0x80000000u), (EngineSessionCallback)((u32)SetN64_HandleTitleScreenInput - 0x80000000u), (EngineSessionCallback)addrLow_SetN64_DrawFullscreenBackdrop },
    { (EngineSessionCallback)((u32)SetN64_InitializeMainMenuScene - 0x80000000u), (EngineSessionCallback)((u32)SetN64_UpdateMainMenu - 0x80000000u), (EngineSessionCallback)((u32)SetN64_DrawMainMenu - 0x80000000u) },
    { (EngineSessionCallback)((u32)SetN64_StartAttractCinema - 0x80000000u), (EngineSessionCallback)((u32)SetN64_HandleAttractCinemaInput - 0x80000000u), (EngineSessionCallback)((u32)SetN64_DrawAttractCinema - 0x80000000u) },
    { (EngineSessionCallback)((u32)SetN64_StartSkippablePreRoundCinema - 0x80000000u), (EngineSessionCallback)((u32)SetN64_HandleSkippablePreRoundCinemaInput - 0x80000000u), (EngineSessionCallback)((u32)SetN64_DrawSkippablePreRoundCinema - 0x80000000u) },
    { (EngineSessionCallback)((u32)SetN64_StartPreRoundCinema - 0x80000000u), (EngineSessionCallback)((u32)SetN64_HandlePreRoundCinemaInput - 0x80000000u), (EngineSessionCallback)((u32)SetN64_DrawPreRoundCinema - 0x80000000u) },
    { (EngineSessionCallback)((u32)SetN64_StartLevelIntroCinema - 0x80000000u), (EngineSessionCallback)((u32)SetN64_HandleLevelIntroCinemaInput - 0x80000000u), (EngineSessionCallback)((u32)SetN64_DrawLevelIntroCinema - 0x80000000u) },
    { (EngineSessionCallback)((u32)SetN64_StartRound - 0x80000000u), (EngineSessionCallback)((u32)SetN64_UpdateActiveSession - 0x80000000u), (EngineSessionCallback)((u32)SetN64_DrawSessionWithRoundTimeout - 0x80000000u) },
    { (EngineSessionCallback)((u32)SetN64_ResumeSelectedSession - 0x80000000u), (EngineSessionCallback)((u32)SetN64_UpdateActiveSession - 0x80000000u), (EngineSessionCallback)((u32)SetN64_DrawSessionWithRoundTimeout - 0x80000000u) },
    { (EngineSessionCallback)((u32)SetN64_InitializeUnusedModeAfterResume - 0x80000000u), (EngineSessionCallback)((u32)SetN64_UpdateUnusedModeAfterResume - 0x80000000u), (EngineSessionCallback)((u32)SetN64_DrawUnusedModeAfterResume - 0x80000000u) },
    { (EngineSessionCallback)((u32)SetN64_InitializeCreditsRoll - 0x80000000u), (EngineSessionCallback)((u32)SetN64_HandleCreditsRollInput - 0x80000000u), (EngineSessionCallback)((u32)SetN64_DrawCreditsRoll - 0x80000000u) },
    { (EngineSessionCallback)((u32)SetN64_InitializeSkippableCreditsRoll - 0x80000000u), (EngineSessionCallback)((u32)SetN64_HandleSkippableCreditsRollInput - 0x80000000u), (EngineSessionCallback)((u32)SetN64_DrawSkippableCreditsRoll - 0x80000000u) },
    { (EngineSessionCallback)((u32)SetN64_InitializeUnusedModeAfterCredits - 0x80000000u), (EngineSessionCallback)((u32)SetN64_UpdateUnusedModeAfterCredits - 0x80000000u), (EngineSessionCallback)((u32)SetN64_DrawUnusedModeAfterCredits - 0x80000000u) },
    { (EngineSessionCallback)((u32)SetN64_InitializeUnusedModeBeforeTransition - 0x80000000u), (EngineSessionCallback)((u32)SetN64_UpdateUnusedModeBeforeTransition - 0x80000000u), (EngineSessionCallback)((u32)SetN64_DrawUnusedModeBeforeTransition - 0x80000000u) },
    { (EngineSessionCallback)((u32)SetN64_InitializeTransitionMode - 0x80000000u), (EngineSessionCallback)((u32)SetN64_EnterPendingSessionMode - 0x80000000u), (EngineSessionCallback)((u32)SetN64_DrawTransitionMode - 0x80000000u) }
};
#endif

/* SETN64_BUILDANDSUBMITSESSIONFRAME_DATA.CPP */
#ifdef VERSION_DE
#if defined(VERSION_DE) || defined(VERSION_EU) || defined(VERSION_EU_X) || defined(VERSION_US_REV1)

EngineRenderState g_sessionFrameRenderState = {
    0, "\000\000\000\000\003\340\000\010", 0, 1, "\000\000\000\012\000\000\000\013"
};
#endif
#endif
#ifdef VERSION_EU
#if defined(VERSION_DE) || defined(VERSION_EU) || defined(VERSION_EU_X) || defined(VERSION_US_REV1)
EngineRenderState g_sessionFrameRenderState = {
    0, "\000\000\000\000\000\000\000\010", 0, 1, "\000\000\000\000\000\000\000\010"
};
#endif
#endif
#ifdef VERSION_EU_X
#if defined(VERSION_DE) || defined(VERSION_EU) || defined(VERSION_EU_X) || defined(VERSION_US_REV1)
EngineRenderState g_sessionFrameRenderState = {
    0, "were bes", 0, 1, "Munch.\000\000"
};
#endif
#endif
#ifdef VERSION_US
#if defined(VERSION_DE) || defined(VERSION_EU) || defined(VERSION_EU_X) || defined(VERSION_US_REV1)
EngineRenderState g_sessionFrameRenderState = {
    0, "INFLATOR", 0, 1, "\004\000\000\000f\000\000\000"
};
#endif
#endif
#ifdef VERSION_US_REV1
#if defined(VERSION_DE) || defined(VERSION_EU) || defined(VERSION_EU_X) || defined(VERSION_US_REV1)
EnginePreviewRenderState g_sessionFrameRenderState = {
    0, "eft.\000\000\000\000", 0, 0, 0, 0, 0, 0, 0, 0, 0, 1, "ep?\000Oops"
};
#endif
#endif

/* S_SMACKFORMAT.CPP */
#if !(defined(VERSION_US_REV1))
#if defined(VERSION_DE)
SmackFormatTableLayoutA g_smackFormatTable = {
    { 0, 10, 10, 11, 12, 13, 14, 15, 16, 17, 18 },
    0.0079651f,
    -1,
    { 0x8C500000, 0x16020007 },
    0
};
#endif
#if defined(VERSION_EU)
SmackFormatTableLayoutB g_smackFormatTable = {
    { 0, 10, 10, 11, 12, 13, 14, 15, 16, 17, 18, 0, -1 },
    { 0.70710677f, 0.0f, -0.70710677f }
};
#endif
#if defined(VERSION_EU_X)
SmackFormatTableLayoutC g_smackFormatTable = {
    { 0, 10, 10, 11, 12, 13, 14, 15, 16, 17, 18 },
    "k %s",
    -1,
    "or find Powe"
};
#endif
#endif
#if defined(VERSION_US_REV1)
/* Announce message block shared by the menu handler table: ids 10..18 followed by the kill-message
   text tail "nted", "Embryo Destr". us-rev1 wording; the other cartridges word this block in their
   own language, so only the versions carrying these bytes land here. */
SmackFormatTableAltLayout g_smackFormatTableAlt = {
    { 0, 10, 10, 11, 12, 13, 14, 15, 16, 17, 18 },
    "nted",
    -1,
    "Embryo Destr"
};
#endif

/* SETN64_STARTROUND_DATA.CPP */

#if defined(VERSION_US_REV1)
const float literals_SetN64_StartRound[1] = {
    1.0f,
};
#endif

/* S_BURSTETEXT.CPP */

#if defined(VERSION_US_REV1)
/* A word (read as a word by its users) followed by three bytes; packed so the object stays 7 bytes. */
struct {
    unsigned int word;
    unsigned char trailingBytes[3];
} __attribute__((packed)) g_burstTextPackedState = {
    0x00000001,
    { 0x00, 0x00, 0x00 },
};
#endif

/* SETN64_RESUMESELECTEDSESSION_DATA.CPP */

#if defined(VERSION_US_REV1)
float g_resumeSessionUnitScale[3] = {
    1.0f, 1.0f, 1.0f,
};

#endif

/* Retained data for this translation unit. */

const float g_EngineSetRetainedScale[1] = {
    81.92f,
};

const float g_EngineSetRetainedLimits[2] = {
    7.5f, 34.0f,
};

const float g_initEffectPoolConstants[1] = {
    122.88f,
};
#if defined(VERSION_DE)
const float g_ovlgameInitializeRenderDirectionRemainder[2] = {
    0.953462f, -0.572078f,
};
#endif

const float g_creditsScrollSpeedConstants[4] = {
    1.0f, 0.5f, 0.045045048f, 67.5f,
};

const float literals_SetN64_UpdateFrameTiming[11] = {
    1.0f, 255.0f, 1.0e-06f, 0.1f, 0.5f, 1.0f,
    -4.0f, 0.5f, 1.0f, 1.0e-06f, 15.0f,
};
#if defined(VERSION_DE)
const float g_frameTimingSmoothing[1] = {
    0.9f,
};
#endif

const float literals_SetN64_BeginModeTransition[1] = {
    1.0f,
};

const float literals_SetN64_CheckTimedSessionTransition[1] = {
    15.0f,
};

const float literals_SetN64_DrawSessionWithAttractTimeout[7] = {
    3.0e+01f, 675.0f, 15.0f, 1.0f, 6.0e+01f, 3.0e+01f, 675.0f,
};

const float literals_SetN64_InitializeFrontendScreenState[1] = {
    1.0f,
};

const float literals_SetN64_AdvanceIntroForMemorySize[1] = {
    45.0f,
};

const float literals_SetN64_HandleCreditsRollInput[1] = {
    15.0f,
};
#if defined(VERSION_EU_X)
char g_schedHandleretraceTailBytesEuX[19] =
    "E\000\000\000SENT\000\000\000\000\000\000\000\001\000\000\000";
#endif
#if defined(VERSION_EU)
unsigned char g_schedHandleretraceTailBytesEu[19] = {
    0x00, 0x20, 0x7C, 0xB4, 0x80, 0x11, 0x00, 0xB0, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x01,
    0x00, 0x00, 0x00,
};
#endif
#if defined(VERSION_DE)
unsigned char g_schedHandleretraceTailBytesDe[19] = {
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x01,
    0x00, 0x00, 0x00,
};
#endif
#if defined(VERSION_US_REV1)
char s_bursteText[12] = "T BURSTE";
#endif
#if defined(VERSION_US_REV1)
unsigned int g_resumeSessionZero[1] = {
    0x00000000,
};
#endif
#if defined(VERSION_US_REV1)
const char g_buildTimestampText[21] = "Oct 13 1999\0" "14:57:39";
#endif

#if defined(VERSION_DE)
unsigned char g_sessionHookReturnStub[8] = { 0x03, 0xE0, 0x00, 0x08, 0x00, 0x00, 0x00, 0x00 };
#endif

/* SetN64_SetupLoadingBackdrop's read-only pool. g_backdropModelFillValue, g_backdropYawRate and the two words of
 * g_backdropTextScalePair are the facts that address its words. */
const float literals_SetN64_SetupLoadingBackdrop[4] = { 255.0f, 0.17453295f, 0.4f, 0.7f };
