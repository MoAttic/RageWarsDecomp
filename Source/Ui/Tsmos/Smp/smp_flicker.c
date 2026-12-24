#include "Rsp/random_direction_and_affine_math.h"
#include "Common/frustum.h"
#include "Math/smsmngr_initializescreenmanager.h"
#include "Ui/Tsmos/Smp/smp_flicker.h"
#include "Scene/cache_allocateresourceat.h"
#include "Engine/Audio/T2SoundElement.h"

#if defined(VERSION_US)
#include "Render/rangenode.h"
/**
 * Plays one tick of a widget's alpha flicker: an armed controller starts a burst at random and steps through its entries.
 *
 * @behavior Does nothing unless `armed` is 1. While idle it counts `timer` down, then with 2 chances in 100 starts a burst, shows the first entry's alpha and plays flat sound 3701. While flickering it restores the alpha, counts the entry's hold down and then shows the next entry with the sound. After the last entry it draws a new set of entries, restores the alpha and sets the timer to 50.
 * @param flicker Flicker controller; its target widget MUST be set.
 * @return Always 0.
 * @note Each entry alpha is visible for one tick. The last entry ends the burst on the next tick, whatever its hold count.
 */
s32 SmpFlicker_UpdateFlicker(FlickerUpdateState *flicker) {
 s32 entry,timer,next;
 FlickerUpdateState *widgetOwner = flicker;
 if(flicker->armed==1) {
  if(flicker->flickering==0) {
   timer=flicker->timer-1<0?0:flicker->timer-1>50?50:flicker->timer-1;
   widgetOwner->timer=timer;
   if(timer<=0 && Graphu64_NextRandom()%100<2) {
    widgetOwner->flickering=1;
    widgetOwner->target->value=widgetOwner->entryValues[widgetOwner->entryIndex];
    SoundElement_PlayFlatSound(3701);
   }
  } else {
   flicker->target->value=flicker->restoreValue;
   flicker->entryHoldCounts[flicker->entryIndex]--;
   entry=flicker->entryIndex;
   if(flicker->entryHoldCounts[entry]<=0 || entry+1>=flicker->entryCount) {
    next=entry+1; flicker->entryIndex=next;
    if(flicker->entryCount<=next) {
     SmpFlicker_InitFlicker(flicker,-1);
     flicker->target->value=flicker->restoreValue;
     flicker->timer=50;
    } else {
     widgetOwner->target->value=widgetOwner->entryValues[next];
     SoundElement_PlayFlatSound(3701);
    }
   }
  }
 }
 return 0;
}
#endif

#if defined(VERSION_EU)
#include "Render/rangenode.h"
#include "Resmgr/resmgr_string_memory.h"
#include "Frontend/frontend.h"
/**
 * Plays one tick of a widget's alpha flicker: an armed controller starts a burst at random and steps through its entries.
 *
 * @behavior Does nothing unless `armed` is 1. While idle it counts `timer` down, then with 2 chances in 100 starts a burst, shows the first entry's alpha and plays flat sound 3701. While flickering it restores the alpha, counts the entry's hold down and then shows the next entry with the sound. After the last entry it draws a new set of entries, restores the alpha and sets the timer to 50.
 * @param flicker Flicker controller; its target widget MUST be set.
 * @return Always 0.
 * @note Each entry alpha is visible for one tick. The last entry ends the burst on the next tick, whatever its hold count.
 */
s32 SmpFlicker_UpdateFlicker(FlickerUpdateState *flicker) {
 s32 entry,timer,next;
 FlickerUpdateState *widgetOwner = flicker;
 if(flicker->armed==1) {
  if(flicker->flickering==0) {
   timer=flicker->timer-1<0?0:flicker->timer-1>50?50:flicker->timer-1;
   widgetOwner->timer=timer;
   if(timer<=0 && Graphu64_NextRandom()%100<2) {
    widgetOwner->flickering=1;
    widgetOwner->target->value=widgetOwner->entryValues[widgetOwner->entryIndex];
    SoundElement_PlayFlatSound(3701);
   }
  } else {
   flicker->target->value=flicker->restoreValue;
   flicker->entryHoldCounts[flicker->entryIndex]--;
   entry=flicker->entryIndex;
   if(flicker->entryHoldCounts[entry]<=0 || entry+1>=flicker->entryCount) {
    next=entry+1; flicker->entryIndex=next;
    if(flicker->entryCount<=next) {
     SmpFlicker_InitFlicker(flicker,-1);
     flicker->target->value=flicker->restoreValue;
     flicker->timer=50;
    } else {
     widgetOwner->target->value=widgetOwner->entryValues[next];
     SoundElement_PlayFlatSound(3701);
    }
   }
  }
 }
 return 0;
}
#endif

