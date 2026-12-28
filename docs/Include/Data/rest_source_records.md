<!-- cakeunbake:generated, do not edit by hand -->

[Prev](initialized_runtime_buffers.md) | [Up](../../Home.md) | [Next](rom_callback_word.md)

# rest_source_records

Source: `Include/Data/rest_source_records.h`

## Data

### struct WeaponStateRecordsUs

```c
struct WeaponStateRecordsUs
```

Weapon state data section of the US build.

Behavior:

- The weapon state tables are read from this block of data words, text words and trailing words.

### struct ActorStateEndUsRev1

```c
struct ActorStateEndUsRev1
```

End state word of the actor state table in US revision 1.

Behavior:

- The actor state table ends with this one state word.

### struct RestBytes4

```c
struct RestBytes4
```

Four raw bytes.

Behavior:

- Data sections that hold four bytes with no further structure use this record.

### struct ByteBlock12

```c
struct ByteBlock12
```

Twelve raw bytes.

Behavior:

- Data sections that hold twelve bytes with no further structure use this record.

### struct RestBytes8

```c
struct RestBytes8
```

Eight raw bytes.

Behavior:

- Data sections that hold eight bytes with no further structure use this record.

### struct CharacterUnlocksPreviewConstantWordsRecord

```c
struct CharacterUnlocksPreviewConstantWordsRecord
```

Light offsets of the character unlock preview.

Behavior:

- The character unlock preview reads its four light offsets from this record.

### struct CharacterPreviewSlotRecord

```c
struct CharacterPreviewSlotRecord
```

One character preview slot.

Behavior:

- The character preview reads the slot's name, resource, character, animation, scale distances, positions and light offsets from this record.

### struct RestArenaCatalogueRecord

```c
struct RestArenaCatalogueRecord
```

One arena of the arena catalogue.

Behavior:

- The arena catalogue reads the arena, its label, category and index from this record.

### struct RestAudioFourByteDoubleConstant

```c
struct RestAudioFourByteDoubleConstant (typedef __attribute__)
```

A double constant that sits on a four byte boundary.

Behavior:

- Audio code reads the double value from a four byte aligned spot.

### struct RewardItemTierPairsUsRev1Layout

```c
struct RewardItemTierPairsUsRev1Layout
```

Reward items with their tiers.

Behavior:

- The reward code reads five item and tier pairs from this record.

### struct LoadoutEquipmentItemsUsRev1Layout

```c
struct LoadoutEquipmentItemsUsRev1Layout
```

Equipment items of the loadout screen.

Behavior:

- The loadout screen reads the resource, icon, weapon and label of each of three equipment items from this record.

### struct LoadoutWeaponItemsLayout

```c
struct LoadoutWeaponItemsLayout
```

Weapon items of the loadout screen.

Behavior:

- The loadout screen reads the resource, icon, weapon and label of each of eight weapon items from this record.

### struct LoadoutAbilitiesItemsUsRev1Layout

```c
struct LoadoutAbilitiesItemsUsRev1Layout
```

Ability items of the loadout screen.

Behavior:

- The loadout screen reads the resource, icon, weapon and label of each of four ability items from this record.

### struct Ovldat2ConstantWordsLayout

```c
struct Ovldat2ConstantWordsLayout
```

Constant words of the second overlay data.

Behavior:

- The overlay reads its ids, float constants and relocated callback references from this block.

### struct SliderDimEventRecordUsRev1Layout

```c
struct SliderDimEventRecordUsRev1Layout
```

Slider dim event data in US revision 1.

Behavior:

- The slider reads its ids and a reference from this record.

### struct AudioGlobalsTailWordsUsLayout

```c
struct AudioGlobalsTailWordsUsLayout
```

Tail words of the audio globals in the US build.

Behavior:

- Audio code reads the ids, constants and text at the end of the audio globals from this block.

### struct CharacterKeyedReference

