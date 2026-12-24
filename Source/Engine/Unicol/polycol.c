#include "Ai/player_layouts.h"
#include "Engine/Unicol/plane.h"
#include "Engine/Unicol/Polycol/polycol_tracegeometry.h"
#include "Collide/ccollision_intersectsegmentbox.h"
#include "Engine/Unicol/Instcol/instcol.h"
#include "Engine/Unicol/polycol.h"
#include "Engine/session.h"

/* POLYCOL_TRACEGEOMETRY.CPP */

/**
 * Traces a moving ray against the faces of a box that face its movement.
 *
 * @behavior Tests the bottom face when the ray moves up, the four side faces when it moves horizontally and the top face when it moves down. Each face is built into quad with its polygon type set (2, 3 or 9) and tested with the segment test, which records a nearer hit on the ray.
 * @param ray Ray record; its movement vector selects the faces.
 * @param unusedPlatform Not read.
 * @param corners Eight box corner points, the first four on top.
 * @param quad Scratch polygon that each tested face is written into.
 * @return Nonzero when any tested face was hit.
 */
s32 CPolyCollision_TraceBoxFaces(void *ray, void *unusedPlatform, void *corners, s32 *quad) {
    s32 result;

    result = 0;
    if (((Ray180 *) ray)->motion.velocity.y > 0.0f) {
        *quad = 2;
        Plane_BuildBoxFace1(quad, corners);
        result = CCollision_TestSegmentPolygon(ray, quad, 1);
    }
    if ((((Ray180 *) ray)->motion.velocity.x != 0.0f) || (((Ray180 *) ray)->motion.velocity.z != 0.0f)) {
        *quad = 3;
        Plane_BuildBoxFace2(quad, corners);
        result |= CCollision_TestSegmentPolygon(ray, quad, 1);
        Plane_BuildBoxFace3(quad, corners);
        result |= CCollision_TestSegmentPolygon(ray, quad, 1);
        Plane_BuildBoxFace4(quad, corners);
        result |= CCollision_TestSegmentPolygon(ray, quad, 1);
        Plane_BuildBoxFace5(quad, corners);
        result |= CCollision_TestSegmentPolygon(ray, quad, 1);
    }
    if (((Ray180 *) ray)->motion.velocity.y < 0.0f) {
        *quad = 9;
        Plane_BuildBoxFace0(quad, corners);
        result |= CCollision_TestSegmentPolygon(ray, quad, 1);
    }
    return result;
}

/**
 * Traces a moving ray against the side and end disks of an upright cylinder.
 *
 * @behavior The cylinder is centred on the platform position, with the definition's radius plus the ray's secondary radius. It tests the side when the ray moves horizontally, the bottom disk when it moves up and the top disk when it moves down, recording nearer hits on the ray.
 * @param ray Ray record; its movement vector selects the surfaces.
 * @param platform Level actor that supplies the cylinder position and definition radius.
 * @param corners Corner points; corners 0 and 4 give the top and bottom heights.
 * @param contactPolygon Scratch polygon given type 3, 2 or 9 for the surface tested.
 * @return Nonzero when any tested surface was hit.
 */
s32 CPolyCollision_TraceCylinderFaces(void *ray, void *platform, void *corners, s32 *contactPolygon) {
    f32 radius;
    s32 hitFound;
    void *point;

    hitFound = 0;
    point = platform + 8;
    radius = ((EffectDefinitionBounds *) ((struct LevelActor *) platform)->definition)->boundsB + ((Ray180 *) ray)->motion.radius;
    if ((((Ray180 *) ray)->motion.velocity.x != 0.0f) || (((Ray180 *) ray)->motion.velocity.z != 0.0f)) {
        *contactPolygon = 3;
        hitFound = CCollision_TestRayCylinder(ray, point, radius, ((CVector3 *) corners)[0].y, ((CVector3 *) corners)[4].y, 1, contactPolygon, 1);
    }
    if (((Ray180 *) ray)->motion.velocity.y > 0.0f) {
        *contactPolygon = 2;
        Plane_BuildBoxFace1(contactPolygon, corners);
        hitFound |= CCollision_TestSegmentDisk(ray, contactPolygon, point, radius, 1);
    }
    if (((Ray180 *) ray)->motion.velocity.y < 0.0f) {
        *contactPolygon = 9;
        Plane_BuildBoxFace0(contactPolygon, corners);
        hitFound |= CCollision_TestSegmentDisk(ray, contactPolygon, point, radius, 1);
    }
    return hitFound;
}

