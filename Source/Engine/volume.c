#include "Ai/cteamselect.h"
#include "Menu/built_menu.h"
#include "Engine/defs.h"
#include "Audio/sprintf.H"
#include "Render/rangenode.h"
#include "Common/soundinfo.h"
#include "Common/osviscale.h"
#include "Engine/Audio/T2SoundElement.h"
#include "Engine/scene_drawopaqueactors.h"
#include "Menu/menu_createmenufromparameters.h"
#include "Menu/Pak/menu_createmenufromtemplate.h"
#include "Ovlgame/match.h"
#include "Engine/session.h"
#include "Engine/Audio/T2soundelement/sound_context_control.h"
#include "Engine/Audio/T2SoundElement.h"
#include "Ai/player.h"
#if defined(VERSION_US_REV1)
#endif
#if defined(VERSION_US_REV1)
#include "Data/Overlays/Debug/constants_addresses.h"
#endif
#include "Data/Overlays/Debug/constants.h"
#if defined(VERSION_US_REV1)
#endif
#if defined(VERSION_US_REV1)
#endif
#if defined(VERSION_US_REV1)
#endif
#if defined(VERSION_US_REV1)
#endif
#if defined(VERSION_US_REV1)
#endif
#if defined(VERSION_US_REV1)
#include "Data/Overlays/Debug/constants_addresses.h"
#endif
#include "Common/volume_menu_resources.h"
#include "Engine/Audio/voice.h"
#include "Common/gameplay_sound_table.h"
#if defined(VERSION_DE) || defined(VERSION_US) || defined(VERSION_US_REV1) || defined(VERSION_EU) || defined(VERSION_EU_X)
#if defined(VERSION_EU) || defined(VERSION_EU_X)
#endif
#endif
#if defined(VERSION_DE) || defined(VERSION_US) || defined(VERSION_US_REV1) || defined(VERSION_EU) || defined(VERSION_EU_X)
#if defined(VERSION_EU) || defined(VERSION_EU_X)
#endif
#endif
#if defined(VERSION_DE) || defined(VERSION_US) || defined(VERSION_US_REV1) || defined(VERSION_EU) || defined(VERSION_EU_X)
#if defined(VERSION_EU) || defined(VERSION_EU_X)
#endif
#endif
#if defined(VERSION_DE) || defined(VERSION_US) || defined(VERSION_US_REV1) || defined(VERSION_EU) || defined(VERSION_EU_X)
#if defined(VERSION_EU) || defined(VERSION_EU_X)
#endif
#endif
#if defined(VERSION_EU) || defined(VERSION_EU_X)
#endif
#if defined(VERSION_EU) || defined(VERSION_EU_X)
#endif
#if defined(VERSION_EU) || defined(VERSION_EU_X)
#endif
#if defined(VERSION_EU) || defined(VERSION_EU_X)
#endif
#if defined(VERSION_EU) || defined(VERSION_EU_X)
#endif
#include "Menu/pak_preview_views.h"
#if defined(VERSION_EU) || defined(VERSION_EU_X)
#endif
#include "Common/texture_request.h"
#include "Menu/Pak/pak_menu_entries.h"
#include "Audio/voice.h"
#include "Menu/menu_event_handlers.h"
#include "Ovlgame/menu_handlesessionoptionpage.h"
#include "Engine/volume.h"

/* G_PAKFORMATSPACEDINT2DIGITS.CPP */

#if defined(VERSION_DE) || defined(VERSION_US) || defined(VERSION_US_REV1)
const char g_volumePositiveStepPaddedFormat[6] =
    "  %2d";
#endif

/* G_PAKFORMATSPACEDINT3DIGITS.CPP */

#if defined(VERSION_DE) || defined(VERSION_US) || defined(VERSION_US_REV1)
const char g_volumeNegativeStepPaddedFormat[5] =
    " %3d";
#endif

/* PAK_FORMATMUSICPREVIEW_DATA.CPP */

#if defined(VERSION_US)
const char g_musicPreviewValueFormat_de[4] = "%2d";
#endif
#if defined(VERSION_DE)
const char g_musicPreviewPaddedIntFormatText[4] = "%2d\000";
#endif


#if defined(VERSION_US_REV1)
const unsigned char g_musicPreviewPaddedIntFormat[4] = {
    0x25, 0x32, 0x64, 0x00,
};
#endif

/* PLAYEROPTION.CPP */
#if defined(VERSION_EU) || defined(VERSION_EU_X)
const char k_playerOptionPaddedDecimalText[6] =
    "  %2d";
#endif

/* PAK_UPDATETHIRDVOLUMELABEL_DATA.CPP */

#if defined(VERSION_EU) || defined(VERSION_EU_X)
const char g_volumeLabelSpacedStepFormat[5] =
    " %3d";
#endif

/* PAK_FORMATMUSICPREVIEW_DATA.CPP */

#if defined(VERSION_EU) || defined(VERSION_EU_X)
const char k_pakFormatmusicpreviewDataConstantWords[4] =
    "%2d";
#endif



/* G_PAKFORMATINTZEROPADDEDSIXDIGITS.CPP */

#if defined(VERSION_US_REV1)
const char g_menuScaledLabelValueFormat[5] =
    "%06d";
#endif

/* PAK_SYNCPRIMARYBYTEOPTION_DATA.CPP */

#if defined(VERSION_US_REV1)
const char k_pakSyncprimarybyteoptionDataTextBytes[5] = "%03d";
#endif

/* MODEL.CPP */


#if defined(VERSION_US_REV1)
/**
 * Edits one field of the model record under the player's camera from a debug menu row and shows the new value.
 *
 * @behavior Start opens the next menu instead. Otherwise, for the model of the floor polygon under the camera, it reads the field, steps it by
 *    left or right input wrapping within 0 to maximum, stores it and prints it divided by displayDivisor into
 *    the last six label characters. With apply-to-all on, it copies the value into every model record.
 * @param label Menu row whose text shows the value.
 * @param menu Menu block with the controller and the player.
 * @param third Menu argument passed on to the start press path.
 * @param wrap Field type: 0 byte, 1 int, 2 float.
 * @param fieldOffset Byte offset of the field in the model record.
 * @param step Adjustment step.
 * @param maximum Largest value.
 * @param displayDivisor Divisor applied to the displayed value.
 * @return 0, or the result of Menu_TryCreateMenu when start was pressed.
 * @hazard The field is addressed by raw byte offset and is not checked against the type or record size.
 */
s32 Pak_AdjustModelField(MenuBuildEntry *label, MenuBuildState *menu, s32 third, s32 wrap, s32 fieldOffset, s32 step, s32 maximum, f32 displayDivisor) {
    u16 *floorModel;
    s32 recordIndex;
    s32 modelRecordIndexOrLimit;
    char *text;
    s32 length;
    u8 *fieldAddress;
    s32 fieldValue;
    struct GameplayCamera *camera;
    Player *player;
    OptionEditContext *modelPack;
    ModelEditRecord *record;
    s32 recordCount;
    fieldValue = 0;
    if (Control_IsStartPressed((struct ControllerProfile *)menu->input) != 0) {
        return Menu_TryCreateMenu(label, menu, third);
    }
    player = (Player *)menu->player;
    if (player != NULL) {
        camera = player->camera;
        if (camera != NULL) {
            floorModel = (u16 *)camera->floorPoly;
            if (floorModel != 0) {
                fieldAddress = Scene_GetModelRecordByIndexPointer(&g_world, floorModel) + fieldOffset;
                switch (wrap) { /* irregular */
                case 0:
                    fieldValue = *fieldAddress;
                    fieldValue = Menu_AdjustValue(menu, fieldValue, step, 0, maximum, 1);
                    *fieldAddress = fieldValue;
                    break;
                case 1:
                    fieldValue = *(s32 *)fieldAddress;
                    fieldValue = Menu_AdjustValue(menu, fieldValue, step, 0, maximum, wrap);
                    *(s32 *)fieldAddress = fieldValue;
                    break;
                case 2:
                    fieldValue = (s32)*(f32 *)fieldAddress;
                    modelRecordIndexOrLimit = maximum;
                    fieldValue = Menu_AdjustValue(menu, fieldValue, step, 0, modelRecordIndexOrLimit, 1);
                    *(f32 *)fieldAddress = fieldValue;
                    break;
                }
                text = *(char **)label->table;
                length=Menu_CountLineChars((struct MenuBuildEntry *)label);
                length-=6;
                Libc_FormatString(text + length, &g_menuScaledLabelValueFormat, (s32) ((f32) fieldValue / displayDivisor));
                if (g_modelEditorApplyToAllRecords != 0) {
                    modelPack = (OptionEditContext *)SetN64_GetPackSection(g_modelEditPack, 0);
                    modelRecordIndexOrLimit = 0;
                    recordCount = modelPack->count;
                    record = modelPack->records;
                    if (recordCount > 0) {
                      do {
                        fieldAddress = record[modelRecordIndexOrLimit].bytes + fieldOffset;
                        switch (wrap) {
                        case 0: *fieldAddress = fieldValue; break;
                        case 1: *(s32 *)fieldAddress = fieldValue; break;
                        case 2: *(f32 *)fieldAddress = fieldValue; break;
                        }
                        modelRecordIndexOrLimit += 1;
                      } while (modelRecordIndexOrLimit < recordCount);
                    }
                }
            }
        }
    }
    return 0;
}
#endif


