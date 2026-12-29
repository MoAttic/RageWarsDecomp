#include "Engine/session.h"
#include "Engine/actor_state_bits.h"

/* RUMBLE_SETACTORSTATEBIT.CPP */




/**
 * Sets or clears the saved state bit of an actor.
 *
 * @behavior Finds the actor's index in the world's actor array and returns for an actor flagged 0x80000, a pointer outside the array, a world in mode 2, or a definition of type 9 or 10 with flag 0x200. Otherwise it sets or clears the actor's bit in the saved level state bytes.
 * @param world World holding the actor array and the saved bit sections.
 * @param actor Actor whose bit is written.
 * @param enabled Nonzero sets the bit, 0 clears it.
 */
void Rumble_SetActorStateBit(Shared_World *world, LevelActor *actor, s32 enabled) {
    LevelActor *entry;
    struct Def *cond;
    void *levelStateSections;
    void *table;
    u8 *stateBytes;
    u8 *stateBytesForClear;
    s32 levelIndex;
    s32 mask;
    s32 index;
    s32 idx;
    s32 clearBitIndex;
    s32 lastOffset;
    u32 first;

    if (!((actor)->flags & 0x80000)) {
        first = (u32)world->actors;
        index = -1;
        if ((u32) actor >= first) {
            lastOffset = world->actorCapacity * sizeof(LevelActor);
            lastOffset -= sizeof(LevelActor);
            if (first + lastOffset >= (u32) actor) {
                index = ((u32) actor - first) / sizeof(LevelActor);
            }
        }
    } else {
        index = -1;
    }
    if (index == -1) {
        return;
    }
    levelIndex = world->level;
    if (world->mode == 2) {
        return;
    }
    entry = &world->actors[index];
    cond = (struct Def *)entry->definition;
    if ((u32) (cond->type - 9) < 2) {
        if (cond->flags & 0x200) {
            return;
        }
    }
    levelStateSections = world->bitSections;
    table = SetN64_GetPackSection(SetN64_GetPackSection(SetN64_GetPackSection(levelStateSections, 0), levelIndex), 0);
    SetN64_GetPackSection(table, 0);
    SetN64_GetPackSectionSize((s32) table, 1);
    stateBytes = SetN64_GetPackSection(table, 1);
    stateBytesForClear = stateBytes;
    mask = 1 << (index & 7);
    if (enabled != 0) {
        idx = index;
        if (index < 0) {
            idx = index + 7;
        }
        stateBytes[idx >> 3] |= mask;
        return;
    }
    clearBitIndex = index;
    if (clearBitIndex < 0) {
        clearBitIndex += 7;
    }
    stateBytesForClear[clearBitIndex >> 3] &= ~mask;
}

/**
 * Tests the saved state bit of an actor, found by its index in the world's actor array.
 *
 * @behavior Reads the actor's bit from the saved level state bytes of the world's current level. Actors flagged 0x80000 and pointers outside the actor array have no bit and give 0. It writes nothing.
 * @param worldState World holding the actor array and the saved bit sections.
 * @param actorPointer Actor whose bit is tested.
 * @return 1 when the actor's bit is set, otherwise 0.
 * @bug Gobjinst_InitializePlacedActor calls this before the actor is initialized, so the 0x80000 flag read here is whatever the storage held.
 */
s32 Rumble_TestActorStateBit(Shared_World *worldState, void *actorPointer) {
    LevelActor *actor = actorPointer;
    void *levelStateSections;
    void *table;
    u8 *base;
    s32 levelIndex;
    s32 mask;
    s32 index;
    s32 i;
    s32 lastOffset;
    u32 first;

    if (!(actor->flags & 0x80000)) {
        first = ((u32)worldState->actors);
        index = -1;
        if ((u32) actorPointer >= first) {
            lastOffset = worldState->actorCapacity * sizeof(LevelActor);
            lastOffset -= sizeof(LevelActor);
            if (first + lastOffset >= (u32) actorPointer) {
                index = ((u32) actorPointer - first) / sizeof(LevelActor);
            }
        }
    } else {
        index = -1;
    }
    if (index == -1) {
        return 0;
    }
    levelStateSections = worldState->bitSections;
    levelIndex = worldState->level;
    table = SetN64_GetPackSection(SetN64_GetPackSection(SetN64_GetPackSection(levelStateSections, 0), levelIndex), 0);
    SetN64_GetPackSection(table, 0);
    SetN64_GetPackSectionSize((s32) table, 1);
    base = SetN64_GetPackSection(table, 1);
    mask = 1 << (index & 7);
    i = index;
    if (i < 0) {
        i += 7;
    }
    return (base[i >> 3] & mask) != 0;
}
