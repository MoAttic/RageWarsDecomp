#include "Rsp/random_direction_and_affine_math.h"
#include "Common/frustum.h"
#include "Math/smsmngr_initializescreenmanager.h"
#include "Ui/Tsmos/Smp/smp_flicker.h"
#include "Scene/cache_allocateresourceat.h"
#include "Engine/Audio/T2SoundElement.h"

#if defined(VERSION_US)
#include "Render/rangenode.h"
/**
 * Per-frame flicker step: an armed idle flicker counts its timer down and may start by chance, a running one holds each entry for its count and then restarts after the last.
 * @param flicker flicker state.
 * @return always zero.
 * @behavior Advances a flicker one frame, starting it at random while idle and stepping through its brightness entries while running.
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
 * Per-frame flicker step: an armed idle flicker counts its timer down and may start by chance, a running one holds each entry for its count and then restarts after the last.
 * @param flicker flicker state.
 * @return always zero.
 * @behavior Advances a flicker one frame, starting it at random while idle and stepping through its brightness entries while running.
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
 * Per-frame flicker step: an armed idle flicker counts its timer down and may start by chance, a running one holds each entry for its count and then restarts after the last.
 * @param flicker flicker state.
 * @return always zero.
 * @behavior Advances a flicker one frame, starting it at random while idle and stepping through its brightness entries while running.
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
 * Per-frame flicker step: an armed idle flicker counts its timer down and may start by chance, a running one holds each entry for its count and then restarts after the last.
 * @param flicker flicker state.
 * @return always zero.
 * @behavior Advances a flicker one frame, starting it at random while idle and stepping through its brightness entries while running.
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

/* Allocates and initializes an object, attaches its resource and owner value, then registers it with the resource. */

void SmpFlicker_InitFlicker(FlickerUpdateState *flicker, s32 sampleCount);

void SmpFlicker_EnableFlicker(struct StateBlock *object);

/**
 * Initializes a flicker effect with a random or given number of entries, each with a random hold count and intensity.
 * @param flicker flicker state.
 * @param sampleCount number of entries, or a value below 1 for a random count.
 * @behavior Fills a flicker with random hold times and intensities so each run looks different.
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
 * Registers the event and draw handlers of the flicker class, 2914, with the screen manager.
 * @behavior Makes the screen manager route kind 2914 widgets to the flicker handlers.
 */
void SmpFlicker_RegisterFlickerClass(void) {
    SmSmngr_RegisterElementHandlers(2914, g_SmpFlicker_DispatchEventAddress, g_SmpFlicker_IgnoreEventAddress, 3);
}

/**
 * Creates a flicker widget of kind 2914 over a resource widget, sets its restore value and enables it.
 * @param widgetResourceId resource id of the widget that flickers.
 * @param ownerValue value whose low byte is the restore value.
 * @return the new flicker widget.
 * @behavior Builds a flicker widget over a resource widget that is armed and ready to flicker.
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

/* Calls SmpFlicker_InitFlicker on an object, marks it busy and copies the low byte of the
   current entry of its value array, selected by the current index, into the value of the
   linked object. */

/* Dispatches event eventId to the first row of this widget's event handler table whose event matches and whose actor kind
   equals the widget's actor kind or is ANY_ACTOR_KIND; returns that handler's result, or 0 when no row matches. */

/* Calls Cache_FreeMemory with the arguments it was given and returns zero. */

/* Marks the flicker as pending. */

/**
 * Arms a flicker so its update step may start it.
 * @param object flicker state.
 * @behavior Allows the flicker to begin on a later update.
 */
void SmpFlicker_EnableFlicker(struct StateBlock *object) {
    object->flickerPending = 1;
}

/* Copies the saved flicker value into the target widget and clears the pending flag
   that SmpFlicker_EnableFlicker sets and SmpFlicker_IsFlickerIdle tests. */

/**
 * Puts the widget back to its restore value and clears the pending flag.
 * @param source flicker state.
 * @behavior Returns the widget to the value it had before flickering began.
 */
void SmpFlicker_RestoreFlickerValue(struct FlickerUpdateState *source) {
    struct ResourceSmpFlickerCreateFlickerWidget *target = source->target;
    u8 value = (u8)source->restoreValue;

    source->armed = 0;
    target->value = value;
}

/* Returns one when nothing is pending, and otherwise whether the busy word
   is zero; SmpFlicker_EnableFlicker sets the pending word and SmpFlicker_RestoreFlickerValue clears it. */

/**
 * Tells whether a flicker has finished or is not pending.
 * @param object flicker state.
 * @return 1 when idle, otherwise 0.
 * @behavior Answers whether the flicker is at rest, meaning it is finished or never started.
 */
s32 SmpFlicker_IsFlickerIdle(struct FlickerUpdateState *object) {
    if (object->armed == 0) {
        return 1;
    }
    return object->flickering == 0;
}

/**
 * Initializes a flicker with the given entry count, starts it and shows its first entry.
 * @param object flicker state.
 * @param count number of entries.
 * @behavior Begins a flicker of the given length and shows its first brightness at once.
 */
void SmpFlicker_StartFlicker(struct FlickerUpdateState *object, s32 count) {
    SmpFlicker_InitFlicker(object, count);
    object->flickering = 1;
    object->target->value = object->entryValues[object->entryIndex];
}

/**
 * Calls the flicker handler whose event matches and whose actor kind equals the widget's resource or any kind.
 * @param widget widget the event targets.
 * @param eventId event identifier to match.
 * @param eventData0 first event argument passed to the handler.
 * @param eventData1 second event argument passed to the handler.
 * @param eventData2 third event argument passed to the handler.
 * @return the handler's result, or zero when none matches.
 * @behavior Runs the flicker handler that accepts the event for this widget and returns its result, or zero when none does.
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

/* Does nothing: an unreferenced empty stub that ignores its arguments. */

/**
 * Draw handler placeholder that does nothing.
 * @param widget unused widget.
 * @param eventData unused event data.
 * @behavior Accepts a draw call and does nothing, because a flicker widget draws through its child.
 */
void SmpFlicker_IgnoreEvent(s32 widget, struct Triple eventData) {
}

/**
 * Frees a flicker controller allocation.
 * @param allocation memory to free.
 * @return always zero.
 * @behavior Returns the flicker controller's memory to the allocator and reports zero.
 */
s32 SmpFlicker_DestroyController(void *allocation) {
    Cache_FreeMemory(allocation);
    return 0;
}