/**
 * Traces a ray against the meshes of the world collision elements along its path, nearest first.
 *
 * @behavior Filters the entries of g_worldCollisionElementTable by ground-plane rectangle, then their elements without flag 0x10 by bounding box, all grown by the ray radius. It records up to 128 hits, sorts them by fraction and traces each mesh while its fraction is below the ray's nearest hit, which the traces update.
 * @param ray Ray with its bounds, radius, spacing, length and nearest hit set.
 * @note With a nonzero spacing the context sweeps at least two offsets, one per spacing along the ray length; otherwise one.
 * @note Candidate elements beyond the first 128 are dropped without a report.
 */
void CPolyCollision_TraceWorldElements(Ray180 *ray) {
    Box box;
    CQuatern rect;
    ContextB0 ctx;
    Hit8 hits[128];
    f32 t;
    CVector3 *start;
    CVector3 *end;
    Hit8 *hit;
    EntryC *table;
    ModelF0 *model;
    ElementE8 *element;
    s32 count;
    s32 hitCount;
    s32 segments;
    s32 remaining;
    s32 i;
    s32 j;

    start = &ray->motion.start;
    end = &ray->motion.end;
    ctx.ray = ray;
    ctx.start = start;
    ctx.end = end;
    ctx.reach = ray->motion.distance * ray->motion.blend + ray->motion.sweepExtentLast;
    if (ray->motion.sweepExtentFirst != 0.0f) {
        segments = ((2) > ((s32) (ray->motion.height / ray->motion.sweepExtentFirst) + 1) ? (2) : ((s32) (ray->motion.height / ray->motion.sweepExtentFirst) + 1));
        ctx.segments = segments;
        ctx.step = (ray->motion.height - 2.0f * ray->motion.sweepExtentFirst) / (f32) (segments - 1);
    } else {
        ctx.segments = 1;
        ctx.step = 1.0f;
    }
    hit = hits;
    hitCount = 0;
    table = g_worldCollisionElementTable.entries;
    count = g_worldCollisionElementTable.count;
    for (i = 0; i < count; i++) {
        rect.x = table[i].rect->x - ray->motion.sweepExtentLast;
        rect.y = table[i].rect->y - ray->motion.sweepExtentLast;
        rect.z = table[i].rect->z + ray->motion.sweepExtentLast;
        rect.w = table[i].rect->w + ray->motion.sweepExtentLast;
        if (ray->motion.horizontalBounds[0] < rect.z && rect.x < ray->motion.horizontalBounds[2] &&
            ray->motion.horizontalBounds[1] < rect.w && rect.y < ray->motion.horizontalBounds[3] && CCollision_IntersectSegmentRectangle(ray, &rect, &t) != 0) {
            model = SetN64_GetPackSection(*table[i].resource, 0);
            remaining = model->count;
            element = model->elements;
            while (--remaining != -1) {
                if (hitCount >= 128) {
                    break;
                }
                if (!(element->flags & 0x10)) {
                    box.min.x = element->box.min.x - ray->motion.sweepExtentLast;
                    box.min.y = element->box.min.y - ray->motion.sweepExtentLast;
                    box.min.z = element->box.min.z - ray->motion.sweepExtentLast;
                    box.max.x = element->box.max.x + ray->motion.sweepExtentLast;
                    box.max.y = element->box.max.y + ray->motion.sweepExtentLast;
                    box.max.z = element->box.max.z + ray->motion.sweepExtentLast;
                    if (box.min.x < ray->motion.boundsMax.x && ray->motion.boundsMin.x < box.max.x &&
                        box.min.z < ray->motion.boundsMax.z && ray->motion.boundsMin.z < box.max.z &&
                        box.min.y < ray->motion.boundsMax.y && ray->motion.boundsMin.y < box.max.y &&
                        CCollision_IntersectSegmentBox(ray, &box, &t) != 0) {
                        hitCount++;
                        hit->element = element;
                        hit->t = t;
                        hit++;
                    }
                }
                element++;
            }
        }
    }
    if (hitCount != 0) {
        Graphu64_ComputeViewMatrix(&ctx.matrix, start, end, &g_collisionTraceViewUpVector);
        PpDecom_QuickSortRecords((char *) hits, hitCount, sizeof(Hit8), CPolyCollision_CompareSortedHits, CPolyCollision_SwapSortedHits);
        hit = hits;
        for (j = 0; j < hitCount; j++, hit++) {
            if (!(hit->t < ray->motion.blend)) {
                break;
            }
            element = hit->element;
            ctx.element = element;
            ctx.kind = Barrel_GetImpactSlot(element);
            if (ctx.kind == 9) {
                ctx.isKind9 = 1;
            } else {
                ctx.isKind9 = 0;
            }
            CPolyCollision_TraceElementMesh(&ctx);
        }
    }
}