```c
struct CharacterKeyedReference
```

A reference keyed by a character name.

Behavior:

- A caller finds the reference of a character by its four character key.

### struct CommonConstantWordsLayout

```c
struct CommonConstantWordsLayout
```

Common constant words of the main data.

Behavior:

- Game code reads screen message links, text links, constants and references from this block.

### struct CommonEncodedWordsLayout

```c
struct CommonEncodedWordsLayout
```

Common words that hold the audio globals.

Behavior:

- Audio code reads the audio globals, reverb parameters, sine coefficients and library state from this block.

### struct RestaudioGlobalsLayout302

```c
struct RestaudioGlobalsLayout302
```

First audio globals block.

Behavior:

- Audio code reads the audio globals, reverb parameters, sine coefficients and library state from this block.

### struct RestaudioGlobalsLayout303

```c
struct RestaudioGlobalsLayout303
```

Second audio globals block.

Behavior:

- Audio code reads the audio globals, reverb parameters, sine coefficients and library state from this block.

### struct CurveDecodethreebitsamplesEncodedWordsLayout313

```c
struct CurveDecodethreebitsamplesEncodedWordsLayout313
```

First data block of the curve decoder.

Behavior:

- The three bit curve decoder reads its ids and references from this block.

### struct CurveDecodethreebitsamplesEncodedWordsLayout314

```c
struct CurveDecodethreebitsamplesEncodedWordsLayout314
```

Second data block of the curve decoder.

Behavior:

- The three bit curve decoder reads its ids, references and text from this block.

### struct CurveDecodethreebitsamplesEncodedWordsLayout315

```c
struct CurveDecodethreebitsamplesEncodedWordsLayout315
```

Third data block of the curve decoder.

Behavior:

- The three bit curve decoder reads its ids, references and constant from this block.

### struct CurveDecodethreebitsamplesEncodedWordsLayout316

```c
struct CurveDecodethreebitsamplesEncodedWordsLayout316
```

Fourth data block of the curve decoder.

Behavior:

- The three bit curve decoder reads its ids, references and text from this block.

### struct CurveDecodethreebitsamplesEncodedWordsLayout317

```c
struct CurveDecodethreebitsamplesEncodedWordsLayout317
```

Fifth data block of the curve decoder.

Behavior:

- The three bit curve decoder reads its ids and references from this block.

### struct DisplayListCommandWords

```c
struct DisplayListCommandWords
```

One display list command as two words.

Behavior:

- The graphics code sends the command word and its argument word to the display list.

### struct EventsDelivercontacteffectWords2Layout

```c
struct EventsDelivercontacteffectWords2Layout
```

Display list commands of the contact effect.

Behavior:

- Contact effects send these 17 display list commands when they draw.

### struct RestemacTextLayout324

```c
struct RestemacTextLayout324
```

First data block of the effect text.

Behavior:

- The effect code reads its ids and float constants from this block.

### struct RestemacTextLayout325

```c
struct RestemacTextLayout325
```

Second data block of the effect text.

Behavior:

- The effect code reads its ids and float constants from this block.

### struct RestemacTextLayout326

```c
struct RestemacTextLayout326
```

Third data block of the effect text.

Behavior:

- The effect code reads its ids, constants and text from this block.

### struct MinigunTextLayout

```c
struct MinigunTextLayout
```

Data block of the minigun text.

Behavior:

- The minigun code reads its ids, references, text and constant from this block.

### struct PakAdjustownernotificationoptionDataConstantWordsLayout

```c
struct PakAdjustownernotificationoptionDataConstantWordsLayout
```

Constant words of the pak notification option data.

Behavior:

- The pak notification option reads its references, keyed character entries and packed values from this block.

### struct SmackFormatTableLayoutA

```c
struct SmackFormatTableLayoutA
```

First format table of the video player.

Behavior:

- The video format code reads its ids, constant and packed values from this table.