#if defined(VERSION_DE)
#include "Render/rangenode.h"
/**
 * Plays one tick of a widget's alpha flicker: an armed controller starts a burst at random and steps through its entries.
 *
 * @behavior Does nothing unless `armed` is 1. While idle it counts `timer` down, then with 2 chances in 100 starts a burst, shows the first entry's alpha and plays flat sound 3701. While flickering it restores the alpha, counts the entry's hold down and then shows the next entry with the sound. After the last entry it draws a new set of entries, restores the alpha and sets the timer to 50.
 * @param flicker Flicker controller; its target widget MUST be set.
 * @return Always 0.
 * @note Each entry alpha is visible for one tick. The last entry ends the burst on the next tick, whatever its hold count.
 */
s32 SmpFlicker_UpdateFlicker(FlickerUpdateState *flicker) {
 s32 entry,timer,next;
 FlickerUpdateState *widgetOwner = flicker;
 if(flicker->armed==1) {
  if(flicker->flickering==0) {
   timer=flicker->timer-1<0?0:flicker->timer-1>50?50:flicker->timer-1;
   widgetOwner->timer=timer;
   if(timer<=0 && Graphu64_NextRandom()%100<2) {
    widgetOwner->flickering=1;
    widgetOwner->target->value=widgetOwner->entryValues[widgetOwner->entryIndex];
    SoundElement_PlayFlatSound(3701);
   }
  } else {
   flicker->target->value=flicker->restoreValue;
   flicker->entryHoldCounts[flicker->entryIndex]--;
   entry=flicker->entryIndex;
   if(flicker->entryHoldCounts[entry]<=0 || entry+1>=flicker->entryCount) {
    next=entry+1; flicker->entryIndex=next;
    if(flicker->entryCount<=next) {
     SmpFlicker_InitFlicker(flicker,-1);
     flicker->target->value=flicker->restoreValue;
     flicker->timer=50;
    } else {
     widgetOwner->target->value=widgetOwner->entryValues[next];
     SoundElement_PlayFlatSound(3701);
    }
   }
  }
 }
 return 0;
}
#endif

#if defined(VERSION_EU_X) || defined(VERSION_US_REV1)
#include "Render/rangenode.h"
#include "Resmgr/resmgr_string_memory.h"
/**
 * Plays one tick of a widget's alpha flicker: an armed controller starts a burst at random and steps through its entries.
 *
 * @behavior Does nothing unless `armed` is 1. While idle it counts `timer` down, then with 2 chances in 100 starts a burst, shows the first entry's alpha and plays flat sound 3701. While flickering it restores the alpha, counts the entry's hold down and then shows the next entry with the sound. After the last entry it draws a new set of entries, restores the alpha and sets the timer to 50.
 * @param flicker Flicker controller; its target widget MUST be set.
 * @return Always 0.
 * @note Each entry alpha is visible for one tick. The last entry ends the burst on the next tick, whatever its hold count.
 */
s32 SmpFlicker_UpdateFlicker(FlickerUpdateState *flicker) {
 s32 entry,timer,next;
 FlickerUpdateState *widgetOwner = flicker;
 if(flicker->armed==1) {
  if(flicker->flickering==0) {
   timer=flicker->timer-1<0?0:flicker->timer-1>50?50:flicker->timer-1;
   widgetOwner->timer=timer;
   if(timer<=0 && Graphu64_NextRandom()%100<2) {
    widgetOwner->flickering=1;
    widgetOwner->target->value=widgetOwner->entryValues[widgetOwner->entryIndex];
    SoundElement_PlayFlatSound(3701);
   }
  } else {
   flicker->target->value=flicker->restoreValue;
   flicker->entryHoldCounts[flicker->entryIndex]--;
   entry=flicker->entryIndex;
   if(flicker->entryHoldCounts[entry]<=0 || entry+1>=flicker->entryCount) {
    next=entry+1; flicker->entryIndex=next;
    if(flicker->entryCount<=next) {
     SmpFlicker_InitFlicker(flicker,-1);
     flicker->target->value=flicker->restoreValue;
     flicker->timer=50;
    } else {
     widgetOwner->target->value=widgetOwner->entryValues[next];
     SoundElement_PlayFlatSound(3701);
    }
   }
  }
 }
 return 0;
}
#endif