/* POLYCOL_TRACEMESHTRIANGLE.CPP */

/**
 * Traces the triangles of one mesh display list against the context's ray.
 *
 * @behavior Reads the mesh flags from section 0 into the context and runs the commands of section 1 until ENDDL. VTX transforms vertices into trace space and computes clip bits; TRI1 and TRI2 trace each triangle not outside one common clip plane, and trace it again with reversed winding when flag 4 is set or the context kind is 1, 7 or 8.
 * @param context Trace context with the ray, transform, vertex base and kind set.
 * @param resource Display list pack holding the flags and command sections.
 * @hazard Vertex slots come from the command words and index a 32-entry stack array without a check.
 */
void PolyCol_TraceMeshDisplayList(ContextB0 *context, void *resource) {
    CollisionVertex vertices[32];
    CollisionVertex *triangle[3];
    CVector3 point;
    CollisionVertex *saved;
    CollisionVertex *vertex;
    u32 *flags;
    u32 *commands = resource;
    u8 opcode;
    s32 reverse;
    s32 count;
    s16 *source;
    Ray180 *ray;
    flags = SetN64_GetPackSection(commands, 0);
    ray = context->ray;
    context->flags = *flags;
    reverse = *flags & 4;
    switch (context->kind) {
    case 1:
    case 7:
    case 8:
        reverse = 1;
        break;
    }
    commands = SetN64_GetPackSection(commands, 1);
    do {
        opcode = ((u8 *)commands)[COMMAND_HIGH];
        switch (opcode) {
        case MESH_CMD_TRI2:
            TRACE_TRIANGLE(context, vertices, triangle, commands + 1, reverse, saved);
/* fall through */
        case MESH_CMD_TRI1:
            TRACE_TRIANGLE(context, vertices, triangle, commands, reverse, saved);
            break;
        case MESH_CMD_VTX:
/* Segmented address of the first 16-byte model vertex, count, and the last slot it loads. */
            source = (s16 *)((commands[1] & 0xFFFFFF) + (u32)context->vertices);
            count = (commands[0] >> 12) & 0xFF;
            vertex = &vertices[((commands[0] & 0xFE) >> 1) - count];
            do {
                vertex->position = source;
                point.x = source[0];
                point.y = source[1];
                point.z = source[2];
                vertex->x = context->transform.m[0][0] * point.x + context->transform.m[1][0] * point.y +
                    context->transform.m[2][0] * point.z + context->transform.m[3][0];
                vertex->clipFlags = Clip_AxisOutside(&vertex->x, &ray->motion.sweepExtentLast, 0);
                vertex->y = context->transform.m[0][1] * point.x + context->transform.m[1][1] * point.y +
                    context->transform.m[2][1] * point.z + context->transform.m[3][1];
                vertex->clipFlags |= Clip_AxisOutside(&vertex->y, &ray->motion.sweepExtentLast, 2);
                vertex->z = context->transform.m[0][2] * point.x + context->transform.m[1][2] * point.y +
                    context->transform.m[2][2] * point.z + context->transform.m[3][2];
                vertex->clipFlags |= Clip_BeyondPositive(&vertex->z, &ray->motion.sweepExtentLast) << 4;
                vertex->clipFlags |= Clip_BeyondNegative(&vertex->z, &context->reach) << 5;
                source += 8;
                vertex++;
                count--;
            } while (count != 0);
            break;
        }
        commands += 2;
    } while (opcode != MESH_CMD_ENDDL);
}

/**
 * Classifies one front-facing mesh triangle and tests the context's ray against it.
 *
 * @behavior Returns for a triangle wound away in trace space, else builds its world polygon. Kinds 1, 7 and 8 need surface flag 8 without 0x80000 and are tested as type 6 and, raised by the ray height unless vertical, type 5 polygons. Other kinds become wall, ground or ceiling polygons by their normal and are tested as a segment, or swept at each context offset when the ray has a radius.
 * @param mesh Trace context with the ray, element, kind, flags and sweep steps.
 * @param points Three transformed vertices, in winding order.
 * @note In a swept test, ground is tried only at the first (lowest) offset and ceilings only at the last; walls are tried at every offset. With a single offset, ceilings are skipped.
 */
