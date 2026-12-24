#ifndef COMMON_PLAYER_JOIN_REQUESTS_H
#define COMMON_PLAYER_JOIN_REQUESTS_H
#include "types.h"
#include "Common/runtime_declarations.h"
#include "Common/resident_event_handler.h"
#include "Join/join_cyclejoinrequestrank.h"
struct RequestDrawPair;
extern s32 Join_CountOpenPlayerSlots(void);



extern s32 Key_FindKeyIndex(s32 key);

extern void Join_SeatJoinRequests(void);


extern s32 Join_ScoreJoinRequestEntries(void);

struct PlayerJoinRequestEntry;
/**
 * One pending request for a computer player, with the choices the request menu edits.
 * @behavior Holds what is copied into a player slot when the match is seated. A negative id marks an empty request.
 */
struct PlayerJoinRequestEntry {
    /** Character id of the request. @behavior A negative id MUST mark an empty request. */
    s32 id; /* +0x00 */
    /** Difficulty row of the character list. @behavior MUST be seated as the player team. */
    s32 variant; /* +0x04 */
    /** Index of the draw pair. @behavior MUST be seated as the player rank. */
    s32 rank; /* +0x08 */
    /** Player variant of the request. @behavior MUST be seated as the player variant. */
    s32 seatVariant; /* +0x0C */
    /** Name of the requested player. @behavior MUST be a terminated string. */
    char name[12]; /* +0x10 */
};
/* g_joinRequestEntries: the three join requests the request menus edit and Join_SeatJoinRequests seats. */
extern struct PlayerJoinRequestEntry g_joinRequestEntries[3];





/**
 * A pair of image values that the join request rows show for one rank.
 * @behavior Gives the two images of a request row, looked up by the request's rank.
 */
typedef struct RequestDrawPair {
    /** Image of the first value widget. @behavior The request row MUST show it for its rank. */
    s32 first; /* +0x0 */
    /** Image of the second value widget. @behavior The request row MUST show it for its rank. */
    s32 second; /* +0x4 */
} RequestDrawPair;
extern s32 Join_FindJoinModelIndex(s32, s32);
extern struct RequestDrawPair g_joinRequestDrawPairs[];

/**
 * The course options screen, which also lists the join requests on its three rows.
 * @behavior Holds the screen's course tree, row widgets and the selected row that the join request menus edit.
 */
struct CourseOptionsScreen {
    /** Course tree this screen was built for. @behavior Widget lookups MUST start here. */
    void *handle; /* +0x00 */
    /** Overlay node reported for that tree. @behavior MUST come from the slot overlay of the handle. */
    s32 mode; /* +0x04 */
    /** The three option rows. @behavior Join requests MUST be drawn into the row of the same index. */
    void *rows[3]; /* +0x08 */
    /** Row a join request edits. @behavior MUST stay within the three rows. */
    s32 selection; /* +0x14 */
    /** Frames left in the current transition. @behavior MUST count down before the screen advances. */
    s32 timer; /* +0x18 */
    /** Highest row in use. @behavior Rows past it MUST be hidden. */
    s32 step; /* +0x1C */
};
extern struct CourseOptionsScreen *g_courseOptionsScreen;
extern s32 Menu_GetPreviousScreenOwner(s32);
extern void Join_UpdateJoinRequestDisplay(s32);
#endif