### struct SmackFormatTableLayoutB

```c
struct SmackFormatTableLayoutB
```

Second format table of the video player.

Behavior:

- The video format code reads its ids and constants from this table.

### struct SmackFormatTableLayoutC

```c
struct SmackFormatTableLayoutC
```

Third format table of the video player.

Behavior:

- The video format code reads its ids and text from this table.

### struct SmackFormatTableLayoutD

```c
struct SmackFormatTableLayoutD
```

Fourth format table of the video player.

Behavior:

- The video format code reads its ids and text from this table.

### struct SmackFormatTableAltLayout

```c
struct SmackFormatTableAltLayout
```

Alternate format table of the video player.

Behavior:

- The video format code reads its ids and text from this table.

### struct XPlusWritableWords_us_rev1Layout

```c
struct XPlusWritableWords_us_rev1Layout
```

Writable words of the extra module in US revision 1.

Behavior:

- The module reads and writes its ids and float constants through this block.

### struct MaterialPlusModeConstantsUsRev1Layout

```c
struct MaterialPlusModeConstantsUsRev1Layout
```

Color masks of the material mode in US revision 1.

Behavior:

- The material code reads its four color masks from this block.

### struct PlayerActionStateRecord

```c
struct PlayerActionStateRecord
```

One player action state.

Behavior:

- The player state machine reads the enter, update and target callbacks, the action id and the mode flags of a state from this record.

### struct PlayerActionStateTableWordsUsLayout

```c
struct PlayerActionStateTableWordsUsLayout
```

Player action state table of the US build.

Behavior:

- The player state machine reads its 94 states and the constants around them from this table.

### struct SceneEffectTuningUsRev1Layout

```c
struct SceneEffectTuningUsRev1Layout
```

Scene effect tuning data in US revision 1.

Behavior:

- The scene effects read their constants, ids and the player action state table from this block.

### struct SceneEffectLookupWordsEuEncodedHalfwordsLayout

```c
struct SceneEffectLookupWordsEuEncodedHalfwordsLayout
```

Scene effect lookup words of the European build.

Behavior:

- The scene effects read their constants and ids from this block.

### struct GeometryDrawResourceModelWritableWords_euLayout

```c
struct GeometryDrawResourceModelWritableWords_euLayout
```

Writable words of the model draw code in the European build.

Behavior:

- The model draw code reads and writes its ids and float constants through this block.

### struct ResourceModelColorMasksLayout

```c
struct ResourceModelColorMasksLayout
```

Commands and color masks of a resource model.

Behavior:

- The model draw code reads its two commands and two color masks from this block.

### struct VideoScaleUnsignedBias_StorageWordsLayout

```c
struct VideoScaleUnsignedBias_StorageWordsLayout
```

Video scale constants.

Behavior:

- The video code reads its three float constants from this block.

### struct PlayerControllerStateAndTuningWordsUsLayout

```c
struct PlayerControllerStateAndTuningWordsUsLayout
```

Player controller state and tuning words of the US build.

Behavior:

- The player controller reads its ids, text and constants from this block.

### struct WeaponControllerAndMovementTuningUsRev1Layout

```c
struct WeaponControllerAndMovementTuningUsRev1Layout
```

Weapon controller and movement tuning in US revision 1.

Behavior:

- The weapon controller reads its ids, reference and constants from this block.

### struct RestConstantsDataVariant2

```c
struct RestConstantsDataVariant2
```

Second constants data block.

Behavior:

- Game code reads its text, packed values, ids and 61 float constants from this block.

### struct ConstantsEncodedWordsBlock14Layout

```c
struct ConstantsEncodedWordsBlock14Layout
```

Constants block 14.

Behavior:

- Game code reads three packed values from this block.

### struct OsstartthreadEncodedWordsLayout

```c
struct OsstartthreadEncodedWordsLayout
```

Words of the thread start code.

Behavior:

- The thread start code reads its references, text and constant from this block.

### struct CharacterPreviewDefinitionsDataLayout

```c
struct CharacterPreviewDefinitionsDataLayout
```

Character preview definitions.

Behavior:

- The character preview reads its constants, ids, references and slot definitions from this block.

### struct CharacterPreviewDefinitionsEuXLayout

```c
struct CharacterPreviewDefinitionsEuXLayout
```

Character preview definitions of the European extended build.

Behavior:

- The character preview reads its ids and slot definitions from this block.

### struct CharacterPreviewDefinitionsEuLayout

```c
struct CharacterPreviewDefinitionsEuLayout
```

Character preview definitions of the European build.

Behavior:

- The character preview reads its ids, slot definitions and packed value from this block.

### struct SlotSelectionLabelIdPointerPairsUsRev1Layout

```c
struct SlotSelectionLabelIdPointerPairsUsRev1Layout
```

Label id and pointer pairs of the slot selection menu.

Behavior:

- The slot selection menu finds the text of each of 50 labels by its id.

### struct SlotSelectionLabel

```c
struct SlotSelectionLabel
```

One label of the slot selection menu.

Behavior:

- The slot selection menu finds the text of the label by its id.

### struct SlotSelectionLabelTable

```c
struct SlotSelectionLabelTable
```

Label table of the slot selection menu.

Behavior:

- The slot selection menu reads its 50 labels, menu event words and option lists from this table.

### struct CharacterPreviewHeader

```c
struct CharacterPreviewHeader
```

Header of a character preview.

Behavior:

- The character preview reads the widget id, unlock key, portrait and scales from this header.

### struct ButtonWidgetHandlerTailUsRev1Layout

```c
struct ButtonWidgetHandlerTailUsRev1Layout
```

Tail of the button widget handler data in US revision 1.

Behavior:

- The button widget reads its rows, references and an id from this tail.

### struct RestSmpOverlayDispatchPakDialogEventDataLayout455

```c
struct RestSmpOverlayDispatchPakDialogEventDataLayout455
```

First data block of the pak dialog event dispatch.

Behavior:

- The pak dialog event dispatch reads its ids, packed values, constants and reference from this block.

### struct RestSmpOverlayDispatchPakDialogEventDataLayout456

```c
struct RestSmpOverlayDispatchPakDialogEventDataLayout456
```

Second data block of the pak dialog event dispatch.

Behavior:

- The pak dialog event dispatch reads its ids, packed values, constants and reference from this block.

### struct RestSmpOverlayDispatchPakDialogEventDataLayout457

```c
struct RestSmpOverlayDispatchPakDialogEventDataLayout457
```

Third data block of the pak dialog event dispatch.

Behavior:

- The pak dialog event dispatch reads its ids, packed values and constants from this block.

### struct RestEncodedInserttextentrycharacterHalfwords

```c
struct RestEncodedInserttextentrycharacterHalfwords
```

Data of the text entry character insert.

Behavior:

- The text entry code reads its ids, references and text from this block.

### struct RestEncodedInserttextentrycharacterHalfwordsVariant2

```c
struct RestEncodedInserttextentrycharacterHalfwordsVariant2
```

Second layout of the text entry character insert data.

Behavior:

- The text entry code reads its ids, references and text from this block.

### struct RestEncodedInserttextentrycharacterHalfwordsVariant3

```c
struct RestEncodedInserttextentrycharacterHalfwordsVariant3
```

Third layout of the text entry character insert data.

Behavior:

- The text entry code reads its ids, references and text from this block.

### struct RestEncodedInserttextentrycharacterHalfwordsVariant4

```c
struct RestEncodedInserttextentrycharacterHalfwordsVariant4
```

Fourth layout of the text entry character insert data.

Behavior:

- The text entry code reads its ids, references and text from this block.

### struct RestFrontendPulseProfileResetWidgetData