s32 Graphu64_NextRandom(void);

void SmpFlicker_InitFlicker(FlickerUpdateState *flicker, s32 sampleCount);

void SmpFlicker_EnableFlicker(struct StateBlock *object);

/**
 * Draws a new random set of flicker entries and leaves the controller idle.
 *
 * @behavior Clears `flickering` and the entry index, sets the entry count and gives each entry a hold of 1 to 3 ticks and an alpha 30 to 69 below `restoreValue`, limited to 0..255. Advances the random generator.
 * @param flicker Flicker controller with `restoreValue` set.
 * @param sampleCount Number of entries, at most 5; a value below 1 picks 1 to 5 at random.
 * @bug The limit test and the stored alpha use separate random draws, so with a `restoreValue` below 69 an entry can be negative.
 * @hazard A count above 5 writes past both entry arrays.
 */
void SmpFlicker_InitFlicker(FlickerUpdateState *flicker, s32 sampleCount) {
    s32 i;
    s32 sampleValue;
    s32 offset;
    int randomValueDrop;
    flicker->flickering = 0;
    flicker->entryIndex = 0;
    if (sampleCount > 0) {
        flicker->entryCount = sampleCount;
    } else {
        flicker->entryCount = (s32) (Graphu64_NextRandom() % 5 + 1);
    }
    for (i = 0; i < flicker->entryCount; i++) {
        flicker->entryHoldCounts[i] = (s32) (Graphu64_NextRandom() % 3 + 1);
        sampleValue = (offset = Graphu64_NextRandom() % 40 + 30, flicker->restoreValue - offset) < 0 ? 0 : ((offset = Graphu64_NextRandom() % 40 + 30, flicker->restoreValue - offset) >= 256 ? 0xFF : (offset = randomValueDrop = Graphu64_NextRandom() % 40 + 30, flicker->restoreValue - offset));
        flicker->entryValues[i] = sampleValue;
    }
}

/**
 * Registers the flicker widget kind with the screen manager.
 *
 * @behavior Binds `SmpFlicker_DispatchEvent` as event handler and `SmpFlicker_IgnoreEvent` as draw handler of widget kind 2914, with handler flags 3.
 */
void SmpFlicker_RegisterFlickerClass(void) {
    SmSmngr_RegisterElementHandlers(2914, g_SmpFlicker_DispatchEventAddress, g_SmpFlicker_IgnoreEventAddress, 3);
}

/**
 * Creates an armed controller that makes a widget's alpha flicker around a resting value.
 *
 * @behavior Allocates and zeroes a 136-byte kind 2914 widget, targets the given widget, sets the target's alpha to the low byte of the value, draws random entries, arms the controller and inserts it before the target.
 * @param widgetResourceId Resource id of the target widget on the current menu screen.
 * @param ownerValue Resting alpha, 0 to 255.
 * @return The new flicker controller.
 * @hazard The lookup and the allocation are not checked for null.
 */
MenuResourceWidget *SmpFlicker_CreateFlickerWidget(s32 widgetResourceId, s32 ownerValue)
{
  ResourceSmpFlickerCreateFlickerWidget *resourceWidget;
  MenuResourceWidget *flickerWidget;
  int kind;
  resourceWidget = Node_FindWidgetByResourceId(Node_GetScreenData(GetMenuScreenOwner()), widgetResourceId & 65535);
  Node_GetScreenData(GetMenuScreenOwner());
  flickerWidget = Cache_AllocateMemory(136);
  XPlus_FillBytes(flickerWidget, 0, 136);
  flickerWidget->b = (kind = 2914);
  flickerWidget->resource = resourceWidget;
  flickerWidget->owner.value = ownerValue;
  flickerWidget->c = 8;
  flickerWidget->a = kind;
  /* The low byte of the big-endian owner word is its last byte. */
  flickerWidget->resource->value = flickerWidget->owner.bytes[3];
  SmpFlicker_InitFlicker(flickerWidget, -1);
  SmpFlicker_EnableFlicker(flickerWidget);
  Node_InsertWidgetBefore(resourceWidget, flickerWidget);
  return flickerWidget;
}

