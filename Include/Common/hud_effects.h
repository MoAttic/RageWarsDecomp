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
    /** Marker string with its terminator. */
    char text[15];
};

struct MarkerItemMenuRestoreBootMemory;
typedef struct MarkerItemMenuRestoreBootMemory MarkerItemMenuRestoreBootMemory;

/**
 * Short effect list without the relative link offsets of an intrusive list.
 * @behavior Effect code MUST keep the head, tail and count consistent with the linked entries.
 */
typedef struct EffectList {
    /** First entry, or null when empty. */
    void *head;
    /** Last entry, or null when empty. */
    void *tail;
    /** Number of linked entries. */
    s32 count;
} EffectList;

/**
 * Fixed set of effect entries split by use.
 * @behavior Every entry of a pool MUST sit on exactly one of the two lists.
 */
typedef struct EffectPool {
    /** Entries available for reuse. */
    EffectList free;
    /** Entries currently live. */
    EffectList used;
} EffectPool;

/**
 * On screen overlay widget that moves toward a target under a script.
 * @behavior The mover update MUST advance the script, position and alpha once per frame while the widget is active.
 */
struct COverlay {
    /** Nonzero while the widget is updated and drawn. */
    s32 active;
    /** Next mover script word, or null when no script runs. */
    s32 *script;
    /** Current script operation. */
    s32 state;
    /** Frames or ticks the script still waits. */
    s32 wait;
    /** Screen position. */
    f32 x;
    /** Screen position, vertical. */
    f32 y;
    /** Position the widget moves toward. */
    f32 targetX;
    /** Target position, vertical. */
    f32 targetY;
    /** Velocity per step. */
    f32 velX;
    /** Vertical velocity. */
    f32 velY;
    /** Velocity change per step. */
    f32 accelX;
    /** Vertical acceleration. */
    f32 accelY;
    /** Step scale of the motion. */
    f32 rate;
    /** Overall opacity of the widget. */
    f32 alpha;
    union {
        /** Resource widgets. */
        s32 handle;
        /** Displayed amount for status bars. */
        s32 fill;
    };
};

struct Bar;

/**
 * HUD status bar built on a moving overlay.
 * @behavior The displayed fill SHOULD approach the target value while the bar is enabled.
 */
struct Bar {
    /** Position, alpha and displayed fill. */
    struct COverlay mover;
    /** Caption drawn with the bar. */
    void *label;
    /** Nonzero while the bar is enabled. */
    s32 enabled;
    /** Amount the fill moves toward. */
    s32 target;
};

struct Bar;
typedef struct Bar Bar;

/**
 * Linked entry that calls a function at a fixed interval.
 * @behavior The effect update MUST call the callback when the countdown expires, until no calls remain.
 */
typedef struct EffectTimer {
    /** Previous pool entry. */
    struct EffectTimer *previous;
    /** Next pool entry. */
    struct EffectTimer *next;
    union {
        /** Seconds until the next call. */
        f32 remainingTime;
        /** Same word, cleared as an integer when scheduled. */
        s32 countdown;
    };
    /** Seconds between calls. */
    f32 interval;
    /** Calls left before the entry is freed. */
    s32 remainingCalls;
    /** Argument passed to the callback. */
    s32 callbackData;
    /** Function called on expiry. */
    void (*callback)(void *);
} EffectTimer;

struct Shared_Particle;
typedef struct RibbonSegment RibbonSegment;

/**
 * One segment of a ribbon trail, stride 0xB8.
 * @behavior A segment MUST be drawn only while its remaining lifetime is positive.
 */
struct RibbonSegment {
    /** Older segment of the trail. */
    struct RibbonSegment *previous;
    /** Newer segment of the trail. */
    struct RibbonSegment *next;
    /** Lifetime left, taken from the track when appended. */
    f32 remainingLifetime;
    char pad0C[0x10 - 0xC];
    /** World position. */
    CVector3 position;
    /** Scale sampled from the source matrix. */
    CVector3 scale;
    /** Double-buffered transforms. */
    Mtx matrices[2];
    /** Share of the trail length at this segment. */
    f32 fraction;
    union {
        /** Distance along the trail. */
        f32 length;
        /** Same word, initialized as an integer. */
        s32 lengthWord;
    };
    /** Particle carrying the segment, or -1 once detached. */
    struct Shared_Particle *attachedEntity;
};

struct RibbonSegment;
struct CROMSwoosh_t;
struct Key;

/**
 * Ribbon trail of 0x54 bytes from the HUD ribbon pool.
 * @behavior A ribbon MUST be drawn only with at least two points, ordered by the sign of its layer.
 */
struct RibbonActor {
    /** Previous pool entry. */
    struct RibbonActor *previous;
    /** Next pool entry. */
    struct RibbonActor *next;
    /** Swoosh definition the trail follows. */
    struct CROMSwoosh_t *track;
    /** First key of the track. */
    struct Key *first;
    /** Second key of the track. */
    struct Key *second;
    union {
        /** Texture resource id of the trail. */
        s32 model;
        /** The two words of the located texture resource. */
        s32 textureWords[2];
    };
    /** Attached actor, or null once detached. */
    void *object;
    /** Particle type that owns the ribbon, or -1. */
    s32 contextId;
    /** Time the ribbon has run. */
    f32 time;
    union {
        /** Texture animation phase. */
        f32 phase;
        /** Same word, initialized as an integer. */
        s32 phaseWord;
    };
    union {
        /** Frame count of the texture animation. */
        f32 endpoint;
        /** Same word as an integer. */
        s32 endpointWord;
    };
    union {
        /** Current animation frame. */
        f32 frame;
        /** Same word as an integer. */
        s32 frameWord;
    };
    /** Negative layers draw first, positive second. */
    s32 layer;
    /** Chosen random frame, or -1 before the choice. */
    s32 cached_frame;
    /** Bits 1 and 2 pick the attached object type, bit 4 keeps scale instead of matrices. */
    u32 flags;
    /** Newest segment. */
    struct RibbonSegment *tail;
    /** Segment the draw walk starts from. */
    struct RibbonSegment *clock;
    /** Drawn once it has two points. */
    s32 pointCount;
    union {
        /** Total trail length. */
        f32 length;
        /** Same word as an integer. */
        s32 lengthWord;
    };
    /** Reset when a segment is appended. */
    s32 retries;
};

