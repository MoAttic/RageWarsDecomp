#ifndef MENU_OPTIONEDITSTATE_H
#define MENU_OPTIONEDITSTATE_H
#include "Data/Overlays/Credits/objectdata_addresses.h"
#include "types.h"
#include "Common/textlayermetrics.h"
#include "Common/sharedplayer.h"
extern const char g_volumePositiveStepPaddedFormat[];
extern const char g_volumeNegativeStepPaddedFormat[];
extern const char g_musicPreviewValueFormat_de[];

struct Shared_Effect;
struct OptionsPakAdjustPackedButtonOption;
/**
 * The head of the saved game options, up to the gamma word a packed button row adjusts.
 * @behavior The row MUST adjust value and leave the earlier options alone.
 */
struct OptionsPakAdjustPackedButtonOption {
    /** Cheat flags of the options. @behavior The row MUST NOT change them. */
    s32 flags;
    /** Enabled cheats. @behavior The row MUST NOT change them. */
    u32 cheatEnabledFlags;
    /** Difficulty. @behavior The row MUST NOT change it. */
    u32 difficulty;
    /** Slope pitch option. @behavior The row MUST NOT change it. */
    u8 autoSlopePitch;
    /** Game type option. @behavior The row MUST NOT change it. */
    u8 overallGameType;
    /** Packed button value. @behavior The row MUST store each step here. */
    s32 value;
};

struct OptionEditState;
/**
 * Partial view of the model editor state with its text address, selected object, controller, model index and model owner.
 * @behavior Gives the model editor the object it edits and the controller that edits it.
 */
struct OptionEditState {
    char pad0[0x14];
    /** Address of the shown text. @behavior MUST point at a text slot. */
    s32 *textAddressPointer;
    char pad18[0x1C - 0x18];
    /** Object being edited. @behavior MUST be valid while editing. */
    struct OptionEditState *selectedObject;
    /** Controller that edits. @behavior Input MUST be read from it. */
    s32 controller;
    char pad24[0x58 - 0x24];
    /** Model record being edited. @behavior MUST stay below the record count. */
    s32 modelIndex;
    char pad5C[0x5DC - 0x5C];
    /** Owner of the model. @behavior MUST be valid while editing. */
    struct OptionEditState *modelOwner;
};

/**
 * One 100-byte model record of the model editor's pack section; the menu edits a field of it by byte position.
 * @behavior Holds the bytes of one model record that the model editor changes in place.
 */
typedef struct ModelEditRecord {
    /** Raw record bytes. @behavior The editor MUST change fields by byte position. */
    u8 bytes[100];
} ModelEditRecord;

/**
 * The model editor's pack section: the record size, the record count and the records.
 * @behavior Gives the model editor the list of model records it can step through and edit.
 */
struct OptionEditContext {
    /** Size of one record. @behavior MUST match ModelEditRecord. */
    s32 recordSize;
    /** Number of records. @behavior Indices MUST stay below it. */
    s32 count;
    /** First record. @behavior The editor MUST index it within count. */
    ModelEditRecord records[1];
};


struct OptionEditContext;
typedef struct OptionEditContext OptionEditContext;

struct OptionEditState;
typedef struct OptionEditState OptionEditState;



#if defined(VERSION_DE) || defined(VERSION_US_REV1)
struct LayeredText;
s32 Pak_UpdateMusicVolumeLabel(struct LayeredText *field);
#endif


#if defined(VERSION_DE) || defined(VERSION_US_REV1)
s32 Pak_FormatMusicPreview(struct LayeredText *field);
#endif


#if defined(VERSION_DE) || defined(VERSION_US_REV1)
s32 Pak_UpdateSpeechVolumeLabel(struct LayeredText *field);
#endif

extern u8 *g_volumeZeroMinimumLabelFixed;
extern u8 *g_volumeZeroMaximumLabelFixed;
extern u8 *g_volumeZeroNeutralLabelFixed;
extern u8 *g_volumeZeroMinimumLabels[];
extern u8 *g_volumeZeroMaximumLabels[];
extern u8 *g_volumeZeroNeutralLabels[];
extern char g_volumePositiveStepFormat[];
extern char g_volumeNegativeStepFormat[];



#if defined(VERSION_EU) || defined(VERSION_EU_X)
extern char *g_soundEffectsVolumeMinimumLabel[];
extern char *g_soundEffectsVolumeMaximumLabel[];
extern char *g_soundEffectsVolumeNeutralLabel[];
#else
extern char *g_soundEffectsVolumeMinimumLabel;
extern char *g_soundEffectsVolumeMaximumLabel;
extern char *g_soundEffectsVolumeNeutralLabel;
#endif




extern u8 *g_packedButtonOptionZeroText;

extern u8 *g_speechVolumeMinimumLabel;
extern u8 *g_speechVolumeMaximumLabel;
extern u8 *g_speechVolumeNeutralLabel;

s32 Control_IsStartPressed(struct Shared_Effect *);
#endif