void PolyCol_TraceMeshTriangle(ContextB0 *mesh,CollisionVertex **points) {
    CVector3 vertex;
    CVector3 edgeA;
    CVector3 edgeB;
    Polygon polygon;
    CVector3 offset;
    CCollisionInfo2_t *surface;
    CapsuleSweep *ray;
    s32 i;
    s32 byteOffset;
    s32 sideType;
    CollisionVertex **cursor;
    Polygon *base;
    f32 shift;
    f32 px=points[1]->x;
    f32 p0x=points[0]->x;
    f32 py=points[1]->y;
    if (0.0f <= (px-p0x)*(points[2]->y-py) - (py-points[0]->y)*(points[2]->x-px)) return;
    i=0;
    base=&polygon;
    byteOffset=offsetof(Polygon, vertices);
    cursor=points;
    ray=mesh->ray;
    polygon.vertexCount=3;
    do {
        s16 *position=(*cursor)->position;
        vertex.x=(f32)position[0];
        vertex.y=(f32)position[1];
        vertex.z=(f32)position[2];
        Graphu64_TransformPoint(&mesh->element->transform,&vertex,(char *)base+byteOffset);
        byteOffset+=(s32)sizeof(polygon.vertices[0]);
        cursor++;
        i++;
    } while(i<3);
    Graphu64_SubtractVectors(&edgeA,&polygon.vertices[1],&polygon.vertices[0]);
    Graphu64_SubtractVectors(&edgeB,&polygon.vertices[2],&polygon.vertices[1]);
    Graphu64_CrossVectors(&polygon.normal,&edgeB,&edgeA);
    Graphu64_NormalizeVec3(&polygon.normal);
    surface=ray->surface;
    polygon.input=mesh->element;
    polygon.index=-1;
    polygon.category=mesh->kind;
    polygon.flags=mesh->flags;
    switch(mesh->kind) {
    case 1: case 7: case 8: {
            if(!(surface->dwFlags&8)) return;
            if(surface->dwFlags&0x80000) return;
            polygon.type=6;
            polygon.response=surface->WaterFriction;
            polygon.kind=7;
            CCollision_TestSegmentPolygon(ray,&polygon,1);
            polygon.type=5;
            polygon.kind=(surface->dwFlags&0x100000)?7:surface->GroundBehavior;
            if(polygon.normal.y!=0.0f) shift=ray->scaledSweepReach;
            else shift=0.0f;
            i=0;
            do {
                polygon.vertices[i].y += shift;
                i++;
            } while(i<3);
            break;
        }
    default: {
            if(polygon.normal.y<0.0f) {
                if(-polygon.normal.y<g_collisionDownwardNormalThreshold) goto flatFace;
            } else if(polygon.normal.y<g_collisionUpwardNormalThreshold) {
                flatFace:
                polygon.type=((ray->flags&0x1000) || !(mesh->flags&0x10000000)) ? 3 : 4;
                polygon.response=0.0f;
                polygon.kind=surface->WallBehavior;
                goto dispatch;
            }
            sideType=2;
            if(!(polygon.normal.y<0.0f)) sideType=1;
            polygon.type=sideType;
            polygon.response=surface->GroundFriction;
            polygon.kind=surface->GroundBehavior;
            break;
        }
    }
    dispatch:
    if((u32)(polygon.type-5)<2) {
        CCollision_TestOffsetPolygon(ray,0,ray->sweepExtentFirst,&polygon,1);
    } else if(ray->sweepExtentFirst==0.0f && ray->radius==0.0f) {
        CCollision_TestSegmentPolygon(ray,&polygon,1);
    } else {
        offset.x=0.0f;
        offset.y=ray->sweepExtentFirst;
        offset.z=0.0f;
        i=mesh->segments;
        while(--i!=-1) {
            if(i==mesh->segments-1) {
                if(polygon.type==2) goto skipSweep;
                goto sweep;
            } else if(i==0) {
                if(polygon.type==1) goto skipSweep;
                goto sweep;
            } else if((u32)(polygon.type-1)>=2) {
                sweep:
                CCollision_TestOffsetPolygon(ray,&offset,ray->sweepExtentFirst,&polygon,1);
            }
            skipSweep:
            offset.y+=mesh->step;
        }
    }
}

/* CPOLYCOLLISION_TRACECEILINGTRIANGLE.CPP */

/**
 * Swaps two collision hit records.
 *
 * @behavior Exchanges the whole contents of the two records in memory.
 * @param leftHit First record.
 * @param rightHit Second record.
 */
void CPolyCollision_SwapHits(Hit8 *leftHit, Hit8 *rightHit) {
    Hit8 temporary = *leftHit;
    *leftHit = *rightHit;
    *rightHit = temporary;
}

