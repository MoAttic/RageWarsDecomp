#include "System/contact_effect.h"
#include "Data/Ui/event_handler_record.h"
#include "Engine/engine_address_symbols.h"

#if defined(VERSION_EU) || defined(VERSION_EU_X)
/* The earlier handlers have the same event ordering and delivery flags
 * as the live effect table. Their addresses refer to the earlier image. */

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
