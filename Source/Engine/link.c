#include "Common/runtime_declarations.h"
#include "Engine/link.h"
#include "Render/rangenode.h"
#include "Common/trigger_and_float_value_operations.h"
#include "Common/gameplay_sound_table.h"
#include "Data/data_address_symbols.h"
#include "Data/Engine/g_miniguntext_words.h"
#include "Engine/session.h"

/* LINK.CPP */

/**
 * Samples the animated brightness offset of a light volume for this frame.
 *
 * @behavior Adds a phase of 16 to 112, chosen by animationSeed % 7, to g_gameFrameCounter, wraps the sum at 90 and returns that entry of g_lightAnimationOffsetTable. Writes nothing.
 * @param link Light volume that supplies the animation seed.
 * @return The signed table entry converted to f32.
 */
f32 Link_GetLightAnimationOffset(SceneLightVolume *link)
{
  u32 animationSeedValue;
  s32 idx;
  animationSeedValue = link->animationSeed;
  idx = g_gameFrameCounter + ((((animationSeedValue % 7) & 0xFF) + 1) * 16);
  idx = idx % 90;
  return (f32) g_lightAnimationOffsetTable[idx];
}

/**
 * Pulses the flagged vertex colors of a mesh around their saved base colors.
 *
 * @behavior Acts only when g_gameFrameCounter is even. For each vertex with any of flag bits 0x70 set, reads the light animation table at (counter + (bits 0x70 >> 2)) & 0x3F, shifts the offset right by flag bits 0xC >> 2, adds it to the saved red, green and blue, clamps to 0..255 and writes the vertex color. Alpha and other vertices are untouched.
 * @param object Mesh whose vertex colors are rewritten.
 * @param colors Saved base colors, 4 bytes per vertex, indexed like the vertex list.
 */
void Link_AnimateVertexColors(LitModelObject *object, u8 *colors) {
    s32 state;
    s32 i;
    Vtx *record;
    Vtx *end;

    state = g_gameFrameCounter;
    i = 0;
    if (!(state & 1)) {
        record = object->vertices;
        end = record + object->vertexCount;
        if (record != end) {
            do {
                u16 flags = (u16)record->v.flag;
                s32 amount;
                s32 value;
                u8 *color;

                if (flags & 0x70) {
                    amount = g_lightAnimationOffsetTable[(state + ((flags & 0x70) >> 2)) & 0x3F];
                    amount >>= (flags & 0xC) >> 2;
                    color = colors + i * 4;

                    value = amount + color[0];
                    if (value >= 256) value = 0xFF;
                    if (value < 0) value = 0;
                    record->v.cn[0] = value;

                    value = amount + color[1];
                    if (value >= 256) value = 0xFF;
                    if (value < 0) value = 0;
                    record->v.cn[1] = value;

                    value = amount + color[2];
                    if (value >= 256) value = 0xFF;
                    if (value < 0) value = 0;
                    record->v.cn[2] = value;
                }
                record++;
                i++;
            } while (record != end);
        }
    }
}

/**
 * Saves the base color of each vertex for the color pulse.
 *
 * @behavior Copies the red, green and blue of every vertex of the object into colors, each clamped to 30..225. The fourth byte of each entry is left as it was.
 * @param object Mesh whose vertex colors are read.
 * @param colors Destination, MUST hold 4 bytes per vertex.
 */
void Link_CaptureVertexColors(LitModelObject *object, u8 *colors) {
    s32 i, count;
    Vtx *records;
    Vtx *record;
    u8 *color;
    u8 t;

    i = 0;
    count = object->vertexCount;
    records = object->vertices;
    if (count > 0) {
        do {
            record = &records[i];
            color = colors;
            colors += 4;
            t = RW_MAX_GT(RW_MIN_LT(record->v.cn[0], 225), 30);
            color[0] = t;
            t = RW_MAX_GT(RW_MIN_LT(record->v.cn[1], 225), 30);
            color[1] = t;
            t = RW_MAX_GT(RW_MIN_LT(record->v.cn[2], 225), 30);
            color[2] = t;
            i++;
        } while (i < count);
    }
}

/**
 * Totals the animation event table entries of every world sector.
 *
 * @behavior Reads section 2 of the resource pack of each of the g_world sectors and adds its entryCount to a running sum. Writes nothing.
 * @return Sum of the entry counts over all sectorEntryCount sectors.
 */
s32 Link_SumWorldSectionCounts(void) {
    s32 total = 0;
    s32 i;
    Shared_World *world = &g_world;

    for (i = 0; i < world->sectorEntryCount; i++) {
        total += ((struct ActorAnimationEventTable *)SetN64_GetPackSection(world->sectors[i].resource->data, 2))->entryCount;
    }
    return total;
}

/**
 * Adds packed per-axis byte offsets to a vertex position list.
 *
 * @behavior Reads section 1 of the pack and does nothing when its count is zero. Otherwise each of the first count words holds three signed bytes, x in bits 16..23, y in bits 8..15 and z in bits 0..7. Each byte is doubled and added to the matching vertex component.
 * @param table Address of the packed section table.
 * @param count Number of vertices; a value of zero or less changes nothing.
 * @param vtx Vertex positions, changed in place.
 * @hazard The stored delta count only gates the pass. The loop reads count words, so count MUST NOT exceed the number of stored deltas.
 */
void Link_ApplyPackedVertexDeltas(s32 table, s32 count, CVector3 *vtx) {
    Table *t;
    s32 zero;
    s32 i;
    char *base = (char *)&g_world;
    s32 *d;
    s32 w;
    s32 dx;
    s32 dy;
    s32 dz;

    t = SetN64_GetPackSection(table, 1);
    if (t->count != 0) {
        zero = 0;
        i = zero;
        d = t->deltas;
        if (count > zero) {
            do {
                w = d[i];
                dx = ((w & 0xFF0000) << 8) >> 23;
                dy = ((w << 16) >> 24) * 2;
                dz = (w << 24) >> 23;
                vtx[i].x += (f32)dx;
                vtx[i].y += (f32)dy;
                vtx[i].z += (f32)dz;
                i++;
            } while (i < count);
        }
    }
}

const float g_linkDispatchmatchingtriggers[1] = {
    4.0f,
};

#if defined(VERSION_DE)
float g_linkTriggerScaleTriple[3] = {
    1.0f, 1.0f, 7.0f,
};
#endif

/* CONTROL_THREAD_LABELS_EUROPEAN_X.CPP */
#if defined(VERSION_US)

char g_controlThreadLabelsEuropeanXBytes[12] = "wport_tR";
#endif

/* G_ENGINELINKUNITSCALEFLOATS.CPP */


/* G_MINIGUNTEXT.CPP */

