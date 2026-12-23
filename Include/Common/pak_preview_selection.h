#ifndef COMMON_PAK_PREVIEW_SELECTION_H
#define COMMON_PAK_PREVIEW_SELECTION_H
#include "types.h"
#include "Common/sharedplayer.h"
#include "Common/textlayermetrics.h"
#include "Snapshot/snapshot_checkstatusprompt.h"
#include "Snapshot/snapshot_checkstatusprompt.h"




struct PakPreview;
typedef struct PakPreview PakPreview;


struct PakMenuSlot;

struct PakPreview;


struct PlayerSavedProfileOwner;

struct Shared_PakMenu;

struct Shared_PakMenu;


#if defined(VERSION_DE) || defined(VERSION_US) || defined(VERSION_US_REV1)
s32 Timer_UpdateOwnerChannelLabel(struct LayeredText *field, struct Shared_PakMenu *holder);
#endif

extern s32 Control_PeekPakChange(s32);


extern char g_pakPreviewValueFormat[];




#include "Menu/Pak/note.h"
#endif
