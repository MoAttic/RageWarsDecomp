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
 * Sets up a double buffered pool of identity matrices for the two lighting buffers.
 * @param batch Allocator record of four words (base, blocks per buffer, remaining, next). MUST be that large,
 * although only base and half are declared in EntryBlock.
 * @param entries Array of 64 byte matrices. MUST hold count matrices.
 * @param count Number of matrices; half of it is given to each lighting buffer.
 * @behavior Stores entries and count / 2 in batch, writes an identity matrix to every entry, and calls
 * Map_ResetFramePool, which sets the remaining count and next block for g_lightingBufferIndex.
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
 * Initializes the particle pool of an effect system and the shared geometry that particles are drawn with.
 * @param pool Effect system to initialize. MUST be valid.
 * @param owner Word stored in pool->resource.
 * @behavior Resets all 128 particles and puts them on pool->free, empties pool->groups and the three pool->lists,
 * and zeroes pool->last. Also prepares g_particleActorDefinition's animation state, fills the four white quad
 * vertices of g_particleSpriteVertices and builds a pi/2 pitch matrix in g_particlePitchMatrixScratch.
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