/**
 * Menu action that silences the music and tears the current match down to the front end.
 *
 * @behavior Requests music sequence -1, lifts the music ducking, stops the music and resets the match
 *    controllers: rumble and player controllers are freed, team modes cleared and the session retargeted.
 * @return 1 always.
 */
s32 Pak_StopMusicAndResetMatch(void) {
    SoundElement_SetMusicPlaybackEnabled(-1);
    SoundElement_DisableMusicGainOverride();
    SoundElement_StopMusic();
    Match_ResetMatchControllerState(&g_gameSession);
    return 1;
}

/**
 * Menu callback that stamps the value 4 into a record's leading half word.
 *
 * @behavior Writes 4 into record[0].
 * @param record Record to change.
 */
void Pak_SetRecordTypeFour(s16 *record) {
    record[0] = 4;
}

#if defined(VERSION_US_REV1)
/**
 * Debug menu row for the red color byte of the selected model.
 *
 * @behavior Calls Pak_AdjustModelField on the byte at offset 0 with step 1, range 0 to 255.
 * @param first Menu row whose text shows the value.
 * @param second Menu state.
 * @param third Menu argument.
 */
void Pak_AdjustDebugRed(void *first, void *second, void *third) {
    Pak_AdjustModelField(first, second, third, 0, 0, 1, 0xFF, (1.0f));
}

/**
 * Debug menu row for the green color byte of the selected model.
 *
 * @behavior Calls Pak_AdjustModelField on the byte at offset 1 with step 1, range 0 to 255.
 * @param first Menu row whose text shows the value.
 * @param second Menu state.
 * @param third Menu argument.
 */
void Pak_AdjustDebugGreen(void *first, void *second, void *third) {
    Pak_AdjustModelField(first, second, third, 0, 1, 1, 0xFF, (1.0f));
}

/**
 * Debug menu row for the blue color byte of the selected model.
 *
 * @behavior Calls Pak_AdjustModelField on the byte at offset 2 with step 1, range 0 to 255.
 * @param first Menu row whose text shows the value.
 * @param second Menu state.
 * @param third Menu argument.
 */
void Pak_AdjustDebugBlue(void *first, void *second, void *third) {
    Pak_AdjustModelField(first, second, third, 0, 2, 1, 0xFF, (1.0f));
}

/**
 * Debug menu row for the thickness of the selected model.
 *
 * @behavior Calls Pak_AdjustModelField on the int field at offset 8 with step 10, range 0 to 2000.
 * @param first Menu row whose text shows the value.
 * @param second Menu state.
 * @param third Menu argument.
 */
void Pak_AdjustDebugThickness(void *first, void *second, void *third) {
    Pak_AdjustModelField(first, second, third, 1, 8, 10, 2000, (1.0f));
}

/**
 * Debug menu row for the far clip distance of the selected model.
 *
 * @behavior Calls Pak_AdjustModelField on the float field at offset 16 with step 102, range 0 to 0xA000, shown
 *    divided by 10.24.
 * @param first Menu row whose text shows the value.
 * @param second Menu state.
 * @param third Menu argument.
 */
void Pak_AdjustDebugFarClip(void *first, void *second, void *third) {
    Pak_AdjustModelField(first, second, third, 2, 16, 102, 0xA000, (10.239999771118164f));
}

/**
 * Debug menu row for the field of view angle of the selected model.
 *
 * @behavior Calls Pak_AdjustModelField on the float field at offset 20 with step 1, range 0 to 180.
 * @param first Menu row whose text shows the value.
 * @param second Menu state.
 * @param third Menu argument.
 */
void Pak_AdjustDebugFieldOfViewAngle(void *first, void *second, void *third) {
    Pak_AdjustModelField(first, second, third, 2, 20, 1, 180, (1.0f));
}
#endif

/* G_PAKENCODEDWORDS.CPP */


/* G_MENUBOXCORNERS.CPP */
#if defined(VERSION_US_REV1)
unsigned int g_artsendModeOnTextPointer[1] = {
    (unsigned int)&g_artsendModeOnText[4],
};
#endif

/* S_PERSONTEXT.CPP */
#if defined(VERSION_US_REV1)
void *g_artsendModeOffTextPointer[1] = {
    s_artsendModeOffText,
};

#endif

/* PAK_UPDATEOWNERMODETEXT_DATA.CPP */
#if defined(VERSION_US_REV1)
void *g_pakUpdateOwnerModeTextData[1] = {
    s_personText,
};

#endif

/* S_WEAPONHIDDENTEXT.CPP */

#if defined(VERSION_US_REV1)
void * s_thirdPersonDebugText_PointerWord[1] = {
    (void *)&s_thirdPersonDebugText,
};

#endif

/* S_WEAPONVISTEXT.CPP */

#if defined(VERSION_US_REV1)
void * s_weaponHiddenText_PointerWord[1] = {
    (void *)&s_weaponHiddenText,
};

#endif

/* S_SHADOWSTEXT.CPP */
#if defined(VERSION_US_REV1)
void *g_weaponVisTextPointer[1] = {
    s_weaponVisText,
};

#endif

/* S_SHADOWSOFFTEXT.CPP */

#if defined(VERSION_US_REV1)
void * s_shadowsText_PointerWord[1] = {
    (void *)&s_shadowsText,
};

#endif

/* S_EDITFOGTEXT.CPP */

#if defined(VERSION_US_REV1)
void * s_shadowsOffText_PointerWord[1] = {
    (void *)&s_shadowsOffText,
};

#endif

/* G_EDITFOGTEXTPOINTER.CPP */
#if defined(VERSION_US_REV1)
void *g_editFogTextPointer[1] = {
    s_editFogText,
};
#endif

/* S_EDITLIGHTTEXT.CPP */

#if defined(VERSION_US_REV1)
#endif

/* S_INFINITEAMMOTEXT.CPP */

#if defined(VERSION_US_REV1)
void * s_editLightText_PointerWord[1] = {
    (void *)&s_editLightText,
};

#endif

/* S_INFINITEAMMOOFFTEXT.CPP */

#if defined(VERSION_US_REV1)
void * s_infiniteAmmoText_PointerWord[1] = {
    (void *)&s_infiniteAmmoText,
};

#endif

/* S_FANCYLIGHTINGTEXT.CPP */

#if defined(VERSION_US_REV1)
void * s_infiniteAmmoOffText_PointerWord[1] = {
    (void *)&s_infiniteAmmoOffText,
};

#endif

/* S_FANCYLIGHTINGOFFTEXT.CPP */

#if defined(VERSION_US_REV1)
void * s_fancyLightingText_PointerWord[1] = {
    (void *)&s_fancyLightingText,
};

#endif

/* G_DEBUGCOLORTHICKNESSLABELS.CPP */

#if defined(VERSION_US_REV1)
DebugColorThicknessLabels g_debugColorThicknessLabels = {
    (unsigned int)s_fancyLightingOffText,
    {
        0x72, 0x65, 0x64, 0x20, 0x20, 0x20, 0x20, 0x20, 0x20, 0x20, 0x20, 0x20, 0x20, 0x20, 0x20, 0x20,
        0x00, 0x00, 0x00, 0x00,
    },
    (unsigned int)&g_debugColorThicknessLabels.redText[0],
    {
        0x67, 0x72, 0x65, 0x65, 0x6E, 0x20, 0x20, 0x20, 0x20, 0x20, 0x20, 0x20, 0x20, 0x20, 0x20, 0x20,
        0x00, 0x00, 0x00, 0x00,
    },
    (unsigned int)&g_debugColorThicknessLabels.greenText[0],
    {
        0x62, 0x6C, 0x75, 0x65, 0x20, 0x20, 0x20, 0x20, 0x20, 0x20, 0x20, 0x20, 0x20, 0x20, 0x20, 0x20,
        0x00, 0x00, 0x00, 0x00,
    },
    (unsigned int)&g_debugColorThicknessLabels.blueText[0],
    {
        0x74, 0x68, 0x69, 0x63, 0x6B, 0x6E, 0x65, 0x73, 0x73, 0x20, 0x20, 0x20, 0x20, 0x20, 0x20, 0x20,
        0x00, 0x00, 0x00, 0x00,
    },
    (unsigned int)&g_debugColorThicknessLabels.thicknessText[0],
};
#endif

/* S_FARCLIPTEXT.CPP */

#if defined(VERSION_US_REV1)
#endif

