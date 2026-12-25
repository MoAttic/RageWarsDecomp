#ifndef COMMON_PAKQUEUESTATE_H
#define COMMON_PAKQUEUESTATE_H
struct ControllerProfile;
struct ControllerProfile;
#ifndef COMMON_PAKQUEUESTATE_TYPES_H
#define COMMON_PAKQUEUESTATE_TYPES_H
#include "types.h"

/**
 * Status byte and message queue of controller pak operations.
 *
 * @behavior Control code locks the pak through the queue.
 */
typedef struct PakQueueState {
    /** Frontend pak state. @behavior Control code MUST switch on it. */
    s8 status;
    /** Bytes between the state and the queue. @readers none. @behavior Meaning unproven. */
    char padBeforeQueue[7];
    /** Controller pak message queue. @behavior Holders MUST receive before a pak call and send after it. */
    OSMesgQueue queue;
} PakQueueState;

/* The controller-pak message queue: the queue member of the PakQueueState that starts 8 bytes lower. */
extern OSMesgQueue g_controllerReadMessageQueue;

/* The four controller profiles, one per port. */
extern struct ControllerProfile g_controllerProfiles[4];
/* The combined input record of all four controllers (Control_ReadControllerStates). */
extern struct ControllerProfile g_combinedControllerProfile;
#include "Common/runtime_declarations.h"








extern void Control_RefreshControllerConnection(struct ControllerProfile *profile);

extern int Control_IsStartButtonSet(struct ControllerProfile *effect);





extern int Control_CountConnectedControllers(void);


extern void Control_ReleasePakLock(void);





extern int Control_IsButtonBSet(struct ControllerProfile *effect);

extern float g_controllerRumbleUpdateInterval;



extern void Control_TrackControllerPakChanges(void);




extern void Control_PollControllerPaks(void);





extern int Control_IsButtonAPressed(struct ControllerProfile *controllerProfile);
extern void Control_ResetControllerPak(struct ControllerProfile *pakProfile);

extern int Control_IsControllerPakPresent(int controllerPort);



extern void Control_CommitControllerInputs(void);

extern f32 Rumble_GetSpatialEffectLevel(void *effectPool, s32 positionXBits, s32 positionYBits, s32 positionZBits);

extern void Control_ReadControllerStates(void);
extern void Control_CommitProfileInput(struct ControllerProfile *controllerProfile);
extern s32 Tsmos_IsControllerStateActive(void);

extern s32 Control_IsAnyControllerPakEnabled(void);

#endif
#endif