```c
struct RestFrontendPulseProfileResetWidgetData
```

Data of the profile reset widget pulse.

Behavior:

- The profile reset widget reads its event handlers and node pair handlers from this block.

### struct RestFrontendPulseProfileResetWidgetDataVariant2

```c
struct RestFrontendPulseProfileResetWidgetDataVariant2
```

Second layout of the profile reset widget pulse data.

Behavior:

- The profile reset widget reads its ids and packed values from this block.

### struct FrontendPulseprofileresetwidgetPointerWordsTailUsLayout

```c
struct FrontendPulseprofileresetwidgetPointerWordsTailUsLayout
```

Tail words of the profile reset widget in the US build.

Behavior:

- The profile reset widget reads a packed value, text and ids from this tail.

### struct RestMenuBoxCornersData

```c
struct RestMenuBoxCornersData
```

Menu box corner data.

Behavior:

- The menu box drawing reads its ids, constants, packed values and text from this block.

### struct GMenuboxcornersLevelTextWords1Layout

```c
struct GMenuboxcornersLevelTextWords1Layout
```

First level text words of the menu box corners.

Behavior:

- The menu box drawing reads its ids, constant, text and packed values from this block.

### struct RestMenuBoxCornersDataVariant2

```c
struct RestMenuBoxCornersDataVariant2
```

Second layout of the menu box corner data.

Behavior:

- The menu box drawing reads its ids, constants, packed values and text from this block.

### struct GMenuboxcornersOurclevelTextWords1Layout

```c
struct GMenuboxcornersOurclevelTextWords1Layout
```

First level text words of the menu box corners for the other level set.

Behavior:

- The menu box drawing reads its ids, constant, text and packed values from this block.

### struct MenuFontStyleRecord

```c
struct MenuFontStyleRecord
```

One menu font style.

Behavior:

- Menu text drawing reads the style's kind, size, spacing, colors and shadow color from this record.

### struct FloatRecordWordsEuXLayout

```c
struct FloatRecordWordsEuXLayout
```

Menu style records of the European extended build.

Behavior:

- Menu text drawing picks a group of nine styles by the language index.

### struct GMenuboxcornersLevelTextWords2Layout

```c
struct GMenuboxcornersLevelTextWords2Layout
```

Second level text words of the menu box corners.

Behavior:

- The menu box drawing reads its ids, constant, level text, packed values and references from this block.

### struct FloatRecordWordsEuLayout

```c
struct FloatRecordWordsEuLayout
```

Menu style records of the European build.

Behavior:

- Menu text drawing picks a group of nine styles by the language index.

### struct GMenuboxcornersLevelTextWords3Layout

```c
struct GMenuboxcornersLevelTextWords3Layout
```

Third level text words of the menu box corners.

Behavior:

- The menu box drawing reads its ids, constant, level text, packed values and references from this block.

### struct RestMinusOneSentinelWords

```c
struct RestMinusOneSentinelWords
```

Words that end with a minus one sentinel and a float.

Behavior:

- The code that walks the table reads the ids and the float constant from this record.

### struct RestMinusOneSentinelWordsVariant2

```c
struct RestMinusOneSentinelWordsVariant2
```

Words that end with a minus one sentinel and a packed value.

Behavior:

- The code that walks the table reads the ids and the packed value from this record.

### struct RestPlayerDispatchPlayerSettingsEventData

```c
struct RestPlayerDispatchPlayerSettingsEventData
```

Event handlers of the player settings screen.

Behavior:

- The player settings screen reads its handler rows and the alternate handler rows from this block.

### struct RestPlayerDispatchPlayerSettingsEventDataVariant2

```c
struct RestPlayerDispatchPlayerSettingsEventDataVariant2 (typedef __attribute__)
```

Second layout of the player settings event handlers.

Behavior:

- The player settings screen reads its handler rows and the alternate handler rows from this block.