/* G_DEBUGFIELDOFVIEWLABEL.CPP */

#if defined(VERSION_US_REV1)
DebugFieldOfViewLabel g_debugFieldOfViewLabel = {
    (unsigned int)s_farClipText,
    {
        0x66, 0x6F, 0x76, 0x20, 0x20, 0x20, 0x20, 0x20, 0x20, 0x20, 0x20, 0x20, 0x20, 0x20, 0x20, 0x20,
        0x00, 0x00, 0x00, 0x00,
    },
    (unsigned int)&g_debugFieldOfViewLabel.fieldOfViewText[0],
};
#endif

/* S_AFFECTALLREGIONSTEXT.CPP */

#if defined(VERSION_US_REV1)
#endif

/* G_DEBUGAMBIENTCOLORLABEL.CPP */

#if defined(VERSION_US_REV1)
DebugColorLabel g_debugAmbientColorLabel = {
    (unsigned int)s_affectAllRegionsText,
    {
        0x61, 0x6D, 0x62, 0x20, 0x72, 0x65, 0x64, 0x20, 0x20, 0x20, 0x30, 0x30, 0x30, 0x00, 0x00, 0x00,
    },
    (unsigned int)&g_debugAmbientColorLabel.redText[0],
};
#endif

/* S_AMBGREENTEXT.CPP */


/* G_AMBGREENTEXTPOINTER.CPP */
#if defined(VERSION_US_REV1)
void *g_ambGreenTextPointer[1] = {
    s_ambGreenText,
};
#endif

/* S_AMBBLUETEXT.CPP */

#if defined(VERSION_US_REV1)
#endif

/* G_DEBUGDIRECTIONALCOLORLABEL.CPP */

#if defined(VERSION_US_REV1)
DebugColorLabel g_debugDirectionalColorLabel = {
    (unsigned int)s_ambBlueText,
    {
        0x64, 0x69, 0x72, 0x20, 0x72, 0x65, 0x64, 0x20, 0x20, 0x20, 0x30, 0x30, 0x30, 0x00, 0x00, 0x00,
    },
    (unsigned int)&g_debugDirectionalColorLabel.redText[0],
};
#endif

/* S_DIRGREENTEXT.CPP */


/* G_DIRGREENANDBLUELABELTEXT.CPP */
#if defined(VERSION_US_REV1)
void *g_dirGreenTextPointer[1] = {
    s_dirGreenText,
};

#endif

/* S_ALLREGIONSTEXT.CPP */

#if defined(VERSION_US_REV1)
void * g_SAllregionstextEncodedWords[1] = {
    (void *)&g_dirBlueLabelText,
};

#endif

/* PAK_UPDATECHOICETEXT_DATA.CPP */
#if defined(VERSION_US_REV1)
void *g_pakUpdateChoiceTextData[1] = {
    s_allRegionsText,
};

#endif

/* OPTION_DATA.CPP */
#if defined(VERSION_US_REV1)
void *g_singleRegionTextPointer[1] = {
    g_singleRegionText,
};

#endif

/* G_DEBUGLEVELLABEL.CPP */

#if defined(VERSION_US_REV1)
struct {
    unsigned int titleTextPointer;
    unsigned char levelText[24];
    unsigned int levelTextPointer;
} g_debugLevelLabel = {
    (unsigned int)s_sendAllLinksText,
    {
        0x6C, 0x65, 0x76, 0x65, 0x6C, 0x20, 0x20, 0x20, 0x20, 0x20, 0x20, 0x20, 0x20, 0x20, 0x3A, 0x20,
        0x20, 0x20, 0x20, 0x20, 0x20, 0x00, 0x00, 0x00,
    },
    (unsigned int)&g_debugLevelLabel.levelText[0],
};
#endif

/* S_LODCHGDISTTEXT.CPP */

#if defined(VERSION_US_REV1)
#endif

/* S_GLOBALSCALERTEXT.CPP */

#if defined(VERSION_US_REV1)
void * s_lodChgDistText_PointerWord[1] = {
    (void *)&s_lodChgDistText,
};

#endif

/* S_MUSICNONETEXT.CPP */

#if defined(VERSION_US_REV1)
void * s_globalScalerText_PointerWord[1] = {
    (void *)&s_globalScalerText,
};

#endif

/* G_DEBUGLABELBLANKSTORAGE.CPP */

#if defined(VERSION_US_REV1)
struct {
    unsigned int titleTextPointer;
    unsigned char blankText[48];
    unsigned int blankTextPointer;
} g_debugLabelBlankStorage = {
    (unsigned int)s_musicNoneText,
    {
        0x20, 0x20, 0x20, 0x20, 0x20, 0x20, 0x20, 0x20, 0x20, 0x20, 0x20, 0x20, 0x20, 0x20, 0x20, 0x20,
        0x20, 0x20, 0x20, 0x20, 0x20, 0x20, 0x20, 0x20, 0x20, 0x20, 0x20, 0x20, 0x20, 0x20, 0x20, 0x20,
        0x20, 0x20, 0x20, 0x20, 0x20, 0x20, 0x20, 0x20, 0x20, 0x20, 0x20, 0x20, 0x20, 0x00, 0x00, 0x00,
    },
    (unsigned int)&g_debugLabelBlankStorage.blankText[0],
};
#endif

/* PAK_TOGGLETEXTCHOICE_DATA.CPP */

#if defined(VERSION_US_REV1)
struct {
    s32 g_modelEditorApplyToAllRecords;
    s32 g_menuSavedAudioSelection;
    s32 g_musicPreviewMenuActive;
    s32 g_menuMusicPreviewSelection;
    s32 g_menuBinaryChoice;
} g_pakToggleTextChoiceData __attribute__((aligned(4))) = {
    0,
    -1,
    0,
    16,
    1
};
typedef char g_pakToggleTextChoiceDataSizeCheck[(sizeof(g_pakToggleTextChoiceData) == 20) ? 1 : -1];
#endif

/* PAK_RESUMEMENUAUDIO.CPP */


struct SoundVoicePool;

/**
 * Menu action that brings game audio back when leaving a paused menu.
 *
 * @behavior Restarts the looping sounds of the paused voice pool, lifts the music ducking and re-enables the
 *    periodic track sound.
 * @return 1 always.
 */
s32 Pak_ResumeMenuAudio(void) {
    SoundVoicePool_Resume(SoundVoicePool_GetGlobalState());
    SoundElement_DisableMusicGainOverride();
    SoundElement_EnablePeriodicSound();
    return 1;
}

/**
 * Menu action that does nothing but accept the selection.
 *
 * @behavior No side effects.
 * @return 1 always.
 */
s32 Pak_ReturnCallbackSuccess(void) {
    return 1;
}

#if defined(VERSION_DE) || defined(VERSION_US) || defined(VERSION_US_REV1)

/**
 * Menu action that opens the pause inventory menu.
 *
 * @behavior Builds the menu from its definition with the layout of the current menu and adds it to the owner.
 * @param first Unused.
 * @param second Current menu, whose layout parameters the new menu takes.
 * @param third Owner list that receives the new menu.
 * @return 1 always.
 */
s32 Pak_AllocateMenuFirst(void *first, void *second, void *third) {
    Menu_AllocateMenu(third, second, g_pauseInventoryMenuResource);
    return 1;
}


/**
 * Menu action that opens the bottom row dialog.
 *
 * @behavior Builds the menu from its definition with the layout of the current menu and adds it to the owner.
 * @param first Unused.
 * @param second Current menu, whose layout parameters the new menu takes.
 * @param third Owner list that receives the new menu.
 * @return 1 always.
 */
s32 Pak_AllocateMenuSecond(void *first, void *second, void *third) {
#if defined(VERSION_EU)
    Menu_AllocateMenu(third, second, g_pauseOptionsMenuResource_eu);
#elif defined(VERSION_EU_X)
    Menu_AllocateMenu(third, second, g_pauseOptionsMenuResource_eu_x);
#else
    Menu_AllocateMenu(third, second, g_initialDialogBottomRowResource);
#endif
    return 1;
}


/**
 * Menu action that opens the top row dialog.
 *
 * @behavior Builds the menu from its definition with the layout of the current menu and adds it to the owner.
 * @param first Unused.
 * @param second Current menu, whose layout parameters the new menu takes.
 * @param third Owner list that receives the new menu.
 * @return 1 always.
 */
s32 Pak_AllocateMenuThird(void *first, void *second, void *third) {
#if defined(VERSION_EU)
    Menu_AllocateMenu(third, second, g_initialDialogBottomRowResource);
#elif defined(VERSION_EU_X)
    Menu_AllocateMenu(third, second, g_initialDialogBottomRowResource);
#else
    Menu_AllocateMenu(third, second, g_initialDialogTopRowResource);
#endif
    return 1;
}


