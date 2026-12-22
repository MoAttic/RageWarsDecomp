#include "System/contact_effect.h"
#include "Data/Ui/event_handler_record.h"

#if defined(VERSION_EU) || defined(VERSION_EU_X)
/* The earlier handlers have the same event ordering and delivery flags
 * as the live effect table. Their addresses refer to the earlier image. */
extern void g_earlyPlayClipEvent(void *, void *, s32, CVector3, ContactEffectStyle);
extern void g_earlySpawnActorEffect(void *, void *, s32, CVector3, ContactEffectStyle);
extern void g_earlyApplyDirectDamage(void *, void *, s32, CVector3, ContactEffectStyle);
extern void g_earlyApplyRadialDamage(void *, void *, s32, CVector3, ContactEffectStyle);
extern void g_earlyApplyRadialDamageWithKnockback(void *, void *, s32, CVector3, ContactEffectStyle);
extern void g_earlyPreserveEventArgument(void *, void *, s32, CVector3, ContactEffectStyle);
extern void g_earlyRunActorNodeOperation(void *, void *, s32, CVector3, ContactEffectStyle);
extern void g_earlyRunSecondNodeOperation(void *, void *, s32, CVector3, ContactEffectStyle);
extern void g_earlyStartCameraFadeAtPoint(void *, void *, s32, CVector3, ContactEffectStyle);
extern void g_earlyConsumeEventArgument(void *, void *, s32, CVector3, ContactEffectStyle);
extern void g_earlyRequestActorPosition(void *, void *, s32, CVector3, ContactEffectStyle);
extern void g_earlyStartEnabledCameraEmitter(void *, void *, s32, CVector3, ContactEffectStyle);
extern void g_earlyStartDisabledCameraEmitter(void *, void *, s32, CVector3, ContactEffectStyle);
extern void g_earlyPostGameplayMessage(void *, void *, s32, CVector3, ContactEffectStyle);
extern void g_earlyApplyFlag100RadialDamage(void *, void *, s32, CVector3, ContactEffectStyle);
extern void g_earlyApplyFlag100RadialKnockback(void *, void *, s32, CVector3, ContactEffectStyle);
extern void g_earlyApplyFlag200RadialDamage(void *, void *, s32, CVector3, ContactEffectStyle);
extern void g_earlyApplyFlag200RadialKnockback(void *, void *, s32, CVector3, ContactEffectStyle);
extern void g_earlyApplyFlag400RadialDamage(void *, void *, s32, CVector3, ContactEffectStyle);
extern void g_earlyApplyFlag400RadialKnockback(void *, void *, s32, CVector3, ContactEffectStyle);
extern void g_earlyStartActorEmitter(void *, void *, s32, CVector3, ContactEffectStyle);
extern void g_earlyIgnoreEvent(void *, void *, s32, CVector3, ContactEffectStyle);
extern void g_earlyPlayTeamClip(void *, void *, s32, CVector3, ContactEffectStyle);
extern void g_earlySpawnFilteredActorEffect(void *, void *, s32, CVector3, ContactEffectStyle);
extern void g_earlyFireWithinHeightRange(void *, void *, s32, CVector3, ContactEffectStyle);
extern void g_earlySetActorEventBit(void *, void *, s32, CVector3, ContactEffectStyle);
extern void g_earlyClearActorEventBit(void *, void *, s32, CVector3, ContactEffectStyle);
extern void g_earlySpawnAttachedEffect(void *, void *, s32, CVector3, ContactEffectStyle);
extern void g_earlyPlayTeamEffect(void *, void *, s32, CVector3, ContactEffectStyle);
extern void g_earlyStopClipEvent(void *, void *, s32, CVector3, ContactEffectStyle);
extern void g_earlySetActorLoopingSound(void *, void *, s32, CVector3, ContactEffectStyle);
extern void g_earlyStopActorLoopingSound(void *, void *, s32, CVector3, ContactEffectStyle);
extern void g_earlyIncrementNearbyPlayerCounter(void *, void *, s32, CVector3, ContactEffectStyle);
extern void g_earlySpawnPositionedEffect(void *, void *, s32, CVector3, ContactEffectStyle);
extern void g_earlySetActorEffectMode(void *, void *, s32, CVector3, ContactEffectStyle);
extern void g_earlyDeactivateActor(void *, void *, s32, CVector3, ContactEffectStyle);
extern char g_earlyWidgetSetLinkedCommand100[];
extern char g_earlyWidgetSetLinkedCommand200[];
extern char g_earlyWidgetSetLinkedCommand100WithSound[];
extern char g_earlyWidgetIncrement[];
extern char g_earlyWidgetDecrement[];
extern char g_earlyWidgetFreeNumericWidget[];
extern char g_earlyWidgetCancelSelectionRepeat[];
extern char g_earlyWidgetTickSelectionRepeat[];

