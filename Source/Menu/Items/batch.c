#include "Engine/Cache/list.h"
#include "Game/builddirectionmatrix.h"
#include "Playerai/playerai__playerai.h"
#include "Common/runtime_declarations.h"
#include "Batch/batch.h"

typedef struct EntryBlock {
    s32 *entries;
    s32 half;
} EntryBlock;

/**
 * Sets up a batch of identity matrices.
 * @param batch batch record that remembers the block.
 * @param entries first of the 64 byte matrix entries.
 * @param count number of entries.
 * @behavior Fills every entry with an identity matrix, records the block with half its count, and resets the frame pool for the batch.
 */
void Batch_InitEntryBatch(EntryBlock *batch, s32 *entries, s32 count) {
    s32 i;

    batch->entries = entries;
    batch->half = count / 2;
    for (i = 0; i < count; i++) {
        guMtxIdent(&entries[i * 16]);
    }
    Map_ResetFramePool(batch);
}

/**
 * Prepares the particle pool of an effect system.
 * @param pool effect system that owns the particles.
 * @param owner owner word to record.
 * @behavior Leaves all 128 particle slots free, with the live and group lists empty, and builds the shared white unit quad and quarter turn matrix that every particle draws with.
 */
void Batch_InitSlotPool(struct EffectSystem *pool, s32 owner) {
    s32 i;
    s32 corner;

    for (i = 0; i < 128; i++) {
        pool->particles[i].inst.definition = (ActorDefinitionHeader *)&g_particleActorDefinition;
        pool->particles[i].inst.kind = 2;
        pool->particles[i].flags = 0;
        pool->particles[i].sound = 0;
        pool->particles[i].list = 0;
    }
    List_InitializeIntrusive(&pool->free, 488, 492);
    for (i = 0; i < 128; i++) {
        List_AppendIntrusive(&pool->free, &pool->particles[i]);
    }
    List_InitializeIntrusive(&pool->groups, 496, 500);
    for (i = 0; i < 3; i++) {
        List_InitializeIntrusive(&pool->lists[i], 488, 492);
    }
    Playerai_InitializeCompactAnimationState(&g_particleActorDefinition);
    for (corner = 0; corner < 4; corner++) {
        PoolVertex *v = &g_particleSpriteVertices[corner];
        switch (corner) {
        case 0:
            v->x = -1;
            v->y = 1;
            v->s = -0x8000;
            v->t = -0x8000;
            break;
        case 1:
            v->x = 1;
            v->y = 1;
            v->s = 0;
            v->t = -0x8000;
            break;
        case 2:
            v->x = 1;
            v->y = -1;
            v->s = 0;
            v->t = 0;
            break;
        case 3:
            v->x = -1;
            v->y = -1;
            v->s = -0x8000;
            v->t = 0;
            break;
        }
        v->z = 0;
        v->flag = 0;
        v->color[0] = 0xFF;
        v->color[1] = 0xFF;
        v->color[2] = 0xFF;
        v->color[3] = 0xFF;
    }
    BuildPitchMatrix(g_particlePitchMatrixScratch, 1.5707964f);
    pool->resource = owner;
    pool->last = 0;
}