/**
 * Menu action that opens the middle row dialog.
 *
 * @behavior Builds the menu from its definition with the layout of the current menu and adds it to the owner.
 * @param first Unused.
 * @param second Current menu, whose layout parameters the new menu takes.
 * @param third Owner list that receives the new menu.
 * @return 1 always.
 */
s32 Pak_AllocateMenuFourth(void *first, void *second, void *third) {
#if defined(VERSION_EU)
    Menu_AllocateMenu(third, second, g_initialDialogTopRowResource);
#elif defined(VERSION_EU_X)
    Menu_AllocateMenu(third, second, g_initialDialogTopRowResource);
#else
    Menu_AllocateMenu(third, second, g_initialDialogMiddleRowResource);
#endif
    return 1;
}


/**
 * Menu action that opens the volume settings menu.
 *
 * @behavior Builds the menu from its definition with the layout of the current menu and adds it to the owner.
 * @param first Unused.
 * @param second Current menu, whose layout parameters the new menu takes.
 * @param third Owner list that receives the new menu.
 * @return 1 always.
 */
s32 Pak_AllocateMenuFifth(void *first, void *second, void *third) {
#if defined(VERSION_EU)
    Menu_AllocateMenu(third, second, g_initialDialogMiddleRowResource);
#elif defined(VERSION_EU_X)
    Menu_AllocateMenu(third, second, g_initialDialogMiddleRowResource);
#else
    Menu_AllocateMenu(third, second, g_volumeSettingsMenuResource);
#endif
    return 1;
}
#endif

/* PAK_RESTOREAUDIOANDCLOSEMENU.CPP */

#if defined(VERSION_EU) || defined(VERSION_EU_X)

/**
 * Leaves the music preview menu and restores the earlier audio state.
 *
 * @behavior Stops all audio, sets the voice mix value to 0, ducks the music again when the preview was active,
 *    requests the saved music sequence, sets the menu control flag and creates the next menu.
 * @param first Menu callback argument.
 * @param second Menu state.
 * @param third Menu argument.
 * @return The result of Menu_TryCreateMenu.
 */
s32 Pak_RestoreAudioAndCloseMenu(void *first, void *second, void *third) {
    SoundElement_StopAudioExceptKey(-1);
    SoundElement_SetVoiceMixValue(0);
    if (g_musicPreviewMenuActive != 0) {
        SoundElement_EnableMusicGainOverride();
    }
    SoundElement_SetMusicPlaybackEnabled(g_menuSavedAudioSelection);
    Control_SetMenuControlFlag();
    return Menu_TryCreateMenu(first, second, third);
}

/**
 * Menu row handler for the speech volume option.
 *
 * @behavior Steps the saved speech volume byte by 8 with left or right input, clamped to 0 to 255, and turns
 *    247 into 248.
 * @param first Unused.
 * @param second Menu state.
 * @return 0 always.
 * @note Clamping at 255 then stepping down gives 247; the 248 fixup keeps the value on a whole step.
 */
s32 Pak_AdjustSpeechVolume(void *first, void *second) {
    u8 *option = &g_gameSettings.volume[2];
    s32 value = *option;

    value = Menu_AdjustValue(second, value, 8, 0, 0xFF, 0);
    if (value == 247) {
        value = 248;
    }
    *option = value;
    return 0;
}
#endif

#if defined(VERSION_DE) || defined(VERSION_US) || defined(VERSION_US_REV1)
/**
 * Leaves the music preview menu and restores the earlier audio state.
 *
 * @behavior Stops all audio, sets the voice mix value to 0, ducks the music again when the preview was active,
 *    requests the saved music sequence, sets the menu control flag and creates the next menu.
 * @param first Menu callback argument.
 * @param second Menu state.
 * @param third Menu argument.
 * @return The result of Menu_TryCreateMenu.
 */
s32 Pak_RestoreAudioAndCloseMenu(void *first, void *second, void *third) {
    SoundElement_StopAudioExceptKey(-1);
    SoundElement_SetVoiceMixValue(0);
    if (g_musicPreviewMenuActive != 0) {
        SoundElement_EnableMusicGainOverride();
    }
    SoundElement_SetMusicPlaybackEnabled(g_menuSavedAudioSelection);
    Control_SetMenuControlFlag();
    return Menu_TryCreateMenu(first, second, third);
}

/**
 * Menu row handler for the speech volume option.
 *
 * @behavior Steps the saved speech volume byte by 8 with left or right input, clamped to 0 to 255, and turns
 *    247 into 248.
 * @param first Unused.
 * @param second Menu state.
 * @return 0 always.
 * @note Clamping at 255 then stepping down gives 247; the 248 fixup keeps the value on a whole step.
 */
s32 Pak_AdjustSpeechVolume(void *first, void *second) {
    u8 *option = &g_gameSettings.volume[2];
    s32 value = *option;

    value = Menu_AdjustValue(second, value, 8, 0, 0xFF, 0);
    if (value == 247) {
        value = 248;
    }
    *option = value;
    return 0;
}
#endif

/* PAK_UPDATETHIRDVOLUMELABEL.CPP */

#if defined(VERSION_DE) || defined(VERSION_US) || defined(VERSION_US_REV1) || defined(VERSION_EU) || defined(VERSION_EU_X)
#if defined(VERSION_EU) || defined(VERSION_EU_X)
#define VOLUME_BYTE g_gameSettings.volume[2]
#else
#define VOLUME_BYTE g_gameSettings.volume[2]
#endif
/**
 * Shows the speech volume as a step relative to the middle setting.
 *
 * @behavior The step is (volume byte - 128) / 8. Steps 0, 15 and -16 select fixed neutral, maximum and minimum
 *    labels; others format the signed step into the last four characters of the value text.
 * @param field Label field to update.
 * @return 0 always.
 */
s32 Pak_UpdateSpeechVolumeLabel(MenuBuildEntry *field) {
    s32 step = (VOLUME_BYTE - 128) / 8;
    char *text;

    if (step == 0) {
        field->table = &g_speechVolumeNeutralLabel;
    } else if (step == 15) {
        field->table = &g_speechVolumeMaximumLabel;
    } else if (step == -16) {
        field->table = &g_speechVolumeMinimumLabel;
    } else if (step > 0) {
        field->table = &g_speechVolumeText;
#if defined(VERSION_EU) || defined(VERSION_EU_X)
        text = field->strings[g_gameSettings.language];
        Defs_FormatIntegerValue(text + (Menu_CountLineChars(field) - 4), g_volumePositiveStepFormat, step);
#else
        text = *field->strings;
        Defs_FormatIntegerValue(text + (Menu_CountLineChars(field) - 4), g_volumePositiveStepPaddedFormat, step);
#endif
    } else {
        field->table = &g_speechVolumeText;
#if defined(VERSION_EU) || defined(VERSION_EU_X)
        text = field->strings[g_gameSettings.language];
        Defs_FormatIntegerValue(text + (Menu_CountLineChars(field) - 4), g_volumeNegativeStepFormat, step);
#else
        text = *field->strings;
        Defs_FormatIntegerValue(text + (Menu_CountLineChars(field) - 4), g_volumeNegativeStepPaddedFormat, step);
#endif
    }
    return 0;
}

#endif

/* Keep this source unit's macros local to its body. */
#undef VOLUME_BYTE

/* PAK_ADJUSTVOLUMESLOTZERO.CPP */



/**
 * Menu row handler for the music volume option.
 *
 * @behavior Steps the saved music volume byte by 8, clamped to 0 to 255, turns 247 into 248, and requests music
 *    sequence 1 when none is requested.
 * @param entry Unused.
 * @param menu Menu state.
 * @return 0 always.
 */
s32 Pak_AdjustMusicVolume(void *entry, void *menu) {
    s32 volume;
    volume = g_gameSettings.volume[0];
    volume = Menu_AdjustValue(menu, volume, 8, 0, 0xFF, 0);
    if(volume==247)volume=248;
    g_gameSettings.volume[0]=volume;
    if (SoundElement_GetMusicPlaybackEnabled() <= 0) {
        SoundElement_SetMusicPlaybackEnabled(1);
    }
    return 0;
}

/* PAK_UPDATEFIRSTVOLUMELABEL.CPP */

#if defined(VERSION_DE) || defined(VERSION_US) || defined(VERSION_US_REV1) || defined(VERSION_EU) || defined(VERSION_EU_X)
#if defined(VERSION_EU) || defined(VERSION_EU_X)
#define VOLUME_BYTE g_gameSettings.volume[0]
#else
#define VOLUME_BYTE g_gameSettings.volume[0]
#endif
/**
 * Shows the music volume as a step relative to the middle setting.
 *
 * @behavior The step is (volume byte - 128) / 8. Steps 0, 15 and -16 select fixed neutral, maximum and minimum
 *    labels; others format the signed step into the last four characters of the value text.
 * @param field Label field to update.
 * @return 0 always.
 */
