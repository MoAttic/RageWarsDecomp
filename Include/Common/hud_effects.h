#ifndef COMMON_HUD_EFFECTS_H
#define COMMON_HUD_EFFECTS_H
#include "types.h"
#include "Common/vector.h"
typedef struct RibbonActor RibbonActor;
typedef struct COverlay COverlay;
struct MarkerItemMenuRestoreBootMemory;

/**
 * Text of the warm boot marker.
 * @behavior The boot memory restore MUST compare this text to tell a warm boot from a cold one.
 */
struct MarkerItemMenuRestoreBootMemory {
    char text[15]; /* marker string with its terminator */
};

struct MarkerItemMenuRestoreBootMemory;
typedef struct MarkerItemMenuRestoreBootMemory MarkerItemMenuRestoreBootMemory;

/**
 * Short effect list without the relative link offsets of an intrusive list.
 * @behavior Effect code MUST keep the head, tail and count consistent with the linked entries.
 */
typedef struct EffectList {
    void *head; /* first entry, or null when empty */
    void *tail; /* last entry, or null when empty */
    s32 count; /* number of linked entries */
} EffectList;

/**
 * Fixed set of effect entries split by use.
 * @behavior Every entry of a pool MUST sit on exactly one of the two lists.
 */
typedef struct EffectPool {
    EffectList free; /* entries available for reuse */
    EffectList used; /* entries currently live */
} EffectPool;

/**
 * On screen overlay widget that moves toward a target under a script.
 * @behavior The mover update MUST advance the script, position and alpha once per frame while the widget is active.
 */
struct COverlay {
    s32 active; /* nonzero while the widget is updated and drawn */
    s32 *script; /* next mover script word, or null when no script runs */
    s32 state; /* current script operation */
    s32 wait; /* frames or ticks the script still waits */
    f32 x; /* screen position */
    f32 y; /* screen position, vertical */
    f32 targetX; /* position the widget moves toward */
    f32 targetY; /* target position, vertical */
    f32 velX; /* velocity per step */
    f32 velY; /* vertical velocity */
    f32 accelX; /* velocity change per step */
    f32 accelY; /* vertical acceleration */
    f32 rate; /* step scale of the motion */
    f32 alpha; /* 0x34: overall opacity of the widget */
    union {
        s32 handle; /* +0x38: resource widgets */
        s32 fill;   /* +0x38: displayed amount for status bars */
    };
};

struct Bar;

/**
 * HUD status bar built on a moving overlay.
 * @behavior The displayed fill SHOULD approach the target value while the bar is enabled.
 */
struct Bar {
    struct COverlay mover; /* position, alpha and displayed fill */
    void *label; /* caption drawn with the bar */
    s32 enabled; /* 0x40 */
    s32 target; /* amount the fill moves toward */
};

struct Bar;
typedef struct Bar Bar;

/**
 * Linked entry that calls a function at a fixed interval.
 * @behavior The effect update MUST call the callback when the countdown expires, until no calls remain.
 */
typedef struct EffectTimer {
    struct EffectTimer *previous; /* previous pool entry */
    struct EffectTimer *next; /* next pool entry */
    union {
        f32 remainingTime; /* seconds until the next call */
        s32 countdown; /* same word, cleared as an integer when scheduled */
    };
    f32 interval; /* seconds between calls */
    s32 remainingCalls; /* calls left before the entry is freed */
    s32 callbackData; /* argument passed to the callback */
    void (*callback)(void *); /* function called on expiry */
} EffectTimer;

struct Shared_Particle;
typedef struct RibbonSegment RibbonSegment;

/**
 * One segment of a ribbon trail, stride 0xB8.
 * @behavior A segment MUST be drawn only while its remaining lifetime is positive.
 */