/**
 * Orders two collision hits by their fraction along the ray.
 *
 * @behavior Reads both fractions and writes nothing.
 * @param a First hit.
 * @param b Second hit.
 * @return -1 when a's fraction is below b's, otherwise 1, including when they are equal.
 */
s32 CPolyCollision_CompareHitFractions(Hit8 *a, Hit8 *b) {
    s32 order;
    order = 1;
    if ((a->t) < (b->t)) {
        order = -1;
    }
    return order;
}

/**
 * Traces every display list of the current collision element's mesh.
 *
 * @behavior Does nothing when the element has no mesh resource. Otherwise it writes the combined element and view transform and the vertex base (section 0) into the context, then traces each display list in section 2.
 * @param contextAddress Trace context with the element, ray, view matrix and kind set.
 */
void CPolyCollision_TraceElementMesh(void *contextAddress) {
    void *collisionElement;
    void **meshResource;
    void *meshData;
    s32 *displayListTable;
    s32 displayListCount;
    s32 index;

    collisionElement = ((ContextB0 *)contextAddress)->element;
    meshResource = ((ElementE8 *)collisionElement)->resource;
    if (meshResource != 0) {
        Graphu64_MultiplyAffineMatrices(&((ContextB0 *)contextAddress)->transform, &((ElementE8 *)collisionElement)->transform, &((ContextB0 *)contextAddress)->matrix);
        meshData = *meshResource;
        ((ContextB0 *)contextAddress)->vertices = SetN64_GetPackSection(meshData, 0);
        displayListTable = SetN64_GetPackSection(meshData, 2);
        displayListCount = *displayListTable;
        index = 0;
        if (displayListCount > 0) {
            do {
                PolyCol_TraceMeshDisplayList(contextAddress, SetN64_GetPackSection((void *) displayListTable, index));
                index += 1;
            } while (index < displayListCount);
        }
    }
}

/**
 * Tests an actor's ray against its current triangle at the triangle's ceiling heights, as a type 5 surface.
 *
 * @behavior Requires triangle data with a model record, and surface flag 8 without 0x100000. It builds the triangle from the three ceiling heights raised by the actor height and, when the normal points up by more than 0.1, runs the segment test, which records a nearer hit.
 * @param actor Moving actor record with its triangle data, surface flags and height.
 */
void CPolyCollision_TraceCeilingTriangle(ActorB0 *actor) {
    SurfaceHit query;
    u8 *data;
    CCollisionInfo2_t *settings;
    void *resource;
    s32 i;
    f32 height;

    data = actor->motion.floorPolygon;
    settings = actor->motion.surface;
    if (data != 0) {
        resource = Scene_GetModelRecordByIndexPointer(&g_world, (u16 *)data);
        if (resource != 0) {
            if ((settings->dwFlags & 8) != 0) {
                if ((settings->dwFlags & 0x100000) == 0) {
                    query.vertexCount = 3;
                    for (i = 0; i < 3; i++) {
                        query.vertices[2 - i].x = ((CollisionBuildTriangle *)data)->fields.v[i]->x;
                        query.vertices[2 - i].y = ((CollisionBuildTriangle *)data)->fields.v[i]->ceiling +
                            actor->motion.scaledSweepReach;
                        query.vertices[2 - i].z = ((CollisionBuildTriangle *)data)->fields.v[i]->z;
                    }
                    CPlane_BuildTriangleNormal(&query);
                    height = query.normal.y;
                    if ((0.10000000149011612f) < height) {
                        query.type = 5;
                        query.response = settings->WaterFriction;
                        query.kind = settings->GroundBehavior;
                        query.input = 0;
                        query.index = -1;
                        query.flags = 0;
                        if ((((struct RegionSet *)resource)->flags & 0x400000) != 0) {
                            query.category = 7;
                        } else if ((((struct RegionSet *)resource)->flags2 & 0x80) != 0) {
                            query.category = 8;
                        } else {
                            query.category = 1;
                        }
                        CCollision_TestSegmentPolygon(actor, &query, 1);
                    }
                }
            }
        }
    }
}

#if defined(VERSION_DE)
float k_CpolycollisionTraceceilingtriangleConstants[3] = {
    -0.7071f, 204.79999f, 1.0f,
};
#endif

/* POLYCOL.CPP */

#if !(defined(VERSION_US_REV1))
/* This linker label backs the two threshold aliases on earlier builds. */
const float k_PolycolEncodedBytes[2] = {
    0.7f, 0.7f,
};
#endif

#if defined(VERSION_US_REV1)
const float k_Polycol[2] = {
    0.7f, 0.7f,
};
#endif