s32 Pak_UpdateMusicVolumeLabel(MenuBuildEntry *field) {
    s32 step = (VOLUME_BYTE - 128) / 8;
    char *text;

    if (step == 0) {
#if defined(VERSION_EU) || defined(VERSION_EU_X)
        field->table = g_volumeZeroNeutralLabels;
#else
        field->table = &g_volumeZeroNeutralLabelFixed;
#endif
    } else if (step == 15) {
#if defined(VERSION_EU) || defined(VERSION_EU_X)
        field->table = g_volumeZeroMaximumLabels;
#else
        field->table = &g_volumeZeroMaximumLabelFixed;
#endif
    } else if (step == -16) {
#if defined(VERSION_EU) || defined(VERSION_EU_X)
        field->table = g_volumeZeroMinimumLabels;
#else
        field->table = &g_volumeZeroMinimumLabelFixed;
#endif
    } else if (step > 0) {
#if defined(VERSION_EU) || defined(VERSION_EU_X)
        field->table = g_volumeZeroValueLabels;
        text = field->strings[g_gameSettings.language];
        Defs_FormatIntegerValue(text + (Menu_CountLineChars(field) - 4), g_volumePositiveStepFormat, step);
#else
        field->table = &g_volumeZeroValueLabelFixed;
        text = *field->strings;
        Defs_FormatIntegerValue(text + (Menu_CountLineChars(field) - 4), g_volumePositiveStepPaddedFormat, step);
#endif
    } else {
#if defined(VERSION_EU) || defined(VERSION_EU_X)
        field->table = g_volumeZeroValueLabels;
        text = field->strings[g_gameSettings.language];
        Defs_FormatIntegerValue(text + (Menu_CountLineChars(field) - 4), g_volumeNegativeStepFormat, step);
#else
        field->table = &g_volumeZeroValueLabelFixed;
        text = *field->strings;
        Defs_FormatIntegerValue(text + (Menu_CountLineChars(field) - 4), g_volumeNegativeStepPaddedFormat, step);
#endif
    }
    return 0;
}

#endif

/* Keep this source unit's macros local to its body. */
#undef VOLUME_BYTE

/* PAK_ADJUSTVOLUMESLOTONE.CPP */


/**
 * Menu row handler for the sound effects volume option.
 *
 * @behavior Steps the saved effects volume byte by 8 with left or right input, clamped to 0 to 255, and turns
 *    247 into 248.
 * @param first Unused.
 * @param second Menu state.
 * @return 0 always.
 */
s32 Pak_AdjustSoundEffectsVolume(void *first, void *second) {
    u8 *option = &g_gameSettings.volume[1];
    s32 value = *option;

    value = Menu_AdjustValue(second, value, 8, 0, 0xFF, 0);
    if (value == 247) {
        value = 248;
    }
    *option = value;
    return 0;
}

/* PAK_FORMATVOLUMESLOTONE.CPP */

#if defined(VERSION_EU) || defined(VERSION_EU_X)

/**
 * Shows the sound effects volume as a step relative to the middle setting.
 *
 * @behavior The step is (volume byte - 128) / 8. Steps 0, 15 and -16 select fixed neutral, maximum and minimum
 *    labels; others format the signed step into the last four characters of the value text.
 * @param field Label field to update.
 * @return 0 always.
 */
s32 Pak_FormatSoundEffectsVolume(struct MenuBuildEntry *field) {
    s32 step = (g_gameSettings.volume[1] - 128) / 8;
    char *text;

    if (step == 0) {
        field->table = g_soundEffectsVolumeNeutralLabel;
    } else if (step == 15) {
        field->table = g_soundEffectsVolumeMaximumLabel;
    } else if (step == -16) {
        field->table = g_soundEffectsVolumeMinimumLabel;
    } else if (step > 0) {
        field->table = g_sfxVolumeText;
        text = field->strings[g_gameSettings.language];
        Defs_FormatIntegerValue(text + (Menu_CountLineChars(field) - 4), g_volumePositiveStepFormat, step);
    } else {
        field->table = g_sfxVolumeText;
        text = field->strings[g_gameSettings.language];
        Defs_FormatIntegerValue(text + (Menu_CountLineChars(field) - 4), g_volumeNegativeStepFormat, step);
    }
    return 0;
}
#endif

#if defined(VERSION_DE) || defined(VERSION_US) || defined(VERSION_US_REV1)
/**
 * Shows the sound effects volume as a step relative to the middle setting.
 *
 * @behavior The step is (volume byte - 128) / 8. Steps 0, 15 and -16 select fixed neutral, maximum and minimum
 *    labels; others format the signed step into the last four characters of the value text.
 * @param field Label field to update.
 * @return 0 always.
 */
s32 Pak_FormatSoundEffectsVolume(struct MenuBuildEntry *field) {
    s32 step = (g_gameSettings.volume[1] - 128) / 8;
    char *text;

    if (step == 0) {
        field->table = &g_soundEffectsVolumeNeutralLabel;
    } else if (step == 15) {
        field->table = &g_soundEffectsVolumeMaximumLabel;
    } else if (step == -16) {
        field->table = &g_soundEffectsVolumeMinimumLabel;
    } else if (step > 0) {
        field->table = &g_sfxVolumeText;
        text = *field->strings;
        Defs_FormatIntegerValue(text + (Menu_CountLineChars(field) - 4), g_volumePositiveStepPaddedFormat, step);
    } else {
        field->table = &g_sfxVolumeText;
        text = *field->strings;
        Defs_FormatIntegerValue(text + (Menu_CountLineChars(field) - 4), g_volumeNegativeStepPaddedFormat, step);
    }
    return 0;
}
#endif

/* PAK_SELECTMUSICPREVIEW.CPP */

#if defined(VERSION_EU) || defined(VERSION_EU_X)

/**
 * Menu row handler that steps through the music tracks and plays the one selected.
 *
 * @behavior Previous-direction buttons (mask 0x20202) step down and next-direction or confirm buttons (mask
 *    0x4D101) step up through 0 to 22, wrapping and skipping 12 to 14. It stores the choice and requests that
 *    music sequence.
 * @param unusedEvent Unused.
 * @param pThis Menu entry whose owner supplies the pressed buttons.
 * @return 0 always.
 */
s32 Pak_SelectMusicPreview(s32 unusedEvent, MenuBuildState *pThis) {
    s32 selection = g_menuMusicPreviewSelection;
    if (pThis->input->buttons & 0x20202) {
        selection--;
        if (selection < 0) {
            selection = 22;
        } else if (selection == 14) {
            selection = 11;
        }
    }
    if (pThis->input->buttons & 0x4D101) {
        selection++;
        if (selection >= 23) {
            selection = 0;
        } else if (selection == 12) {
            selection = 15;
        }
    }
    g_menuMusicPreviewSelection = selection;
    SoundElement_SetMusicPlaybackEnabled(selection);
    return 0;
}
#endif

#if defined(VERSION_DE) || defined(VERSION_US) || defined(VERSION_US_REV1)
/**
 * Menu row handler that steps through the music tracks and plays the one selected.
 *
 * @behavior Previous-direction buttons (mask 0x20202) step down and next-direction or confirm buttons (mask
 *    0x4D101) step up through 0 to 22, wrapping and skipping 12 to 14. It stores the choice and requests that
 *    music sequence.
 * @param entry Unused.
 * @param menu Menu entry whose owner supplies the pressed buttons.
 * @return 0 always.
 */
s32 Pak_SelectMusicPreview(s32 entry, struct MenuBuildEntry *menu) {
    s32 musicSelection;
    musicSelection = g_menuMusicPreviewSelection;
    if (((struct ControllerProfile *)menu->extra)->buttons & 0x20202) {
        musicSelection -= 1;
        if (musicSelection < 0) {
            musicSelection = 22;
        } else if (musicSelection == 14) {
            musicSelection = 11;
        }
    }
    if (((struct ControllerProfile *)menu->extra)->buttons & 0x4D101) {
        musicSelection += 1;
        if (musicSelection >= 23) {
            musicSelection = 0;
        } else if (musicSelection == 12) {
            musicSelection = 15;
        }
    }
    g_menuMusicPreviewSelection = musicSelection;
    SoundElement_SetMusicPlaybackEnabled(musicSelection);
    return 0;
}
#endif

/* PAK_OPENMUSICPREVIEWMENU.CPP */

#if defined(VERSION_EU) || defined(VERSION_EU_X)
/* The menu language byte selects the localized preview text. */
#define VALUE_TEXT g_musicPreviewValueText_eu
#define VALUE_FORMAT g_musicPreviewValueFormat_eu
#else
#define VALUE_TEXT ((u8 **)&g_musicPreviewValueText)
#define VALUE_FORMAT g_musicPreviewValueFormat_de
#endif

/**
 * Shows which music track is selected for preview.
 *
 * @behavior Selection 0 uses a fixed text. Others select the value text and format the number into its last two
 *    characters.
 * @param field Label field to update.
 * @return 0 always.
 */
