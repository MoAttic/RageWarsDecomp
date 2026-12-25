#ifndef COMMON_MENU_MODEL_PREVIEW_H
#define COMMON_MENU_MODEL_PREVIEW_H
#include "Common/model_preview_transform.h"
#include "Common/triple.h"
#include "types.h"
#include "Common/sharedplayer.h"
struct Tree;

struct StateFrontendInitModelPreviewTransform;


struct Triple;

struct Pulse;
/**
 * Pulsing highlight state that refers to a light or menu widget and keeps the current animation phase.
 * @behavior Lets a menu screen pulse one widget without a timer of its own.
 */
struct Pulse {
    /** Widget whose brightness pulses. @behavior The pulse MUST write only to this widget. */
    struct MenuWidget *widget; /* +0x0 */
    /** Position in the pulse cycle. @behavior MUST advance while the widget pulses. */
    s32 phase; /* +0x4 */
};

struct MenuModelItem;
/**
 * A model shown in a menu preview, 0xBC bytes, with its placement, motion, model and draw matrices.
 * @behavior Holds what a menu screen needs to place, spin and draw one model, and screens keep each one in a 0xC0 byte slot.
 */
struct MenuModelItem {
    /** Model id the preview was last given. @behavior A value of 0 or less MUST mean no model. */
    s32 modelId; /* +0x00 */
    /** Size of the model in reference viewport units. @behavior Drawing MUST scale it by the viewport size. */
    CVector3 scale; /* +0x04 */
    /** Placement of the model in camera space. @behavior Drawing MUST transform it by the camera. */
    CVector3 position; /* +0x10 */
    /** Fixed rotation per axis. @behavior MUST be applied to the model matrix. */
    CVector3 rotation; /* +0x1C */
    /** Rotation per frame per axis. @behavior MUST drive the spin of the preview. */
    CVector3 speed; /* +0x28 */
    /** Model id index of the preview. @behavior A value of -1 MUST mean no model. */
    s32 model; /* +0x34 */
    /** Double-buffered transforms of the model. @behavior The buffer in use MUST follow the lighting buffer index. */
    Matrix matrices[2]; /* +0x38 */
    /** Render flags of the preview. @behavior Model_SetPreviewRenderFlags MUST be the way to set them. */
    s32 flags; /* +0xB8 */
};

struct StateFrontendInitModelPreviewTransform;


struct MenuModelScreen;
/**
 * The camera record that menu model previews draw with, seen through the fields they read.
 * @behavior Supplies the view rotation, viewport size and projection matrices that place preview models on screen.
 */
struct MenuModelScreen {
    char pad0[0x28];                  /* +0x000 */
    /** Heading of the camera. @behavior Previewed actors MUST add it to their yaw. */
    f32 heading; /* +0x028 */
    char pad2C[0x160 - 0x2C];         /* +0x02C */
    /** View-to-world rotation. @behavior Preview locations MUST be transformed by it. */
    Matrix camera; /* +0x160 */
    char pad1A0[0x29C - 0x1A0];       /* +0x1A0 */
    /** Viewport width. @behavior Preview scale MUST follow it. */
    f32 width; /* +0x29C */
    /** Viewport height. @behavior Preview scale MUST follow it. */
    f32 height; /* +0x2A0 */
    char pad2A4[0x380 - 0x2A4];       /* +0x2A4 */
    /** Double-buffered projection matrices. @behavior The buffer in use MUST follow the lighting buffer index. */
    Matrix matrices[2]; /* +0x380 */
};


struct Pulse;
typedef struct Pulse Pulse;

struct MenuModelItem;
typedef struct MenuModelItem MenuModelItem;

struct Shared_Body;

struct MenuModelScreen;
typedef struct MenuModelScreen MenuModelScreen;


typedef s32 (*MenuEventHandler)(void *, s32, s32, s32, s32);
extern MenuEventHandler g_profileResetEventHandlers;
#endif