struct RibbonSegment {
    struct RibbonSegment *previous; /* older segment of the trail */
    struct RibbonSegment *next; /* newer segment of the trail */
    f32 remainingLifetime; /* lifetime left, taken from the track when appended */
    s32 reservedWord; /* not read by the ribbon code */
    CVector3 position; /* world position */
    CVector3 scale; /* scale sampled from the source matrix */
    Mtx matrices[2]; /* +0x28, +0x68: double-buffered transforms */
    f32 fraction; /* +0xA8: share of the trail length at this segment */
    union {
        f32 length; /* +0xAC: distance along the trail */
        s32 lengthWord; /* same word, initialized as an integer */
    };
    struct Shared_Particle *attachedEntity; /* +0xB0: particle carrying the segment, or -1 once detached */
};

struct RibbonSegment;
struct CROMSwoosh_t;
struct Key;

/**
 * Ribbon trail of 0x54 bytes from the HUD ribbon pool.
 * @behavior A ribbon MUST be drawn only with at least two points, ordered by the sign of its layer.
 */
struct RibbonActor {
    struct RibbonActor *previous; /* previous pool entry */
    struct RibbonActor *next; /* 0x4 */
    struct CROMSwoosh_t *track; /* swoosh definition the trail follows */
    struct Key *first; /* first key of the track */
    struct Key *second; /* second key of the track */
    union {
        s32 model; /* 0x14 */
        s32 textureWords[2]; /* 0x14, 0x18: located texture resource */
    };
    void *object; /* 0x1C: attached actor, or null once detached */
    s32 contextId; /* 0x20: particle type that owns the ribbon, or -1 */
    f32 time; /* time the ribbon has run */
    union {
        f32 phase; /* texture animation phase */
        s32 phaseWord; /* same word, initialized as an integer */
    };
    union {
        f32 endpoint; /* 0x2C: frame count of the texture animation */
        s32 endpointWord; /* same word as an integer */
    };
    union {
        f32 frame; /* 0x30: current animation frame */
        s32 frameWord; /* same word as an integer */
    };
    s32 layer; /* 0x34: negative layers draw first, positive second */
    s32 cached_frame; /* 0x38: chosen random frame, or -1 before the choice */
    u32 flags; /* bits 1 and 2 pick the attached object type, bit 4 keeps scale instead of matrices */
    struct RibbonSegment *tail; /* newest segment */
    struct RibbonSegment *clock; /* segment the draw walk starts from */
    s32 pointCount; /* 0x48: drawn once it has two points */
    union {
        f32 length; /* total trail length */
        s32 lengthWord; /* same word as an integer */
    };
    s32 retries; /* 0x50: reset when a segment is appended */
};

typedef struct ProjectedMarkTransform ProjectedMarkTransform;

/**
 * Fixed point matrix of a projected mark.
 * @behavior Code MAY read the integer translation from row three to cull the mark without converting the matrix.
 */
struct ProjectedMarkTransform {
    union {
        Mtx matrix; /* matrix passed to the display list */
        struct {
            s16 integerPart[4][4]; /* integer halves of the elements */
            u16 fractionPart[4][4]; /* fraction halves of the elements */
        } fixed; /* the two halves of the same matrix */
    };
};

typedef struct ProjectedMark ProjectedMark;

/**
 * Projected impact mark kept in a surface cell list.
 * @behavior A mark MUST stay on one cell list or the free record list.
 */
struct ProjectedMark {
    struct ProjectedMark *previous; /* previous mark on the list */
    struct ProjectedMark *next; /* next mark on the list */
    ProjectedMarkTransform transform; /* placement of the mark quad */
    s32 owner; /* 0x48: actor whose projected effect this is */
};

/**
 * Storage for every HUD ribbon effect, timer and projected mark.
 * @behavior The pools MUST be initialized before any ribbon, timer or mark is requested.
 */
typedef struct RibbonWorld {
    Gfx *displayList; /* +0x0: cached ribbon display list */
    s32 unusedAfterDisplayList; /* not read by the ribbon code */
    Vtx vertices[2][300]; /* +0x8: double-buffered ribbon vertex arena */
    s32 remaining; /* +0x2588: vertices left in the current arena */
    Vtx *next; /* +0x258C: next free vertex */
    RibbonSegment actors[96]; /* +0x2590: segment storage */
    EffectList actorList; /* +0x6A90: free segments */
    struct RibbonActor shapePool[32]; /* +0x6A9C: ribbon storage */
    EffectPool pool; /* +0x751C: free and used ribbons */
    EffectTimer tailPool[3]; /* +0x7534: timer storage */
    EffectPool timers; /* +0x7588: free and used timers */
    ProjectedMark records[100]; /* +0x75A0: mark storage */
    IntrusiveList cells[10]; /* +0x94E0: marks per surface index */
    IntrusiveList recordList; /* +0x95A8: free marks */
} RibbonWorld;