s32 Pak_FormatMusicPreview(MenuBuildEntry *field) {
    char *text;
    if (g_menuMusicPreviewSelection == 0) {
        field->table = &g_musicPreviewFixedValueText;
    } else {
        field->table = VALUE_TEXT;
#if defined(VERSION_EU) || defined(VERSION_EU_X)
        text = field->strings[g_gameSettings.language];
#else
        text = (char *)*VALUE_TEXT;
#endif
        Defs_FormatIntegerValue(text + (Menu_CountLineChars(field) - 2),
                        VALUE_FORMAT, g_menuMusicPreviewSelection);
    }
    return 0;
}

#if defined(VERSION_EU) || defined(VERSION_EU_X)

/**
 * Menu action that enters the music preview menu.
 *
 * @behavior Turns off the periodic sound, saves the requested music sequence, requests the selected preview
 *    one, lifts the ducking, sets the voice mix value to 1, marks the preview active, clears the menu control
 *    flag and builds the preview menu.
 * @param first Unused.
 * @param second Current menu, whose layout parameters the new menu takes.
 * @param third Owner list that receives the new menu.
 * @return 1 always.
 */
s32 Pak_OpenMusicPreviewMenu(void *first, void *second, void *third) {
    SoundElement_DisablePeriodicSound();
    g_menuSavedAudioSelection = SoundElement_GetMusicPlaybackEnabled();
    SoundElement_SetMusicPlaybackEnabled(g_menuMusicPreviewSelection);
    SoundElement_DisableMusicGainOverride();
    SoundElement_SetVoiceMixValue(1);
    g_musicPreviewMenuActive = 1;
    Control_ClearMenuControlFlag();
    Menu_AllocateMenu(third, second, g_musicPreviewMenuResource);
    return 1;
}
#endif

#if defined(VERSION_DE) || defined(VERSION_US) || defined(VERSION_US_REV1)

/**
 * Menu action that enters the music preview menu.
 *
 * @behavior Turns off the periodic sound, saves the requested music sequence, requests the selected preview
 *    one, lifts the ducking, sets the voice mix value to 1, marks the preview active, clears the menu control
 *    flag and builds the preview menu.
 * @param first Unused.
 * @param second Current menu, whose layout parameters the new menu takes.
 * @param third Owner list that receives the new menu.
 * @return 1 always.
 */
s32 Pak_OpenMusicPreviewMenu(void *first, void *second, void *third) {
    SoundElement_DisablePeriodicSound();
    g_menuSavedAudioSelection = SoundElement_GetMusicPlaybackEnabled();
    SoundElement_SetMusicPlaybackEnabled(g_menuMusicPreviewSelection);
    SoundElement_DisableMusicGainOverride();
    SoundElement_SetVoiceMixValue(1);
    g_musicPreviewMenuActive = 1;
    Control_ClearMenuControlFlag();
    Menu_AllocateMenu(third, second, g_musicPreviewMenuResource);
    return 1;
}
#endif

#if defined(VERSION_US_REV1)

/**
 * Debug menu row that flips the owner between actor states 1 and 2.
 *
 * @behavior Does nothing without an owner. It swaps state 1 and 2 and leaves any other state alone.
 * @param entry Unused.
 * @param holder Holder of the owning player.
 * @return 0 always.
 */
s32 Pak_ToggleOwnerMode(void *entry, struct Holder *holder) {
    struct Player *owner = holder->owner;

    if (owner == 0) {
        return 0;
    }
    if (owner->actorState == 1) {
        owner->actorState = 2;
    } else if (owner->actorState == 2) {
        owner->actorState = 1;
    }
    return 0;
}


/**
 * Labels the owner view mode row with the current mode.
 *
 * @behavior Does nothing without an owner. State 1 selects the person view label, any other state the other
 *    label.
 * @param field Label field to update.
 * @param holder Holder of the owning player.
 * @return 0 always.
 */
s32 Pak_UpdateOwnerModeText(struct MenuBuildEntry *field, struct Holder *holder) {
    if (holder->owner == 0) {
        return 0;
    }
    if (holder->owner->actorState == 1) {
        field->text = g_ownerModePersonViewText;
    } else {
        field->text = g_ownerModeOtherText;
    }
    return 0;
}


/**
 * Menu row handler that switches the player view rendering option on or off.
 *
 * @behavior Steps g_playerViewRenderingEnabled between 0 and 1, wrapping.
 * @param first Unused.
 * @param second Menu state.
 * @return 0 always.
 */
s32 Pak_AdjustOwnerNotificationOption(void *first, void *second) {
    g_playerViewRenderingEnabled = Menu_AdjustValue(second, g_playerViewRenderingEnabled, 1, 0, 1, 1);
    return 0;
}
#endif

/* Keep this source unit's macros local to its body. */
#undef VALUE_FORMAT
#undef VALUE_TEXT

/* PAK_UPDATESCREENMODEAVAILABILITY.CPP */


/* Menu item flag set while the screen mode needs the expansion pak. */
#define MENU_ITEM_FLAG_UNAVAILABLE 0x800000



/**
 * Grays out the screen mode row unless the console has the base 4 MiB of memory, and labels it.
 *
 * @behavior Sets the entry's unavailable flag 0x800000 when memory is not exactly 4 MiB, otherwise clears it,
 *    and stores the label of the current video mode in the entry.
 * @param record Menu entry.
 * @return 0 always.
 */
s32 Pak_UpdateScreenModeAvailability(struct MenuBuildEntry *record) {
    if (Defs_GetMemorySize() != 0x400000) {
        record->flags |= 0x800000;
    } else {
        record->flags &= ~MENU_ITEM_FLAG_UNAVAILABLE;
    }
    record->resource = Frontend_GetScreenModePalette();
    return 0;
}


/**
 * Menu action that begins the screen mode change countdown.
 *
 * @behavior Calls Frontend_StartScreenModeFade, which does nothing when a countdown is already running.
 * @return 0 always.
 */
s32 Pak_StartScreenModeFade(void) {
    Frontend_StartScreenModeFade();
    return 0;
}

#if defined(VERSION_US_REV1)

/**
 * Debug menu row that turns the texture variation bypass on or off.
 *
 * @behavior Flips g_textureVariationBypassEnabled between 0 and 1.
 * @return 0 always.
 */
s32 Pak_ToggleTextureVariationBypass(void) {
    g_textureVariationBypassEnabled = g_textureVariationBypassEnabled == 0;
    return 0;
}


/**
 * Labels the texture variation bypass row with its current setting.
 *
 * @behavior Selects the enabled or disabled label.
 * @param field Label field to update.
 * @return 0 always.
 */
s32 Pak_UpdateTextureVariationBypassText(struct MenuBuildEntry *field) {
    if (g_textureVariationBypassEnabled != 0) {
        field->text = g_textureVariationBypassEnabledLabels;
    } else {
        field->text = g_textureVariationBypassDisabledLabels;
    }
    return 0;
}
#endif

/* Keep this source unit's macros local to its body. */
#undef MENU_ITEM_FLAG_UNAVAILABLE

/* PAK_ENTERPLAYEROPTIONS.CPP */


/**
 * Opens the in-game player options menu and freezes what it covers.
 *
 * @behavior Sets the menu state to 2, saves the controller setup, clears (when g_gameSettings.local is set) or
 *    sets bit 0x800000 in both actor masks, and pauses the looping sound pool.
 * @param player Player options menu entry.
 */
void Pak_EnterPlayerOptions(PlayerOptionsEntry *player) {
    s32 mask;

    player->state = 2;
    Control_SaveControllerSetup();
    mask = 0x800000;
    if (g_gameSettings.local != 0) {
        mask = 0xFF7FFFFF;
        player->actor->entries[3].flags &= mask;
        player->actor->entries[4].flags &= mask;
    } else {
        player->actor->entries[3].flags |= mask;
        player->actor->entries[4].flags |= mask;
    }
    SoundVoicePool_Pause(SoundVoicePool_GetGlobalState());
}


/**
 * Closing hook of the player options menu that gives the controllers back their saved modes.
 *
 * @behavior Calls Control_RestoreControllerSetup, which does nothing unless a setup was saved.
 */
void Pak_RestoreControllerSetup(void) {
    Control_RestoreControllerSetup();
}


/**
 * Draw hook that renders a menu's rows.
 *
 * @behavior Forwards to Menu_DrawMenuEntries.
 * @param menu Menu style.
 * @param member List member that the menu belongs to.
 */
void Pak_RenderMenuEntryCallback(struct MenuBuildState *menu, s8 *member) {
    Menu_DrawMenuEntries(menu, member);
}

/* VOLUME.CPP */

#if defined(VERSION_EU) || defined(VERSION_EU_X)
/**
 * Menu action of the EU builds that opens the pause inventory menu list.
 *
 * @behavior Builds the menu from its definition with the layout of the current menu and adds it to the owner.
 * @param first Unused.
 * @param second Current menu, whose layout parameters the new menu takes.
 * @param third Owner list that receives the new menu.
 * @return 1 always.
 */