### struct RestPlayerDispatchPlayerSettingsEventDataVariant3

```c
struct RestPlayerDispatchPlayerSettingsEventDataVariant3
```

Third layout of the player settings event data.

Behavior:

- The player settings screen reads its ids and a float constant from this block.

### struct PlayerSettingsEventHandlersUsLayout

```c
struct PlayerSettingsEventHandlersUsLayout
```

Player settings event data of the US build.

Behavior:

- The player settings screen reads its ids and a packed value from this block.

### struct SelfLinkedFloatRow

```c
struct SelfLinkedFloatRow
```

A float value with four links.

Behavior:

- A caller reads the float and the four links of the row.

### struct SelfLinkedWordRow

```c
struct SelfLinkedWordRow
```

A word value with four links.

Behavior:

- A caller reads the word and the four links of the row.

### struct GfxdataEncodedWordsLayout

```c
struct GfxdataEncodedWordsLayout
```

Graphics data words with screen message links.

Behavior:

- The game reads its screen message links, power scales and linked rows from this block.

### struct MaincodeEncodedWordsLayout

```c
struct MaincodeEncodedWordsLayout
```

Ids of the main code data.

Behavior:

- The main code reads nine ids from this block.

### struct Ovl3EncodedWordsLayout

```c
struct Ovl3EncodedWordsLayout
```

Ids of the third overlay data.

Behavior:

- The overlay reads three ids from this block.

### struct KeyboardKeyLabelWordsLayout

```c
struct KeyboardKeyLabelWordsLayout
```

Key label data of the on screen keyboard.

Behavior:

- The keyboard reads its scale steps, packed values and references from this block.

### struct EventHandlerAddressTable_euLayout

```c
struct EventHandlerAddressTable_euLayout
```

Event handler address table of the European build.

Behavior:

- The code reads its light words, camera view commands, director text and material mask texture from this table.

### struct CharacterPreviewRecordWordsUsLayout

```c
struct CharacterPreviewRecordWordsUsLayout
```

Character preview records of the US build.

Behavior:

- The character preview reads its slot records, ids and text from this block.

### struct BossActivTextLayout

```c
struct BossActivTextLayout
```

Text and link block of the boss screens.

Behavior:

- The boss screens read their screen message links and health text links from this block.

### struct ScenariosetupHidearenacataloguewidgetsEncodedWordsLayout866

```c
struct ScenariosetupHidearenacataloguewidgetsEncodedWordsLayout866
```

First widget data block of the arena catalogue hiding.

Behavior:

- The scenario setup reads its ids, rows and references from this block.

### struct ScenariosetupHidearenacataloguewidgetsEncodedWordsLayout867

```c
struct ScenariosetupHidearenacataloguewidgetsEncodedWordsLayout867
```

Second widget data block of the arena catalogue hiding.

Behavior:

- The scenario setup reads its ids, rows and references from this block.

### struct ScenariosetupHidearenacataloguewidgetsEncodedWordsLayout868

```c
struct ScenariosetupHidearenacataloguewidgetsEncodedWordsLayout868
```

Third widget data block of the arena catalogue hiding.

Behavior:

- The scenario setup reads its ids, rows and references from this block.

### struct ScenariosetupHidearenacataloguewidgetsEncodedWordsLayout869

```c
struct ScenariosetupHidearenacataloguewidgetsEncodedWordsLayout869
```

Fourth widget data block of the arena catalogue hiding.

Behavior:

- The scenario setup reads its ids, rows and references from this block.

### struct TrackDrawtrackoverlayEncodedWordsBlock1Layout

```c
struct TrackDrawtrackoverlayEncodedWordsBlock1Layout
```

Constants of the track overlay.

Behavior:

- The track overlay reads three float constants from this block.

### struct RestsmpControllerStateAndEventWordsLayout872

```c
struct RestsmpControllerStateAndEventWordsLayout872
```