struct Hud;

/**
 * HUD allocation shared by the session and the tutorial.
 * @behavior The character tables and ribbon pools MUST be reset before the HUD draws.
 */
struct Hud {
    Bar bars[2]; /* +0x0: the two status bars */
    s32 words[4]; /* +0x90: reset by Hud_ResetHudCharTables */
    s32 envR; /* +0xA0: environment color of HUD text */
    s32 envG; /* environment green */
    s32 envB; /* environment blue */
    s32 primR; /* +0xAC: primitive color of HUD text */
    s32 primG; /* primitive green */
    s32 primB; /* primitive blue */
    f32 width; /* +0xB8: glyph scale */
    f32 height; /* vertical glyph scale */
    s32 shadowX; /* +0xC0: text shadow offset */
    s32 shadowY; /* vertical shadow offset */
    unsigned char glyphLookup[256]; /* +0xC8: character code to glyph */
    unsigned char alternateGlyphLookup[256]; /* +0x1C8: glyphs of the second font */
    RibbonWorld actors; /* +0x2C8: Hud_InitializeWorldActorPools */
};
/* Both session and tutorial HUDs use these allocation owners. */
struct RibbonWorld;
void Hud_InitializeWorldActorPools(struct RibbonWorld *world);
struct Hud;
void Hud_ResetHudCharTables(struct Hud *hud);
struct Hud;
void Hud_StartPanelMovers(struct Hud *panel);




struct CItem;





struct CItem;
typedef struct CItem CItem;







extern float g_spriteExtentAndUnitConstants;



struct CItem;

/**
 * One slot of the toggle item menu.
 * @behavior A slot MUST be drawn only while active and either switched on or still in transition.
 */
struct CItem {
    int active; /* nonzero while the slot is in use */
    int state; /* nonzero while the item is switched on */
    s32 resource; /* value the owner stored with the item */
    u8 key; /* identifies the item when it is set again */
    unsigned char generation; /* cleared whenever the slot is set */
    s32 imageResource; /* icon image resource */
    s32 imageFrameOrTextureHandle; /* frame of the icon image */
    short transitionStep; /* -5 to 5: positive while switching on, negative while switching off */
    int transitionFrame; /* menu frame count when the item was switched on */
    f32 value; /* live value of the item */
    s32 extra; /* live extra word of the item */
    f32 restoreValue; /* value restored when switched on */
    s32 restoreExtra; /* extra word restored when switched on */
    s32 selectCallbackAddress; /* called on selection, 0 for a plain toggle */
    s32 updateCallbackOrTextureId; /* called each frame while on; 0 result switches the item off */
};


















extern float g_impactMarkScaleConstants; /* impact mark scale constants, indexed by the readers in FX_SPAWNIMPACTMARK.CPP */




struct Hud;
typedef struct Hud Hud;
















extern float g_attachedTransformModelScale;

extern float g_childTransformAlternateScale;

struct CItemMenu_t;
typedef struct CItemMenu_t CItemMenu;






extern float g_childTransformDefaultScale;




struct CItemMenu_t;

/**
 * Four slot toggle menu of a player.
 * @behavior The menu MUST step from closed through opening, open and closing as the toggle button is held and released.
 */
struct CItemMenu_t {
    unsigned char active; /* 0 closed, 1 opening, 2 open, 3 closing */
    unsigned char m_ModePos; /* opening progress from 0 to 5 */
    CItem entries[4]; /* the item slots */
    u16 m_LastItemPos; /* selected slot, 0 to 3 */
    short m_ItemAlphaFade; /* highlight pulse from -5 to 4 */
    int m_FrameCount; /* frames the menu has been updated */
};



extern float g_attachedTransformDefaultScale;





#endif
