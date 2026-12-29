#ifndef AI_NAV_FARTHEST_H
#define AI_NAV_FARTHEST_H
#include "types.h"
#include "Common/small_records.h"

struct Link;
/**
 * A link between two navigation nodes.
 * @behavior A computer player may walk from one node to the other by this link, and the type says how it may be used.
 */
struct Link {
    unsigned short from;
    unsigned short to;
    unsigned char type;
};
typedef struct Link Link;

#include "Common/self.h"
#include "Ai/source.h"
#include "Common/ai_behaviour_types.h"
#include "Common/navigation_node_and_route_views.h"
#include "Common/objb.h"
struct CloseAttackActor;
struct ObjNavComputeScaledPointCentroid;
struct ObjNavFindSpecialLinkedCandidate;
struct AiController;

#endif