s32 Volume_AllocateMenuOne_eu(void *first, void *second, void *third) {
    Menu_AllocateMenu(third, second, g_pauseInventoryMenuList);
    return 1;
}

/**
 * Menu action of the EU builds that opens the pause options menu.
 *
 * @behavior Builds the menu from its definition with the layout of the current menu and adds it to the owner.
 * @param first Unused.
 * @param second Current menu, whose layout parameters the new menu takes.
 * @param third Owner list that receives the new menu.
 * @return 1 always.
 */
s32 Volume_AllocateMenuTwo_eu(void *first, void *second, void *third) {
    Menu_AllocateMenu(third, second, g_pauseOptionsMenuResource_eu);
    return 1;
}

/**
 * Menu action of the EU builds that opens the bottom row dialog.
 *
 * @behavior Builds the menu from its definition with the layout of the current menu and adds it to the owner.
 * @param first Unused.
 * @param second Current menu, whose layout parameters the new menu takes.
 * @param third Owner list that receives the new menu.
 * @return 1 always.
 */
s32 Volume_AllocateMenuThree_eu(void *first, void *second, void *third) {
    Menu_AllocateMenu(third, second, g_initialDialogBottomRowResource);
    return 1;
}

/**
 * Menu action of the EU builds that opens the top row dialog.
 *
 * @behavior Builds the menu from its definition with the layout of the current menu and adds it to the owner.
 * @param first Unused.
 * @param second Current menu, whose layout parameters the new menu takes.
 * @param third Owner list that receives the new menu.
 * @return 1 always.
 */
s32 Volume_AllocateMenuFour_eu(void *first, void *second, void *third) {
    Menu_AllocateMenu(third, second, g_initialDialogTopRowResource);
    return 1;
}

/**
 * Menu action of the EU builds that opens the middle row dialog.
 *
 * @behavior Builds the menu from its definition with the layout of the current menu and adds it to the owner.
 * @param first Unused.
 * @param second Current menu, whose layout parameters the new menu takes.
 * @param third Owner list that receives the new menu.
 * @return 1 always.
 */
s32 Volume_AllocateMenuFive_eu(void *first, void *second, void *third) {
    Menu_AllocateMenu(third, second, g_initialDialogMiddleRowResource);
    return 1;
}

/**
 * Menu action of the EU builds that opens the volume settings menu list.
 *
 * @behavior Builds the menu from its definition with the layout of the current menu and adds it to the owner.
 * @param first Unused.
 * @param second Current menu, whose layout parameters the new menu takes.
 * @param third Owner list that receives the new menu.
 * @return 1 always.
 */
s32 Volume_AllocateMenuSix_eu(void *first, void *second, void *third) {
    Menu_AllocateMenu(third, second, g_volumeSettingsMenuList);
    return 1;
}
#endif

/* OPTION.CPP */
#if defined(VERSION_US_REV1)
/**
 * Debug menu row that turns editing of all model records at once on or off.
 *
 * @behavior Flips g_modelEditorApplyToAllRecords.
 * @return 0 always.
 */
s32 Pak_ToggleTextChoice(void) {
    g_modelEditorApplyToAllRecords ^= 1;
    return 0;
}
/**
 * Labels the edit-all-records row with its current setting.
 *
 * @behavior Selects the enabled or disabled label.
 * @param field Label field to update.
 * @return 0 always.
 */
s32 Pak_UpdateChoiceText(struct MenuBuildEntry *field) {
    if (g_modelEditorApplyToAllRecords != 0) {
        field->text = g_modelEditorApplyToAllEnabledText;
    } else {
        field->text = g_modelEditorApplyToAllDisabledText;
    }
    return 0;
}

/**
 * Keeps one ambient light channel and its debug menu row in step.
 *
 * @behavior A field value of -1 loads the byte from g_playerModelLighting[0].ambient[index]; otherwise the field value is stored there. The byte is
 *    mirrored to g_savedPlayerModelLighting[index] and the value printed into the last three label characters.
 * @param field Menu field whose value is -1 until first loaded.
 * @param index Color channel index.
 * @return 0 always.
 */
s32 Pak_SyncPrimaryByteOption(struct MenuBuildEntry *field, s32 index) {
    char *text = *field->strings;

    if (field->selection == -1) {
        field->selection = g_playerModelLighting[0].ambient[index];
    } else {
        g_playerModelLighting[0].ambient[index] = (u8)field->selection;
    }
    g_savedPlayerModelLighting[index] = g_playerModelLighting[0].ambient[index];
    Libc_FormatString(text + (Menu_CountLineChars(field) - 3), s_menuByteOptionValueFormat, field->selection);
    return 0;
}
/**
 * Keeps the ambient light red byte and its debug menu row in step.
 *
 * @behavior A field value of -1 loads the byte from g_playerModelLighting[0].ambient[0]; otherwise the field value is stored there. The byte is
 *    mirrored to g_savedPlayerModelLighting[0] and the value printed into the last three label characters.
 * @param field Menu field whose value is -1 until first loaded.
 * @return 0 always.
 */
s32 Pak_SyncAmbientRed(struct MenuBuildEntry *field) {
    char *text = *field->strings;

    if (field->selection == -1) {
        field->selection = g_playerModelLighting[0].ambient[0];
    } else {
        g_playerModelLighting[0].ambient[0] = (u8)field->selection;
    }
    g_savedPlayerModelLighting[0] = g_playerModelLighting[0].ambient[0];
    Libc_FormatString(text + (Menu_CountLineChars(field) - 3), s_menuByteOptionValueFormat, field->selection);
    return 0;
}
/**
 * Keeps the ambient light green byte and its debug menu row in step.
 *
 * @behavior A field value of -1 loads the byte from g_playerModelLighting[0].ambient[1]; otherwise the field value is stored there. The byte is
 *    mirrored to g_savedPlayerModelLighting[1] and the value printed into the last three label characters.
 * @param field Menu field whose value is -1 until first loaded.
 * @return 0 always.
 */
s32 Pak_SyncAmbientGreen(struct MenuBuildEntry *field) {
    char *text = *field->strings;

    if (field->selection == -1) {
        field->selection = g_playerModelLighting[0].ambient[1];
    } else {
        g_playerModelLighting[0].ambient[1] = (u8)field->selection;
    }
    g_savedPlayerModelLighting[1] = g_playerModelLighting[0].ambient[1];
    Libc_FormatString(text + (Menu_CountLineChars(field) - 3), s_menuByteOptionValueFormat, field->selection);
    return 0;
}
/**
 * Keeps the ambient light blue byte and its debug menu row in step.
 *
 * @behavior A field value of -1 loads the byte from g_playerModelLighting[0].ambient[2]; otherwise the field value is stored there. The byte is
 *    mirrored to g_savedPlayerModelLighting[2] and the value printed into the last three label characters.
 * @param field Menu field whose value is -1 until first loaded.
 * @return 0 always.
 */
s32 Pak_SyncAmbientBlue(struct MenuBuildEntry *field) {
    char *text = *field->strings;

    if (field->selection == -1) {
        field->selection = g_playerModelLighting[0].ambient[2];
    } else {
        g_playerModelLighting[0].ambient[2] = (u8)field->selection;
    }
    g_savedPlayerModelLighting[2] = g_playerModelLighting[0].ambient[2];
    Libc_FormatString(text + (Menu_CountLineChars(field) - 3), s_menuByteOptionValueFormat, field->selection);
    return 0;
}
/**
 * Keeps one directional light channel and its debug menu row in step.
 *
 * @behavior A field value of -1 loads the byte from g_secondaryMenuByteOptions[index]; otherwise the field value is stored there. The byte is
 *    mirrored to g_savedSecondaryMenuByteOptions[index] and the value printed into the last three label characters.
 * @param field Menu field whose value is -1 until first loaded.
 * @param index Color channel index.
 * @return 0 always.
 */
s32 Pak_SyncSecondaryByteOption(struct MenuBuildEntry *field, s32 index) {
    char *text = *field->strings;

    if (field->selection == -1) {
        field->selection = g_secondaryMenuByteOptions[index];
    } else {
        g_secondaryMenuByteOptions[index] = (u8)field->selection;
    }
    g_savedSecondaryMenuByteOptions[index] = g_secondaryMenuByteOptions[index];
    Libc_FormatString(text + (Menu_CountLineChars(field) - 3), s_menuByteOptionValueFormat, field->selection);
    return 0;
}
/**
 * Keeps the directional light red byte and its debug menu row in step.
 *
 * @behavior A field value of -1 loads the byte from g_secondaryMenuByteOptions[0]; otherwise the field value is stored there. The byte is
 *    mirrored to g_savedSecondaryMenuByteOptions[0] and the value printed into the last three label characters.
 * @param field Menu field whose value is -1 until first loaded.
 * @return 0 always.
 */