typedef struct ProjectedMarkTransform ProjectedMarkTransform;

/**
 * Fixed point matrix of a projected mark.
 * @behavior Code MAY read the integer translation from row three to cull the mark without converting the matrix.
 */
struct ProjectedMarkTransform {
    union {
        /** Matrix passed to the display list. */
        Mtx matrix;
        struct {
            /** Integer halves of the elements. */
            s16 integerPart[4][4];
            /** Fraction halves of the elements. */
            u16 fractionPart[4][4];
        } fixed; /* the two halves of the same matrix */
    };
};

typedef struct ProjectedMark ProjectedMark;

/**
 * Projected impact mark kept in a surface cell list.
 * @behavior A mark MUST stay on one cell list or the free record list.
 */
struct ProjectedMark {
    /** Previous mark on the list. */
    struct ProjectedMark *previous;
    /** Next mark on the list. */
    struct ProjectedMark *next;
    /** Placement of the mark quad. */
    ProjectedMarkTransform transform;
    /** Actor whose projected effect this is. */
    void *owner;
};

/**
 * Storage for every HUD ribbon effect, timer and projected mark.
 * @behavior The pools MUST be initialized before any ribbon, timer or mark is requested.
 */
typedef struct RibbonWorld {
    /** Cached ribbon display list. */
    Gfx *displayList;
    /** Double-buffered ribbon vertex arena. */
    Vtx vertices[2][300];
    /** Vertices left in the current arena. */
    s32 remaining;
    /** Next free vertex. */
    Vtx *next;
    /** Segment storage. */
    RibbonSegment actors[96];
    /** Free segments. */
    EffectList actorList;
    /** Ribbon storage. */
    struct RibbonActor shapePool[32];
    /** Free and used ribbons. */
    EffectPool pool;
    /** Timer storage. */
    EffectTimer tailPool[3];
    /** Free and used timers. */
    EffectPool timers;
    /** Mark storage. */
    ProjectedMark records[100];
    /** Marks per surface index. */
    IntrusiveList cells[10];
    /** Free marks. */
    IntrusiveList recordList;
} RibbonWorld;


struct Hud;

/**
 * HUD allocation shared by the session and the tutorial.
 * @behavior The character tables and ribbon pools MUST be reset before the HUD draws.
 */
struct Hud {
    /** The two status bars. */
    Bar bars[2];
    /** Reset by Hud_ResetHudCharTables. */
    s32 words[4];
    /** Environment color of HUD text. */
    s32 envR;
    /** Environment green. */
    s32 envG;
    /** Environment blue. */
    s32 envB;
    /** Primitive color of HUD text. */
    s32 primR;
    /** Primitive green. */
    s32 primG;
    /** Primitive blue. */
    s32 primB;
    /** Glyph scale. */
    f32 width;
    /** Vertical glyph scale. */
    f32 height;
    /** Text shadow offset. */
    s32 shadowX;
    /** Vertical shadow offset. */
    s32 shadowY;
    /** Character code to glyph. */
    unsigned char glyphLookup[256];
    /** Glyphs of the second font. */
    unsigned char alternateGlyphLookup[256];
    /** Ribbon, timer and mark pools, set up by Hud_InitializeWorldActorPools. */
    RibbonWorld actors;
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
    /** Nonzero while the slot is in use. */
    int active;
    /** Nonzero while the item is switched on. */
    int state;
    /** Value the owner stored with the item. */
    s32 resource;
    /** Identifies the item when it is set again. */
    u8 key;
    /** Cleared whenever the slot is set. */
    unsigned char generation;
    /** Icon image resource. */
    s32 imageResource;
    /** Frame of the icon image. */
    s32 imageFrameOrTextureHandle;
    /** -5 to 5: positive while switching on, negative while switching off. */
    short transitionStep;
    /** Menu frame count when the item was switched on. */
    int transitionFrame;
    /** Live value of the item. */
    f32 value;
    /** Live extra word of the item. */
    s32 extra;
    /** Value restored when switched on. */
    f32 restoreValue;
    /** Extra word restored when switched on. */
    s32 restoreExtra;
    /** Called on selection, 0 for a plain toggle. */
    s32 selectCallbackAddress;
    /** Called each frame while on; 0 result switches the item off. */
    s32 updateCallbackOrTextureId;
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
    /** 0 closed, 1 opening, 2 open, 3 closing. */
    unsigned char active;
    /** Opening progress from 0 to 5. */
    unsigned char m_ModePos;
    /** The item slots. */
    CItem entries[4];
    /** Selected slot, 0 to 3. */
    u16 m_LastItemPos;
    /** Highlight pulse from -5 to 4. */
    short m_ItemAlphaFade;
    /** Frames the menu has been updated. */
    int m_FrameCount;
};



extern float g_attachedTransformDefaultScale;





#endif