/**
 * Arms a flicker controller so that its tick update runs.
 *
 * @behavior Sets the armed word to 1 and changes nothing else.
 * @param object Flicker controller.
 */
void SmpFlicker_EnableFlicker(struct StateBlock *object) {
    object->flickerPending = 1;
}

/**
 * Disarms a flicker controller and returns the target widget to its resting alpha.
 *
 * @behavior Clears `armed` and writes the low byte of `restoreValue` to the target's alpha. The entries and `flickering` are left as they are.
 * @param source Flicker controller.
 */
void SmpFlicker_RestoreFlickerValue(struct FlickerUpdateState *source) {
    struct ResourceSmpFlickerCreateFlickerWidget *target = source->target;
    u8 value = (u8)source->restoreValue;

    source->armed = 0;
    target->value = value;
}

/**
 * Tells whether a flicker controller is at rest.
 *
 * @behavior Reads only.
 * @param object Flicker controller.
 * @return 1 when the controller is disarmed or no burst is running, otherwise 0.
 */
s32 SmpFlicker_IsFlickerIdle(struct FlickerUpdateState *object) {
    if (object->armed == 0) {
        return 1;
    }
    return object->flickering == 0;
}

/**
 * Starts a flicker burst of a given length at once.
 *
 * @behavior Draws new random entries, sets `flickering` and writes the first entry's alpha to the target. It plays no sound and does not arm the controller, so the burst advances only if the controller is armed.
 * @param object Flicker controller.
 * @param count Number of entries, at most 5; a value below 1 picks a random number.
 */
void SmpFlicker_StartFlicker(struct FlickerUpdateState *object, s32 count) {
    SmpFlicker_InitFlicker(object, count);
    object->flickering = 1;
    object->target->value = object->entryValues[object->entryIndex];
}

/**
 * Routes a widget event to the first handler in the flicker event table that matches its id and the widget's resource id.
 *
 * @behavior Scans `g_flickerWidgetEventIds` up to the first entry with a null handler and calls the first match, where an entry actor kind of `ANY_ACTOR_KIND` matches every widget. All side effects are those of the handler.
 * @param widget Widget that receives the event.
 * @param eventId Event id to match.
 * @param eventData0 First event argument, passed to the handler.
 * @param eventData1 Second event argument, passed to the handler.
 * @param eventData2 Third event argument, passed to the handler.
 * @return The handler's result, or 0 when no entry matches.
 */
s32 SmpFlicker_DispatchEvent(void *widget, s32 eventId, s32 eventData0, s32 eventData1, s32 eventData2) {
    s32 i;

    /* The table ends at the first entry without a handler. */
    for (i = 0; g_flickerWidgetEventIds[i].handler != 0; i++) {
        if (g_flickerWidgetEventIds[i].event == eventId) {
            s32 actorKind = ((struct MenuWidget *)widget)->resource;

            if (g_flickerWidgetEventIds[i].actorKind == actorKind || g_flickerWidgetEventIds[i].actorKind == ANY_ACTOR_KIND) {
                return g_flickerWidgetEventIds[i].handler(widget, eventId, eventData0, eventData1, eventData2);
            }
        }
    }
    return 0;
}

/**
 * Draws nothing for a flicker controller widget, which has no picture of its own.
 *
 * @behavior Has no effect. It is the draw handler of the flicker widget kind.
 * @param widget Not read.
 * @param eventData Not read.
 */
void SmpFlicker_IgnoreEvent(s32 widget, struct Triple eventData) {
}

/**
 * Releases the memory of a flicker controller widget.
 *
 * @behavior Frees the block with `Cache_FreeMemory`; the pointer MUST NOT be used afterwards.
 * @param allocation Controller widget to free.
 * @return Always 0.
 */
s32 SmpFlicker_DestroyController(void *allocation) {
    Cache_FreeMemory(allocation);
    return 0;
}
