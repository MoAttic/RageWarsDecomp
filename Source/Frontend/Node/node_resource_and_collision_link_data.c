#include "Data/Ovl4dat/k_noderesourceandcollisionlinkencodedwords_noderesourceandcollisionlinkdata.h"


#if defined(VERSION_EU_X)
#include "Frontend/frontend_address_symbols.h"
/* The retained resource link ends at the next function.
 * The two trailing words have no evidenced consumer semantics. */
typedef struct NodeResourceLinkTail {
    const char *resource;
    u32 retainedWords[2];
} NodeResourceLinkTail;
typedef char NodeResourceLinkTailSize[(sizeof(NodeResourceLinkTail) == 12) ? 1 : -1];
NodeResourceLinkTail g_nodeResourceLinkTailEuX = {
    g_cheatModeActivatedMessageTableEuX + 8, { 128, 1 },
};
#endif