const struct {
    u32 header;
    char prefix[4];
    ContactEffectEntry effects[37];
    char suffix[3];
    u8 tag;
    u32 record;
} g_earlyEffectHandlers = {
    41, "AI_O",
    {
        { g_earlyPlayClipEvent, 0 },
        { g_earlySpawnActorEffect, 0 },
        { g_earlyApplyDirectDamage, 4 },
        { g_earlyApplyRadialDamage, 6 },
        { g_earlyApplyRadialDamageWithKnockback, 6 },
        { g_earlyPreserveEventArgument, 10 },
        { g_earlyRunActorNodeOperation, 16 },
        { g_earlyRunSecondNodeOperation, 16 },
        { g_earlySpawnActorEffect, 0 },
        { g_earlyStartCameraFadeAtPoint, 0 },
        { g_earlyConsumeEventArgument, 0 },
        { g_earlyRequestActorPosition, 0 },
        { g_earlyStartEnabledCameraEmitter, 0 },
        { g_earlyStartDisabledCameraEmitter, 0 },
        { g_earlyPostGameplayMessage, 0 },
        { g_earlyApplyFlag100RadialDamage, 6 },
        { g_earlyApplyFlag100RadialKnockback, 6 },
        { g_earlyApplyFlag200RadialDamage, 7 },
        { g_earlyApplyFlag200RadialKnockback, 7 },
        { g_earlyApplyFlag400RadialDamage, 6 },
        { g_earlyApplyFlag400RadialKnockback, 6 },
        { g_earlyStartActorEmitter, 0 },
        { g_earlyIgnoreEvent, 0 },
        { g_earlyPlayTeamClip, 0 },
        { g_earlySpawnFilteredActorEffect, 0 },
        { g_earlyFireWithinHeightRange, 7 },
        { g_earlySetActorEventBit, 0 },
        { g_earlyClearActorEventBit, 0 },
        { g_earlySpawnAttachedEffect, 0 },
        { g_earlyPlayTeamEffect, 0 },
        { g_earlyStopClipEvent, 0 },
        { g_earlySetActorLoopingSound, 0 },
        { g_earlyStopActorLoopingSound, 0 },
        { g_earlyIncrementNearbyPlayerCounter, 2 },
        { g_earlySpawnPositionedEffect, 0 },
        { g_earlySetActorEffectMode, 0 },
        { g_earlyDeactivateActor, 0 },
    },
    "KER", 4, 0x96,
};

const struct {
    EventHandlerRecord entries[9];
    char symbol[4];
} g_earlyNumericWidgetHandlers = {
    {
        { 0xE07, 30000, g_earlyWidgetSetLinkedCommand100 },
        { 0xF, 30000, g_earlyWidgetSetLinkedCommand200 },
        { 0x10, 30000, g_earlyWidgetSetLinkedCommand100WithSound },
        { 0x8, 30000, g_earlyWidgetIncrement },
        { 0x7, 30000, g_earlyWidgetDecrement },
        { 0xE03, 30000, g_earlyWidgetFreeNumericWidget },
        { 0xB, 30000, g_earlyWidgetCancelSelectionRepeat },
        { 0xE08, 30000, g_earlyWidgetTickSelectionRepeat },
        { 0, 0, 0 },
    },
    "I_AN",
};
#endif