First controller state and event block of the widgets.

Behavior:

- The widget code reads its ids, constants and a reference from this block.

### struct RestsmpControllerStateAndEventWordsLayout873

```c
struct RestsmpControllerStateAndEventWordsLayout873
```

Second controller state and event block of the widgets.

Behavior:

- The widget code reads its ids, packed values and constant from this block.

### struct RestsmpControllerStateAndEventWordsLayout874

```c
struct RestsmpControllerStateAndEventWordsLayout874
```

Third controller state and event block of the widgets.

Behavior:

- The widget code reads 23 ids from this block.

### struct RestsmpControllerStateAndEventWordsLayout875

```c
struct RestsmpControllerStateAndEventWordsLayout875
```

Fourth controller state and event block of the widgets.

Behavior:

- The widget code reads its ids, text and packed values from this block.

### struct RestsmpControllerStateAndEventWordsLayout876

```c
struct RestsmpControllerStateAndEventWordsLayout876
```

Fifth controller state and event block of the widgets.

Behavior:

- The widget code reads 23 ids from this block.

### struct SmpControllerEventRecordTails

```c
struct SmpControllerEventRecordTails
```

Tails of the widget controller event records.

Behavior:

- The widget code reads its ids and references from these tails.

### struct RestsmpEventHandlerTablesLayout880

```c
struct RestsmpEventHandlerTablesLayout880
```

Ids of the widget event handler tables.

Behavior:

- The widget event dispatch reads 132 ids from this block.

### struct RestsmpEventHandlerTablesLayout881

```c
struct RestsmpEventHandlerTablesLayout881
```

Event tables of the widget kinds.

Behavior:

- Each widget kind reads its event table from here, which ends with a zero row and is padded to 16 bytes.

### struct RestDecimalPowersPool5

```c
struct RestDecimalPowersPool5
```

Decimal powers pool.

Behavior:

- The number formatting code reads the pool of decimal powers from this record.

### struct PlayerPoolInitWords

```c
struct PlayerPoolInitWords
```

Initial word of the player pool.

Behavior:

- The player pool starts from this state word.

### struct RestBytes2

```c
struct RestBytes2
```

Two raw bytes.

Behavior:

- Data sections that hold two bytes with no further structure use this record.

### struct RestDecimalPowersPool621

```c
struct RestDecimalPowersPool621
```

Decimal powers pool with its prefix.

Behavior:

- The number formatting code reads the powers table and the bytes around it from this record.

### struct RestDecimalPowersPool793

```c
struct RestDecimalPowersPool793
```

Decimal powers table with a prefix and tail.

Behavior:

- The number formatting code reads the prefix, nine powers and the tail from this record.

### struct Ovldat10EncodedWordsBlock17AfterLayout

```c
struct Ovldat10EncodedWordsBlock17AfterLayout
```

Linker records that follow the block 17 of the tenth overlay data.

Behavior:

- The overlay linker records are read as line increments, patches and switch offsets in this block.

### struct Ovldat10EncodedWordsBlock17MidLayout

```c
struct Ovldat10EncodedWordsBlock17MidLayout
```

Linker records in the middle of block 17 of the tenth overlay data.

Behavior:

- The overlay linker records are read as patches and switch offsets in this block.

### struct DebugColorThicknessLabels

```c
struct DebugColorThicknessLabels
```

Labels of the debug color and thickness menu.

Behavior:

- The debug menu reads the title, color and thickness texts and their pointers from this record.

## Functions

None.

---

## Related

- Uses: [event_handler_record](Ui/event_handler_record.md), [rom_callback_word](rom_callback_word.md), [weapon_state_tables](../WeaponStateTables/weapon_state_tables.md), [types](../types.md)
- Used By: [decode](Decode/decode.md), [lighting](../../Source/Engine/lighting.md), [x_plus](../../Source/Ui/XFiles/x_plus.md)
- Related Blobs: none