s32 Pak_SyncDirectionalRed(struct MenuBuildEntry *field) {
    char *text = *field->strings;

    if (field->selection == -1) {
        field->selection = g_secondaryMenuByteOptions[0];
    } else {
        g_secondaryMenuByteOptions[0] = (u8)field->selection;
    }
    g_savedSecondaryMenuByteOptions[0] = g_secondaryMenuByteOptions[0];
    Libc_FormatString(text + (Menu_CountLineChars(field) - 3), s_menuByteOptionValueFormat, field->selection);
    return 0;
}
/**
 * Keeps the directional light green byte and its debug menu row in step.
 *
 * @behavior A field value of -1 loads the byte from g_secondaryMenuByteOptions[1]; otherwise the field value is stored there. The byte is
 *    mirrored to g_savedSecondaryMenuByteOptions[1] and the value printed into the last three label characters.
 * @param field Menu field whose value is -1 until first loaded.
 * @return 0 always.
 */
s32 Pak_SyncDirectionalGreen(struct MenuBuildEntry *field) {
    char *text = *field->strings;

    if (field->selection == -1) {
        field->selection = g_secondaryMenuByteOptions[1];
    } else {
        g_secondaryMenuByteOptions[1] = (u8)field->selection;
    }
    g_savedSecondaryMenuByteOptions[1] = g_secondaryMenuByteOptions[1];
    Libc_FormatString(text + (Menu_CountLineChars(field) - 3), s_menuByteOptionValueFormat, field->selection);
    return 0;
}
/**
 * Keeps the directional light blue byte and its debug menu row in step.
 *
 * @behavior A field value of -1 loads the byte from g_secondaryMenuByteOptions[2]; otherwise the field value is stored there. The byte is
 *    mirrored to g_savedSecondaryMenuByteOptions[2] and the value printed into the last three label characters.
 * @param field Menu field whose value is -1 until first loaded.
 * @return 0 always.
 */
s32 Pak_SyncDirectionalBlue(struct MenuBuildEntry *field) {
    char *text = *field->strings;

    if (field->selection == -1) {
        field->selection = g_secondaryMenuByteOptions[2];
    } else {
        g_secondaryMenuByteOptions[2] = (u8)field->selection;
    }
    g_savedSecondaryMenuByteOptions[2] = g_secondaryMenuByteOptions[2];
    Libc_FormatString(text + (Menu_CountLineChars(field) - 3), s_menuByteOptionValueFormat, field->selection);
    return 0;
}
#endif

/* PAK_ADJUSTMENUCHOICE.CPP */

#if defined(VERSION_US_REV1)
/**
 * Labels the player view rendering row with its current setting.
 *
 * @behavior Selects the enabled or disabled label from g_playerViewRenderingEnabled.
 * @param field Label field to update.
 * @return 0 always.
 */
s32 Pak_UpdateOwnerNotificationOptionText(struct MenuBuildEntry *field) {
    if (g_playerViewRenderingEnabled != 0) {
        field->text = g_ownerNotificationEnabledLabels;
    } else {
        field->text = g_ownerNotificationDisabledLabels;
    }
    return 0;
}

/**
 * Menu row handler for the on/off choice held in g_menuBinaryChoice.
 *
 * @behavior Steps the choice between 0 and 1, wrapping.
 * @param first Unused.
 * @param second Menu state.
 * @return 0 always.
 */
s32 Pak_AdjustMenuChoice(void *first, void *second) {
    g_menuBinaryChoice = Menu_AdjustValue(second, g_menuBinaryChoice, 1, 0, 1, 1);
    return 0;
}

/**
 * Labels the binary choice row with its current setting.
 *
 * @behavior Selects the enabled or disabled label from g_menuBinaryChoice.
 * @param field Label field to update.
 * @return 0 always.
 */
s32 Pak_UpdateMenuChoiceText(struct MenuBuildEntry *field) {
    if (g_menuBinaryChoice != 0) {
        field->text = g_menuChoiceEnabledLabels;
    } else {
        field->text = g_menuChoiceDisabledLabels;
    }
    return 0;
}


/**
 * Menu action that opens the first submenu of the debug choice pair.
 *
 * @behavior Builds the menu from g_pakAdjustMenuChoiceResourceA and adds it to the owner.
 * @param first Unused.
 * @param second Current menu, whose layout parameters the new menu takes.
 * @param third Owner list that receives the new menu.
 * @return 1 always.
 */
s32 Pak_OpenMenuChoiceFirstMenu(void *first, void *second, void *third) {
    Menu_AllocateMenu(third, second, g_pakAdjustMenuChoiceResourceA);
    return 1;
}


/**
 * Menu action that opens the second submenu of the debug choice pair.
 *
 * @behavior Builds the menu from g_pakAdjustMenuChoiceResourceB and adds it to the owner.
 * @param first Unused.
 * @param second Current menu, whose layout parameters the new menu takes.
 * @param third Owner list that receives the new menu.
 * @return 1 always.
 */
s32 Pak_OpenMenuChoiceSecondMenu(void *first, void *second, void *third) {
    Menu_AllocateMenu(third, second, g_pakAdjustMenuChoiceResourceB);
    return 1;
}
#endif

/* Retained data for this translation unit. */
#if defined(VERSION_DE)
float g_musicPreviewScaleTriple[3] = {
    6.0f, 0.0035211267f, 64.0f,
};
#endif
#if defined(VERSION_EU_X)
unsigned int k_pakFormatMusicPreviewLayout[3] = {
    0x0000004B, 0x00000014, 0x00000028,
};
#endif
#if defined(VERSION_EU)
unsigned int k_pakFormatMusicPreviewPackedWords[3] = {
    0x4A0D4A67, 0x4A178744, 0xC8250F0F,
};
#endif
#if defined(VERSION_US_REV1)
unsigned int g_PakEncodedWords[1] = {
    0x00000028,
};
#endif
#if defined(VERSION_US_REV1)
float g_menuBoxCameraOffset[3] = {
    0.0f, 0.0f, -550.0f,
};
#endif
#if defined(VERSION_US_REV1)
char g_artsendModeOnText[28] = "_SMEartsend mode  :    on";
#endif
#if defined(VERSION_US_REV1)
char s_artsendModeOffText[24] = "artsend mode  :   off";
#endif
#if defined(VERSION_US_REV1)
char s_personText[24] = "person        :   1st";
#endif
#if defined(VERSION_US_REV1)
char s_thirdPersonDebugText[24] = "person        :   3rd";
#endif
#if defined(VERSION_US_REV1)
char s_weaponHiddenText[24] = "weapon        :hidden";
#endif
#if defined(VERSION_US_REV1)
char s_weaponVisText[24] = "weapon        :   vis";
#endif
#if defined(VERSION_US_REV1)
char s_shadowsText[24] = "3d shadows    :    on";
#endif
#if defined(VERSION_US_REV1)
char s_shadowsOffText[24] = "3d shadows    :   off";
#endif
#if defined(VERSION_US_REV1)
char s_editFogText[12] = "edit fog";
#endif
#if defined(VERSION_US_REV1)
char s_editLightText[12] = "edit light";
#endif
#if defined(VERSION_US_REV1)
char s_infiniteAmmoText[24] = "infinite ammo :    on";
#endif
#if defined(VERSION_US_REV1)
char s_infiniteAmmoOffText[24] = "infinite ammo :   off";
#endif
#if defined(VERSION_US_REV1)
char s_fancyLightingText[24] = "fancy lighting:    on";
#endif
#if defined(VERSION_US_REV1)
char s_fancyLightingOffText[24] = "fancy lighting:   off";
#endif
#if defined(VERSION_US_REV1)
char s_farClipText[20] = "far clip        ";
#endif
#if defined(VERSION_US_REV1)
char s_affectAllRegionsText[20] = "affect all regions";
#endif
#if defined(VERSION_US_REV1)
char s_ambGreenText[16] =
    "amb green 000\000\000";
#endif
#if defined(VERSION_US_REV1)
char s_ambBlueText[16] =
    "amb blue  000\000\000";
#endif
#if defined(VERSION_US_REV1)
char s_dirGreenText[16] =
    "dir green 000\000\000";
#endif
#if defined(VERSION_US_REV1)
char g_dirBlueLabelText[16] = "dir blue  000";
#endif
#if defined(VERSION_US_REV1)
char s_allRegionsText[12] = "all regions";
#endif
#if defined(VERSION_US_REV1)
char g_singleRegionText[16] = "single region";
#endif
#if defined(VERSION_US_REV1)
char s_sendAllLinksText[16] = "send all links";
#endif
#if defined(VERSION_US_REV1)
char s_lodChgDistText[24] = "lod chg dist  :      ";
#endif
#if defined(VERSION_US_REV1)
char s_globalScalerText[24] = "global scaler :      ";
#endif
#if defined(VERSION_US_REV1)
char s_musicNoneText[24] = "music         :  none";
#endif
