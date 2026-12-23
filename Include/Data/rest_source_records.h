#include "Data/rom_callback_word.h"
#ifndef DATA_REST_SOURCE_RECORDS_H
#define DATA_REST_SOURCE_RECORDS_H
#include "types.h"
#include "WeaponStateTables/weapon_state_tables.h"
#include "Data/Ui/event_handler_record.h"

/**
 * Weapon state data section of the US build.
 * @behavior The weapon state tables are read from this block of data words, text words and trailing words.
 */
typedef struct WeaponStateRecordsUs {
    u32 words0[1021];
    u32 text1[3];
    u32 words2[2];
} WeaponStateRecordsUs;
extern WeaponStateRecordsUs k_weaponStateRecordsUs;
/**
 * End state word of the actor state table in US revision 1.
 * @behavior The actor state table ends with this one state word.
 */
typedef struct ActorStateEndUsRev1 { s32 endState; } ActorStateEndUsRev1;
extern ActorStateEndUsRev1 g_actorStateEnd_us_rev1;

/**
 * Four raw bytes.
 * @behavior Data sections that hold four bytes with no further structure use this record.
 */
typedef struct RestBytes4 {
    u8 bytes[4];
} RestBytes4;

/**
 * Twelve raw bytes.
 * @behavior Data sections that hold twelve bytes with no further structure use this record.
 */
typedef struct ByteBlock12 {
    u8 bytes[12];
} ByteBlock12;

/**
 * Eight raw bytes.
 * @behavior Data sections that hold eight bytes with no further structure use this record.
 */
typedef struct RestBytes8 {
    u8 bytes[8];
} RestBytes8;

/**
 * Light offsets of the character unlock preview.
 * @behavior The character unlock preview reads its four light offsets from this record.
 */
typedef struct CharacterUnlocksPreviewConstantWordsRecord {
    s32 lightOffsets[4];
} CharacterUnlocksPreviewConstantWordsRecord;
/**
 * One character preview slot.
 * @behavior The character preview reads the slot's name, resource, character, animation, scale distances, positions and light offsets from this record.
 */
typedef struct CharacterPreviewSlotRecord {
    RestBytes4 namePointer;
    s32 resource;
    s32 character;
    s32 animation;
    float scaleDistance[8];
    float positions[12];
    s32 lightOffsets[4];
} CharacterPreviewSlotRecord;













/**
 * Event handler rows of the scenario setup menu.
 * @behavior The scenario setup menu looks up the callback of an event and widget type in these rows.
 */
typedef struct ScenarioSetupMenuEventHandlerWords {
    u32 event0;
    u32 widgetType0;
    u32 callbackAddress0;
    u32 event1;
    u32 widgetType1;
    u32 callbackAddress1;
    u32 event2;
    u32 widgetType2;
    u32 callbackAddress2;
    u32 event3;
    u32 widgetType3;
    u32 callbackAddress3;
    u32 event4;
    u32 widgetType4;
    u32 callbackAddress4;
    u32 event5;
    u32 widgetType5;
    u32 callbackAddress5;
    u32 event6;
    u32 widgetType6;
    u32 callbackAddress6;
    u32 event7;
    u32 widgetType7;
    u32 callbackAddress7;
    u32 event8;
    u32 widgetType8;
    u32 callbackAddress8;
    u32 event9;
    u32 widgetType9;
    u32 callbackAddress9;
    u32 event10;
    u32 widgetType10;
    u32 callbackAddress10;
    u32 event11;
    u32 widgetType11;
    u32 callbackAddress11;
    u32 eventTableTail[3];
} ScenarioSetupMenuEventHandlerWords;

/**
 * Event handler rows of the slot selection menu in US revision 1.
 * @behavior The slot selection menu looks up the callback of an event and widget type in these rows.
 */
typedef struct RestSlotSelectionMenuEventHandlerRecordsUsRev1Record {
    u32 event0;
    u32 widgetType0;
    u32 callbackAddress0;
    u32 event1;
    u32 widgetType1;
    u32 callbackAddress1;
    u32 event2;
    u32 widgetType2;
    u32 callbackAddress2;
    u32 event3;
    u32 widgetType3;
    u32 callbackAddress3;
    u32 event4;
    u32 widgetType4;
    u32 callbackAddress4;
    u32 event5;
    u32 widgetType5;
    u32 callbackAddress5;
    u32 event6;
    u32 widgetType6;
    u32 callbackAddress6;
    u32 event7;
    u32 widgetType7;
    u32 callbackAddress7;
    u32 eventTableTail[3];
} RestSlotSelectionMenuEventHandlerRecordsUsRev1Record;

/**
 * Event handler rows of the join options menu.
 * @behavior The join options menu looks up the callback of an event and widget type in these rows.
 */
typedef struct RestJoinOptionsEventHandlerRecordsRecord {
    u32 event0;
    u32 widgetType0;
    u32 callbackAddress0;
    u32 event1;
    u32 widgetType1;
    u32 callbackAddress1;
    u32 event2;
    u32 widgetType2;
    u32 callbackAddress2;
    u32 event3;
    u32 widgetType3;
    u32 callbackAddress3;
    u32 event4;
    u32 widgetType4;
    u32 callbackAddress4;
    u32 event5;
    u32 widgetType5;
    u32 callbackAddress5;
    u32 event6;
    u32 widgetType6;
    u32 callbackAddress6;
    u32 event7;
    u32 widgetType7;
    u32 callbackAddress7;
    u32 event8;
    u32 widgetType8;
    u32 callbackAddress8;
    u32 event9;
    u32 widgetType9;
    u32 callbackAddress9;
    u32 eventTableTail[5];
} RestJoinOptionsEventHandlerRecordsRecord;

/**
 * Second layout of the join options event handler rows.
 * @behavior The join options menu looks up the callback of an event and widget type in these rows.
 */
typedef struct RestJoinOptionsEventHandlerRecordsRecordVariant2 {
    u32 event0;
    u32 widgetType0;
    u32 callbackAddress0;
    u32 event1;
    u32 widgetType1;
    u32 callbackAddress1;
    u32 event2;
    u32 widgetType2;
    u32 callbackAddress2;
    u32 event3;
    u32 widgetType3;
    u32 callbackAddress3;
    u32 event4;
    u32 widgetType4;
    u32 callbackAddress4;
    u32 event5;
    u32 widgetType5;
    u32 callbackAddress5;
    u32 event6;
    u32 widgetType6;
    u32 callbackAddress6;
    u32 event7;
    u32 widgetType7;
    u32 callbackAddress7;
    u32 event8;
    u32 widgetType8;
    u32 callbackAddress8;
    u32 event9;
    u32 widgetType9;
    u32 callbackAddress9;
    u32 eventTableTail[5];
} RestJoinOptionsEventHandlerRecordsRecordVariant2;

/**
 * Third layout of the join options event handler rows.
 * @behavior The join options menu looks up the callback of an event and widget type in these rows.
 */
typedef struct RestJoinOptionsEventHandlerRecordsRecordVariant3 {
    u32 event0;
    u32 widgetType0;
    u32 callbackAddress0;
    u32 event1;
    u32 widgetType1;
    u32 callbackAddress1;
    u32 event2;
    u32 widgetType2;
    u32 callbackAddress2;
    u32 event3;
    u32 widgetType3;
    u32 callbackAddress3;
    u32 event4;
    u32 widgetType4;
    u32 callbackAddress4;
    u32 event5;
    u32 widgetType5;
    u32 callbackAddress5;
    u32 event6;
    u32 widgetType6;
    u32 callbackAddress6;
    u32 event7;
    u32 widgetType7;
    u32 callbackAddress7;
    u32 event8;
    u32 widgetType8;
    u32 callbackAddress8;
    u32 event9;
    u32 widgetType9;
    u32 callbackAddress9;
    u32 eventTableTail[5];
} RestJoinOptionsEventHandlerRecordsRecordVariant3;

/**
 * Fourth layout of the join options event handler rows.
 * @behavior The join options menu looks up the callback of an event and widget type in these rows.
 */
typedef struct RestJoinOptionsEventHandlerRecordsRecordVariant4 {
    u32 event0;
    u32 widgetType0;
    u32 callbackAddress0;
    u32 event1;
    u32 widgetType1;
    u32 callbackAddress1;
    u32 event2;
    u32 widgetType2;
    u32 callbackAddress2;
    u32 event3;
    u32 widgetType3;
    u32 callbackAddress3;
    u32 event4;
    u32 widgetType4;
    u32 callbackAddress4;
    u32 event5;
    u32 widgetType5;
    u32 callbackAddress5;
    u32 event6;
    u32 widgetType6;
    u32 callbackAddress6;
    u32 event7;
    u32 widgetType7;
    u32 callbackAddress7;
    u32 event8;
    u32 widgetType8;
    u32 callbackAddress8;
    u32 event9;
    u32 widgetType9;
    u32 callbackAddress9;
    u32 eventTableTail[5];
} RestJoinOptionsEventHandlerRecordsRecordVariant4;

/**
 * Fifth layout of the join options event handler rows.
 * @behavior The join options menu looks up the callback of an event and widget type in these rows.
 */
typedef struct RestJoinOptionsEventHandlerRecordsRecordVariant5 {
    u32 event0;
    u32 widgetType0;
    u32 callbackAddress0;
    u32 event1;
    u32 widgetType1;
    u32 callbackAddress1;
    u32 event2;
    u32 widgetType2;
    u32 callbackAddress2;
    u32 event3;
    u32 widgetType3;
    u32 callbackAddress3;
    u32 event4;
    u32 widgetType4;
    u32 callbackAddress4;
    u32 event5;
    u32 widgetType5;
    u32 callbackAddress5;
    u32 event6;
    u32 widgetType6;
    u32 callbackAddress6;
    u32 event7;
    u32 widgetType7;
    u32 callbackAddress7;
    u32 event8;
    u32 widgetType8;
    u32 callbackAddress8;
    u32 event9;
    u32 widgetType9;
    u32 callbackAddress9;
    u32 eventTableTail[5];
} RestJoinOptionsEventHandlerRecordsRecordVariant5;

/**
 * Event handler rows of the list button widget.
 * @behavior List buttons look up the callback of an event and widget type in these rows.
 */
typedef struct ListButtonEventHandlerRecords {
    u32 event0;
    u32 widgetType0;
    u32 callbackAddress0;
    u32 event1;
    u32 widgetType1;
    u32 callbackAddress1;
    u32 event2;
    u32 widgetType2;
    u32 callbackAddress2;
    u32 event3;
    u32 widgetType3;
    u32 callbackAddress3;
    u32 event4;
    u32 widgetType4;
    u32 callbackAddress4;
    u32 event5;
    u32 widgetType5;
    u32 callbackAddress5;
    u32 eventTableTail[3];
} ListButtonEventHandlerRecords;

/**
 * Update event row of the pak action menu.
 * @behavior The pak action menu calls the callback of this row on its update event.
 */
typedef struct PakActionMenuUpdateEventRecord {
    u32 event0;
    u32 widgetType0;
    u32 callbackAddress0;
} PakActionMenuUpdateEventRecord;

/**
 * Event handler rows of the button widget in US revision 1.
 * @behavior Buttons look up the callback of an event and widget type in these rows.
 */
typedef struct RestButtonEventHandlerRecordsUsRev1Record {
    u32 event0;
    u32 widgetType0;
    u32 callbackAddress0;
    u32 event1;
    u32 widgetType1;
    u32 callbackAddress1;
    u32 event2;
    u32 widgetType2;
    u32 callbackAddress2;
    u32 event3;
    u32 widgetType3;
    u32 callbackAddress3;
    u32 eventTableTail[3];
} RestButtonEventHandlerRecordsUsRev1Record;

/**
 * Event handler rows of the pak dialog in the US build.
 * @behavior The pak dialog looks up the callback of an event and widget type in these rows.
 */
typedef struct RestPakDialogEventHandlerRecordsUsRecord {
    u32 event0;
    u32 widgetType0;
    u32 callbackAddress0;
    u32 event1;
    u32 widgetType1;
    u32 callbackAddress1;
    u32 event2;
    u32 widgetType2;
    u32 callbackAddress2;
    u32 event3;
    u32 widgetType3;
    u32 callbackAddress3;
    u32 event4;
    u32 widgetType4;
    u32 callbackAddress4;
    u32 event5;
    u32 widgetType5;
    u32 callbackAddress5;
    u32 eventTableTail[3];
} RestPakDialogEventHandlerRecordsUsRecord;

/**
 * Event handler rows of the results screen.
 * @behavior The results screen looks up the callback of an event and widget type in these rows.
 */
typedef struct RestAchieveCreateResultsScreenDataRecord {
    u32 event0;
    u32 widgetType0;
    u32 callbackAddress0;
    u32 event1;
    u32 widgetType1;
    u32 callbackAddress1;
    u32 event2;
    u32 widgetType2;
    u32 callbackAddress2;
    u32 event3;
    u32 widgetType3;
    u32 callbackAddress3;
    u32 event4;
    u32 widgetType4;
    u32 callbackAddress4;
    u32 event5;
    u32 widgetType5;
    u32 callbackAddress5;
    u32 event6;
    u32 widgetType6;
    u32 callbackAddress6;
    u32 eventTableTail[6];
} RestAchieveCreateResultsScreenDataRecord;

/**
 * Second layout of the results screen event handler rows.
 * @behavior The results screen looks up the callback of an event and widget type in these rows.
 */
typedef struct RestAchieveCreateResultsScreenDataRecordVariant2 {
    u32 event0;
    u32 widgetType0;
    u32 callbackAddress0;
    u32 event1;
    u32 widgetType1;
    u32 callbackAddress1;
    u32 event2;
    u32 widgetType2;
    u32 callbackAddress2;
    u32 event3;
    u32 widgetType3;
    u32 callbackAddress3;
    u32 event4;
    u32 widgetType4;
    u32 callbackAddress4;
    u32 event5;
    u32 widgetType5;
    u32 callbackAddress5;
    u32 event6;
    u32 widgetType6;
    u32 callbackAddress6;
    u32 eventTableTail[6];
} RestAchieveCreateResultsScreenDataRecordVariant2;

/**
 * Third layout of the results screen event handler rows.
 * @behavior The results screen looks up the callback of an event and widget type in these rows.
 */
typedef struct RestAchieveCreateResultsScreenDataRecordVariant3 {
    u32 event0;
    u32 widgetType0;
    u32 callbackAddress0;
    u32 event1;
    u32 widgetType1;
    u32 callbackAddress1;
    u32 event2;
    u32 widgetType2;
    u32 callbackAddress2;
    u32 event3;
    u32 widgetType3;
    u32 callbackAddress3;
    u32 event4;
    u32 widgetType4;
    u32 callbackAddress4;
    u32 event5;
    u32 widgetType5;
    u32 callbackAddress5;
    u32 event6;
    u32 widgetType6;
    u32 callbackAddress6;
    u32 eventTableTail[6];
} RestAchieveCreateResultsScreenDataRecordVariant3;

/**
 * Pointer table rows of the results screen, first table.
 * @behavior The results screen reads the first two event rows from this table.
 */
typedef struct RestAchieveCreateresultsscreenPointerTable1Record {
    u32 event0;
    u32 widgetType0;
    u32 callbackAddress0;
    u32 event1;
    u32 widgetType1;
    u32 callbackAddress1;
} RestAchieveCreateresultsscreenPointerTable1Record;

/**
 * Pointer table rows at the tail of the results screen data in the US build.
 * @behavior The results screen reads its remaining event rows from this tail.
 */
typedef struct RestAchieveCreateresultsscreenPointerTableTailUsRecord {
    u32 event0;
    u32 widgetType0;
    u32 callbackAddress0;
    u32 event1;
    u32 widgetType1;
    u32 callbackAddress1;
    u32 event2;
    u32 widgetType2;
    u32 callbackAddress2;
    u32 event3;
    u32 widgetType3;
    u32 callbackAddress3;
    u32 event4;
    u32 widgetType4;
    u32 callbackAddress4;
    u32 eventTableTail[6];
} RestAchieveCreateresultsscreenPointerTableTailUsRecord;

/**
 * Pointer table rows of the profile reset widget.
 * @behavior The profile reset widget looks up the callback of an event and widget type in these rows.
 */
typedef struct RestFrontendPulseprofileresetwidgetPointerTable1Record {
    u32 event0;
    u32 widgetType0;
    u32 callbackAddress0;
    u32 event1;
    u32 widgetType1;
    u32 callbackAddress1;
    u32 event2;
    u32 widgetType2;
    u32 callbackAddress2;
    u32 event3;
    u32 widgetType3;
    u32 callbackAddress3;
    u32 event4;
    u32 widgetType4;
    u32 callbackAddress4;
    u32 event5;
    u32 widgetType5;
    u32 callbackAddress5;
    u32 eventTableTail[3];
} RestFrontendPulseprofileresetwidgetPointerTable1Record;

/**
 * Pointer table rows of the sound options screen.
 * @behavior The sound options screen reads its first two event rows from this table.
 */
typedef struct RestMenuCreatesoundoptionsscreenPointerTable1Record {
    u32 event0;
    u32 widgetType0;
    u32 callbackAddress0;
    u32 event1;
    u32 widgetType1;
    u32 callbackAddress1;
} RestMenuCreatesoundoptionsscreenPointerTable1Record;

/**
 * Pointer table rows of the settings table event dispatcher.
 * @behavior The settings table looks up the callback of an event and widget type in these rows.
 */
typedef struct RestMenuDispatchsettingstableeventPointerTable1Record {
    u32 event0;
    u32 widgetType0;
    u32 callbackAddress0;
    u32 event1;
    u32 widgetType1;
    u32 callbackAddress1;
    u32 event2;
    u32 widgetType2;
    u32 callbackAddress2;
    u32 event3;
    u32 widgetType3;
    u32 callbackAddress3;
    u32 event4;
    u32 widgetType4;
    u32 callbackAddress4;
    u32 event5;
    u32 widgetType5;
    u32 callbackAddress5;
    u32 eventTableTail[3];
} RestMenuDispatchsettingstableeventPointerTable1Record;

/**
 * Pointer table rows of the player settings event dispatcher.
 * @behavior The player settings screen reads its first two event rows from this table.
 */
typedef struct RestPlayerDispatchplayersettingseventPointerTable1Record {
    u32 event0;
    u32 widgetType0;
    u32 callbackAddress0;
    u32 event1;
    u32 widgetType1;
    u32 callbackAddress1;
} RestPlayerDispatchplayersettingseventPointerTable1Record;

/**
 * Event handler rows of the four player results screen.
 * @behavior The four player results screen looks up the callback of an event and widget type in these rows.
 */
typedef struct RestFourPlayerResultsEventHandlersRecord {
    u32 event0;
    u32 widgetType0;
    u32 callbackAddress0;
    u32 event1;
    u32 widgetType1;
    u32 callbackAddress1;
    u32 event2;
    u32 widgetType2;
    u32 callbackAddress2;
} RestFourPlayerResultsEventHandlersRecord;

/**
 * Single event row of the first overlay data.
 * @behavior The overlay calls the callback of this row for its event.
 */
typedef struct RestOvl1JDataRecord {
    u32 event0;
    u32 widgetType0;
    u32 callbackAddress0;
} RestOvl1JDataRecord;

/**
 * Event handler rows of the equipment screen.
 * @behavior The equipment screen looks up the callback of an event and widget type in these rows.
 */
typedef struct RestEquipmentScreenEventHandlersRecord {
    u32 event0;
    u32 widgetType0;
    u32 callbackAddress0;
    u32 event1;
    u32 widgetType1;
    u32 callbackAddress1;
    u32 event2;
    u32 widgetType2;
    u32 callbackAddress2;
    u32 event3;
    u32 widgetType3;
    u32 callbackAddress3;
    u32 event4;
    u32 widgetType4;
    u32 callbackAddress4;
    u32 event5;
    u32 widgetType5;
    u32 callbackAddress5;
    u32 event6;
    u32 widgetType6;
    u32 callbackAddress6;
    u32 event7;
    u32 widgetType7;
    u32 callbackAddress7;
    u32 eventTableTail[3];
} RestEquipmentScreenEventHandlersRecord;

/**
 * Event rows of the frame controller widget.
 * @behavior The frame controller widget looks up the callback of an event and widget type in these rows.
 */
typedef struct SmpFrameControllerEventRecords {
    u32 event0;
    u32 widgetType0;
    u32 callbackAddress0;
    u32 event1;
    u32 widgetType1;
    u32 callbackAddress1;
    u32 eventTableTail[3];
} SmpFrameControllerEventRecords;

/**
 * Event rows of the slider list widget.
 * @behavior The slider list widget looks up the callback of an event and widget type in these rows.
 */
typedef struct SmpSliderListEventRecords {
    u32 event0;
    u32 widgetType0;
    u32 callbackAddress0;
    u32 event1;
    u32 widgetType1;
    u32 callbackAddress1;
    u32 event2;
    u32 widgetType2;
    u32 callbackAddress2;
    u32 event3;
    u32 widgetType3;
    u32 callbackAddress3;
    u32 event4;
    u32 widgetType4;
    u32 callbackAddress4;
    u32 event5;
    u32 widgetType5;
    u32 callbackAddress5;
    u32 event6;
    u32 widgetType6;
    u32 callbackAddress6;
    u32 event7;
    u32 widgetType7;
    u32 callbackAddress7;
    u32 eventTableTail[3];
} SmpSliderListEventRecords;

/**
 * Screen width, height and an unset word.
 * @behavior Screen code reads the width and height from these words.
 */
typedef struct ScreenExtentMinusOneWords {
    s32 width;
    s32 height;
    s32 unset;
} ScreenExtentMinusOneWords;

/**
 * One arena of the arena catalogue.
 * @behavior The arena catalogue reads the arena, its label, category and index from this record.
 */
typedef struct RestArenaCatalogueRecord { s32 arena; s32 label; s32 category; s32 index; } RestArenaCatalogueRecord;

/**
 * Light volume data block with the cone distance lookup.
 * @behavior Light volumes read their cone distance table, enabled flag, color jitter and actor dispatch pointers from this block.
 */
typedef struct RestlightVolumeConeDistanceLookupLayout309 {
    float coneDistance[65];
    s32 enabled;
    s8 colorJitter[92];
    s32 state[2];
    void * actorDispatch[15];
    u32 tail[4];
} RestlightVolumeConeDistanceLookupLayout309;

/**
 * Second light volume data block with the cone distance lookup.
 * @behavior Light volumes read their cone distance table, enabled flag, color jitter and actor dispatch pointers from this block.
 */
typedef struct RestlightVolumeConeDistanceLookupLayout310 {
    float coneDistance[65];
    s32 enabled;
    s8 colorJitter[92];
    s32 state[2];
    void * actorDispatch[15];
    u32 tail[4];
} RestlightVolumeConeDistanceLookupLayout310;

/**
 * Third light volume data block with the cone distance lookup.
 * @behavior Light volumes read their cone distance table, enabled flag, color jitter and actor dispatch pointers from this block.
 */
typedef struct RestlightVolumeConeDistanceLookupLayout311 {
    float coneDistance[65];
    s32 enabled;
    s8 colorJitter[92];
    s32 state[2];
    void * actorDispatch[15];
    u32 tail[4];
} RestlightVolumeConeDistanceLookupLayout311;

/**
 * Fourth light volume data block with the cone distance lookup.
 * @behavior Light volumes read their cone distance table, enabled flag, color jitter and actor dispatch pointers from this block.
 */
typedef struct RestlightVolumeConeDistanceLookupLayout312 {
    float coneDistance[65];
    s32 enabled;
    s8 colorJitter[92];
    s32 state[2];
    void * actorDispatch[15];
    u32 tail[4];
} RestlightVolumeConeDistanceLookupLayout312;

/**
 * A double constant that sits on a four byte boundary.
 * @behavior Audio code reads the double value from a four byte aligned spot.
 */
typedef struct RestAudioFourByteDoubleConstant { double value; } __attribute__((packed, aligned(4))) RestAudioFourByteDoubleConstant;

/**
 * Reward items with their tiers.
 * @behavior The reward code reads five item and tier pairs from this record.
 */
typedef struct RewardItemTierPairsUsRev1Layout {
    s32 item0;
    s32 tier0;
    s32 item1;
    s32 tier1;
    s32 item2;
    s32 tier2;
    s32 item3;
    s32 tier3;
    s32 item4;
    s32 tier4;
} RewardItemTierPairsUsRev1Layout;

/**
 * Equipment items of the loadout screen.
 * @behavior The loadout screen reads the resource, icon, weapon and label of each of three equipment items from this record.
 */
typedef struct LoadoutEquipmentItemsUsRev1Layout {
    s32 resourceIconAndWeapon0[3];
    void * label0;
    s32 resourceIconAndWeapon1[3];
    void * label1;
    s32 resourceIconAndWeapon2[3];
    void * label2;
} LoadoutEquipmentItemsUsRev1Layout;

/**
 * Weapon items of the loadout screen.
 * @behavior The loadout screen reads the resource, icon, weapon and label of each of eight weapon items from this record.
 */
typedef struct LoadoutWeaponItemsLayout {
    s32 resourceIconAndWeapon0[3];
    void * label0;
    s32 resourceIconAndWeapon1[3];
    void * label1;
    s32 resourceIconAndWeapon2[3];
    void * label2;
    s32 resourceIconAndWeapon3[3];
    void * label3;
    s32 resourceIconAndWeapon4[3];
    void * label4;
    s32 resourceIconAndWeapon5[3];
    void * label5;
    s32 resourceIconAndWeapon6[3];
    void * label6;
    s32 resourceIconAndWeapon7[3];
    void * label7;
} LoadoutWeaponItemsLayout;

/**
 * Ability items of the loadout screen.
 * @behavior The loadout screen reads the resource, icon, weapon and label of each of four ability items from this record.
 */
typedef struct LoadoutAbilitiesItemsUsRev1Layout {
    s32 resourceIconAndWeapon0[3];
    void * label0;
    s32 resourceIconAndWeapon1[3];
    void * label1;
    s32 resourceIconAndWeapon2[3];
    void * label2;
    s32 resourceIconAndWeapon3[3];
    void * label3;
} LoadoutAbilitiesItemsUsRev1Layout;

/**
 * Constant words of the second overlay data.
 * @behavior The overlay reads its ids, float constants and relocated callback references from this block.
 */
typedef struct Ovldat2ConstantWordsLayout {
    s32 ids2[6];
    float constants[22];
    RomCallbackWord references2[300];
    RomCallbackWord *behaviorRows[14];
    char text[44];
    struct { RomCallbackWord references[4]; float constant; s32 ids[3]; } rows[13];
    RomCallbackWord references3[4];
    float constant;
    s32 ids3[10];
} Ovldat2ConstantWordsLayout;
typedef char Ovldat2ConstantWordsLayoutSizeCheck[sizeof(Ovldat2ConstantWordsLayout) == 1888 ? 1 : -1];

/**
 * First words of the controller pak file name alphabet.
 * @behavior The file name alphabet reads three ids from this block.
 */
typedef struct GControllerpakfilenamealphabetEncodedWordsBlock1Layout {
    s32 ids[3];
} GControllerpakfilenamealphabetEncodedWordsBlock1Layout;

/**
 * Slider dim event data in US revision 1.
 * @behavior The slider reads its ids and a reference from this record.
 */
typedef struct SliderDimEventRecordUsRev1Layout {
    s32 id;
    void * reference;
    s32 id2;
} SliderDimEventRecordUsRev1Layout;
typedef char SliderDimEventRecordUsRev1LayoutSizeCheck[sizeof(SliderDimEventRecordUsRev1Layout) == 12 ? 1 : -1];

/**
 * Tail words of the audio globals in the US build.
 * @behavior Audio code reads the ids, constants and text at the end of the audio globals from this block.
 */
typedef struct AudioGlobalsTailWordsUsLayout {
    s32 ids[4];
    float constants[2];
    char text[28];
    s32 ids2[14];
} AudioGlobalsTailWordsUsLayout;

/**
 * A reference keyed by a character name.
 * @behavior A caller finds the reference of a character by its four character key.
 */
typedef struct CharacterKeyedReference {
    char character[4];
    void * reference;
} CharacterKeyedReference;
typedef char CharacterKeyedReferenceSizeCheck[sizeof(CharacterKeyedReference) == 8 ? 1 : -1];

/**
 * Four references keyed by a character name.
 * @behavior A caller finds the four references of a character by its four character key.
 */
typedef struct CharacterKeyedReferences {
    char character[4];
    void * references[4];
} CharacterKeyedReferences;
typedef char CharacterKeyedReferencesSizeCheck[sizeof(CharacterKeyedReferences) == 20 ? 1 : -1];

/**
 * Common constant words of the main data.
 * @behavior Game code reads screen message links, text links, constants and references from this block.
 */
typedef struct CommonConstantWordsLayout {
    void * screenMessageLinks[102];
    void * energiestETextLinks;
    void * energiestE2TextLinks;
    void * schuTextLinks;
    void * schu2TextLinks;
    void * explosivgeschosseTextLinks;
    void * explosivgeschosse2TextLinks;
    void * munitionTextLinks[783];
    float constantsAt3564;
    void * referencesAt3568;
    float constantsAt3572;
    void * referencesAt3576;
    float constantsAt3580;
    void * referencesAt3584;
    float constantsAt3588;
    void * referencesAt3592;
    float constantsAt3596;
    void * referencesAt3600;
    float constantsAt3604;
    void * referencesAt3608;
    float constantsAt3612;
    void * referencesAt3616;
    float constantsAt3620;
    void * referencesAt3624;
    float constantsAt3628;
    void * referencesAt3632;
    float constantsAt3636;
    void * referencesAt3640;
    float constantsAt3644;
    void * referencesAt3648;
    float constantsAt3652;
    void * referencesAt3656;
    float constantsAt3660;
    void * referencesAt3664;
    float constantsAt3668;
    void * referencesAt3672;
    float constantsAt3676;
    void * referencesAt3680;
    u32 packedValueAt3684;
    void * referencesAt3688;
    u32 packedValueAt3692;
    void * referencesAt3696;
    u32 packedValueAt3700;
    void * referencesAt3704;
    u32 packedValueAt3708;
    void * referencesAt3712;
    u32 packedValueAt3716;
    void * referencesAt3720;
    u32 packedValueAt3724;
    void * referencesAt3728;
    u32 packedValueAt3732;
    void * referencesAt3736;
    u32 packedValueAt3740;
    void * referencesAt3744;
    u32 packedValueAt3748;
    void * referencesAt3752;
    u32 packedValueAt3756;
    void * referencesAt3760;
    u32 packedValueAt3764;
    void * referencesAt3768;
    u32 packedValueAt3772;
    void * referencesAt3776;
    u32 packedValueAt3780;
    void * referencesAt3784;
    u32 packedValueAt3788;
    void * referencesAt3792;
    u32 packedValueAt3796;
    void * referencesAt3800;
    u32 packedValueAt3804;
    void * referencesAt3808;
    u32 packedValueAt3812;
    void * referencesAt3816;
    u32 packedValueAt3820;
    void * referencesAt3824;
    u32 packedValueAt3828;
    void * referencesAt3832;
    float constantsAt3836;
    void * referencesAt3840;
    float constantsAt3844;
    void * referencesAt3848;
    u32 packedValueAt3852;
    void * referencesAt3856;
    u32 packedValueAt3860;
    void * referencesAt3864;
    u32 packedValueAt3868;
    void * referencesAt3872[9];
} CommonConstantWordsLayout;
typedef char CommonConstantWordsLayoutSizeCheck[sizeof(CommonConstantWordsLayout) == 3908 ? 1 : -1];

/**
 * Common words that hold the audio globals.
 * @behavior Audio code reads the audio globals, reverb parameters, sine coefficients and library state from this block.
 */
typedef struct CommonEncodedWordsLayout {
    void * audioGlobals;
    s32 reverbParameters[103];
    s16 sineCoefficients[128];
    u32 libraryStateAndFill[27];
} CommonEncodedWordsLayout;


/**
 * First audio globals block.
 * @behavior Audio code reads the audio globals, reverb parameters, sine coefficients and library state from this block.
 */
typedef struct RestaudioGlobalsLayout302 {
    void * audioGlobals;
    s32 reverbParameters[103];
    s16 sineCoefficients[128];
    u32 libraryStateAndFill[27];
} RestaudioGlobalsLayout302;

/**
 * Second audio globals block.
 * @behavior Audio code reads the audio globals, reverb parameters, sine coefficients and library state from this block.
 */
typedef struct RestaudioGlobalsLayout303 {
    void * audioGlobals;
    s32 reverbParameters[103];
    s16 sineCoefficients[128];
    u32 libraryStateAndFill[27];
} RestaudioGlobalsLayout303;

/**
 * Writable words used when the frontend shuts down.
 * @behavior Frontend shutdown reads and writes its ids, text, constants and references through this block.
 */
typedef struct FrontendShutdownWritableWordsLayout {
    s32 ids[6];
    char text[8];
    float constants[60];
    void * references[21];
    float constants2[19];
} FrontendShutdownWritableWordsLayout;
typedef char FrontendShutdownWritableWordsLayoutSizeCheck[sizeof(FrontendShutdownWritableWordsLayout) == 432 ? 1 : -1];

/**
 * First data block of the curve decoder.
 * @behavior The three bit curve decoder reads its ids and references from this block.
 */
typedef struct CurveDecodethreebitsamplesEncodedWordsLayout313 {
    s32 ids[8];
    void * references[10];
    s32 ids2[2];
} CurveDecodethreebitsamplesEncodedWordsLayout313;
typedef char CurveDecodethreebitsamplesEncodedWordsLayout313SizeCheck[sizeof(CurveDecodethreebitsamplesEncodedWordsLayout313) == 80 ? 1 : -1];

/**
 * Second data block of the curve decoder.
 * @behavior The three bit curve decoder reads its ids, references and text from this block.
 */
typedef struct CurveDecodethreebitsamplesEncodedWordsLayout314 {
    s32 ids[8];
    void * references[10];
    s32 id;
    char text[4];
} CurveDecodethreebitsamplesEncodedWordsLayout314;
typedef char CurveDecodethreebitsamplesEncodedWordsLayout314SizeCheck[sizeof(CurveDecodethreebitsamplesEncodedWordsLayout314) == 80 ? 1 : -1];

/**
 * Third data block of the curve decoder.
 * @behavior The three bit curve decoder reads its ids, references and constant from this block.
 */
typedef struct CurveDecodethreebitsamplesEncodedWordsLayout315 {
    s32 ids[8];
    void * references[10];
    s32 id;
    float constant;
} CurveDecodethreebitsamplesEncodedWordsLayout315;
typedef char CurveDecodethreebitsamplesEncodedWordsLayout315SizeCheck[sizeof(CurveDecodethreebitsamplesEncodedWordsLayout315) == 80 ? 1 : -1];

/**
 * Fourth data block of the curve decoder.
 * @behavior The three bit curve decoder reads its ids, references and text from this block.
 */
typedef struct CurveDecodethreebitsamplesEncodedWordsLayout316 {
    s32 ids[8];
    void * references[10];
    s32 id;
    char text[4];
} CurveDecodethreebitsamplesEncodedWordsLayout316;
typedef char CurveDecodethreebitsamplesEncodedWordsLayout316SizeCheck[sizeof(CurveDecodethreebitsamplesEncodedWordsLayout316) == 80 ? 1 : -1];

/**
 * Fifth data block of the curve decoder.
 * @behavior The three bit curve decoder reads its ids and references from this block.
 */
typedef struct CurveDecodethreebitsamplesEncodedWordsLayout317 {
    s32 ids[8];
    void * references[10];
    s32 id;
} CurveDecodethreebitsamplesEncodedWordsLayout317;
typedef char CurveDecodethreebitsamplesEncodedWordsLayout317SizeCheck[sizeof(CurveDecodethreebitsamplesEncodedWordsLayout317) == 76 ? 1 : -1];

/**
 * One display list command as two words.
 * @behavior The graphics code sends the command word and its argument word to the display list.
 */
typedef struct DisplayListCommandWords {
    u32 command;
    u32 argument;
} DisplayListCommandWords;
typedef char DisplayListCommandWordsSizeCheck[sizeof(DisplayListCommandWords) == 8 ? 1 : -1];

/**
 * Display list commands of the contact effect.
 * @behavior Contact effects send these 17 display list commands when they draw.
 */
typedef struct EventsDelivercontacteffectWords2Layout {
    DisplayListCommandWords commands[17];
} EventsDelivercontacteffectWords2Layout;
typedef char EventsDelivercontacteffectWords2LayoutSizeCheck[sizeof(EventsDelivercontacteffectWords2Layout) == 136 ? 1 : -1];

/**
 * First data block of the effect text.
 * @behavior The effect code reads its ids and float constants from this block.
 */
typedef struct RestemacTextLayout324 {
    s32 ids[2];
    float constants[3];
    s32 ids2[2];
} RestemacTextLayout324;
typedef char RestemacTextLayout324SizeCheck[sizeof(RestemacTextLayout324) == 28 ? 1 : -1];

/**
 * Second data block of the effect text.
 * @behavior The effect code reads its ids and float constants from this block.
 */
typedef struct RestemacTextLayout325 {
    s32 ids[2];
    float constants[3];
    s32 ids2[2];
} RestemacTextLayout325;
typedef char RestemacTextLayout325SizeCheck[sizeof(RestemacTextLayout325) == 28 ? 1 : -1];

/**
 * Third data block of the effect text.
 * @behavior The effect code reads its ids, constants and text from this block.
 */
typedef struct RestemacTextLayout326 {
    s32 ids[2];
    float constants[3];
    s32 id;
    char text[4];
} RestemacTextLayout326;
typedef char RestemacTextLayout326SizeCheck[sizeof(RestemacTextLayout326) == 28 ? 1 : -1];

/**
 * Data block of the minigun text.
 * @behavior The minigun code reads its ids, references, text and constant from this block.
 */
typedef struct MinigunTextLayout {
    s32 ids[2];
    void * references[15];
    char text[12];
    float constant;
} MinigunTextLayout;
typedef char MinigunTextLayoutSizeCheck[sizeof(MinigunTextLayout) == 84 ? 1 : -1];

/**
 * Constant words of the pak notification option data.
 * @behavior The pak notification option reads its references, keyed character entries and packed values from this block.
 */
typedef struct PakAdjustownernotificationoptionDataConstantWordsLayout {
    void * references[891];
    CharacterKeyedReference characterEntries[39];
    void * references2[6];
    u32 packedValue2;
    char text[8];
} PakAdjustownernotificationoptionDataConstantWordsLayout;
typedef char PakAdjustownernotificationoptionDataConstantWordsLayoutSizeCheck[sizeof(PakAdjustownernotificationoptionDataConstantWordsLayout) == 3912 ? 1 : -1];

/**
 * First format table of the video player.
 * @behavior The video format code reads its ids, constant and packed values from this table.
 */
typedef struct SmackFormatTableLayoutA {
    s32 ids[11];
    float constant;
    s32 id;
    u32 packedValues[2];
    s32 id2;
} SmackFormatTableLayoutA;
typedef char SmackFormatTableLayoutASizeCheck[sizeof(SmackFormatTableLayoutA) == 64 ? 1 : -1];

/**
 * Second format table of the video player.
 * @behavior The video format code reads its ids and constants from this table.
 */
typedef struct SmackFormatTableLayoutB {
    s32 ids[13];
    float constants[3];
} SmackFormatTableLayoutB;
typedef char SmackFormatTableLayoutBSizeCheck[sizeof(SmackFormatTableLayoutB) == 64 ? 1 : -1];

/**
 * Third format table of the video player.
 * @behavior The video format code reads its ids and text from this table.
 */
typedef struct SmackFormatTableLayoutC {
    s32 ids[11];
    char text[4];
    s32 id;
    char text2[12];
} SmackFormatTableLayoutC;
typedef char SmackFormatTableLayoutCSizeCheck[sizeof(SmackFormatTableLayoutC) == 64 ? 1 : -1];

/**
 * Fourth format table of the video player.
 * @behavior The video format code reads its ids and text from this table.
 */
typedef struct SmackFormatTableLayoutD {
    s32 ids[13];
    char text[12];
} SmackFormatTableLayoutD;
typedef char SmackFormatTableLayoutDSizeCheck[sizeof(SmackFormatTableLayoutD) == 64 ? 1 : -1];

/**
 * Alternate format table of the video player.
 * @behavior The video format code reads its ids and text from this table.
 */
typedef struct SmackFormatTableAltLayout {
    s32 ids[11];
    char text[4];
    s32 id;
    char text2[12];
} SmackFormatTableAltLayout;
typedef char SmackFormatTableAltLayoutSizeCheck[sizeof(SmackFormatTableAltLayout) == 64 ? 1 : -1];

/**
 * Writable words of the extra module in US revision 1.
 * @behavior The module reads and writes its ids and float constants through this block.
 */
typedef struct XPlusWritableWords_us_rev1Layout {
    s32 ids[10];
    float constants[10];
} XPlusWritableWords_us_rev1Layout;
typedef char XPlusWritableWords_us_rev1LayoutSizeCheck[sizeof(XPlusWritableWords_us_rev1Layout) == 80 ? 1 : -1];

/**
 * Color masks of the material mode in US revision 1.
 * @behavior The material code reads its four color masks from this block.
 */
typedef struct MaterialPlusModeConstantsUsRev1Layout {
    u32 colorMasks[4];
} MaterialPlusModeConstantsUsRev1Layout;
typedef char MaterialPlusModeConstantsUsRev1LayoutSizeCheck[sizeof(MaterialPlusModeConstantsUsRev1Layout) == 16 ? 1 : -1];

/**
 * One player action state.
 * @behavior The player state machine reads the enter, update and target callbacks, the action id and the mode flags of a state from this record.
 */
typedef struct PlayerActionStateRecord {
    void * enterCallback;
    void * updateCallback;
    void * enterTarget;
    u32 enterMask;
    s32 actionId;
    u32 modeFlags;
} PlayerActionStateRecord;
typedef char PlayerActionStateRecordSizeCheck[sizeof(PlayerActionStateRecord) == 24 ? 1 : -1];

/**
 * Player action state table of the US build.
 * @behavior The player state machine reads its 94 states and the constants around them from this table.
 */
typedef struct PlayerActionStateTableWordsUsLayout {
    s32 id;
    float constants[21];
    PlayerActionStateRecord states[94];
    s32 trailingId;
    u32 trailingHalfwordPairs[5];
    float trailingConstant;
} PlayerActionStateTableWordsUsLayout;
typedef char PlayerActionStateTableWordsUsLayoutSizeCheck[sizeof(PlayerActionStateTableWordsUsLayout) == 2372 ? 1 : -1];

/**
 * Scene effect tuning data in US revision 1.
 * @behavior The scene effects read their constants, ids and the player action state table from this block.
 */
typedef struct SceneEffectTuningUsRev1Layout {
    float constants[60];
    s32 id;
    float constants2[8];
    PlayerActionStateTableWordsUsLayout playerActionStates;
} SceneEffectTuningUsRev1Layout;
typedef char SceneEffectTuningUsRev1LayoutSizeCheck[sizeof(SceneEffectTuningUsRev1Layout) == 2648 ? 1 : -1];

/**
 * Scene effect lookup words of the European build.
 * @behavior The scene effects read their constants and ids from this block.
 */
typedef struct SceneEffectLookupWordsEuEncodedHalfwordsLayout {
    float constants[2];
    s32 ids2[45];
    float constants2[22];
    s32 ids3[300];
    void * references[14];
    float constants3[11];
    s32 ids4[4];
    struct { float constant; s32 ids[7]; } rows[13];
    float constant;
    s32 ids5[58];
    struct { u32 packedValue; s32 id; } packedValueIdRows[6];
    float constant2;
    s32 id;
    void * reference;
    s32 ids6[7];
    float constants4[2];
    s32 ids7[8];
    float constants5[3];
} SceneEffectLookupWordsEuEncodedHalfwordsLayout;
typedef char SceneEffectLookupWordsEuEncodedHalfwordsLayoutSizeCheck[sizeof(SceneEffectLookupWordsEuEncodedHalfwordsLayout) == 2384 ? 1 : -1];

/**
 * Writable words of the model draw code in the European build.
 * @behavior The model draw code reads and writes its ids and float constants through this block.
 */
typedef struct GeometryDrawResourceModelWritableWords_euLayout {
    s32 ids[10];
    float constants[10];
} GeometryDrawResourceModelWritableWords_euLayout;
typedef char GeometryDrawResourceModelWritableWords_euLayoutSizeCheck[sizeof(GeometryDrawResourceModelWritableWords_euLayout) == 80 ? 1 : -1];

/**
 * Commands and color masks of a resource model.
 * @behavior The model draw code reads its two commands and two color masks from this block.
 */
typedef struct ResourceModelColorMasksLayout {
    u32 firstCommand;
    u32 secondCommand;
    s32 colorMasks[2];
} ResourceModelColorMasksLayout;

/**
 * Video scale constants.
 * @behavior The video code reads its three float constants from this block.
 */
typedef struct VideoScaleUnsignedBias_StorageWordsLayout {
    float constants[3];
} VideoScaleUnsignedBias_StorageWordsLayout;

/**
 * Player controller state and tuning words of the US build.
 * @behavior The player controller reads its ids, text and constants from this block.
 */
typedef struct PlayerControllerStateAndTuningWordsUsLayout {
    s32 ids[6];
    char text[4];
    s32 ids2[9];
    float constants[3];
} PlayerControllerStateAndTuningWordsUsLayout;
typedef char PlayerControllerStateAndTuningWordsUsLayoutSizeCheck[sizeof(PlayerControllerStateAndTuningWordsUsLayout) == 76 ? 1 : -1];

/**
 * Weapon controller and movement tuning in US revision 1.
 * @behavior The weapon controller reads its ids, reference and constants from this block.
 */
typedef struct WeaponControllerAndMovementTuningUsRev1Layout {
    s32 ids[2];
    void * reference;
    s32 ids2[8];
    float constants[3];
} WeaponControllerAndMovementTuningUsRev1Layout;
typedef char WeaponControllerAndMovementTuningUsRev1LayoutSizeCheck[sizeof(WeaponControllerAndMovementTuningUsRev1Layout) == 56 ? 1 : -1];

/**
 * Constants block 11.
 * @behavior Game code reads two ids, two float constants and three references from this block.
 */
typedef struct ConstantsEncodedWordsBlock11Layout {
    s32 ids[2];
    float constants[2];
    void * references[3];
} ConstantsEncodedWordsBlock11Layout;

/**
 * Constants block 13.
 * @behavior Game code reads two ids, two float constants and three references from this block.
 */
typedef struct ConstantsEncodedWordsBlock13Layout {
    s32 ids[2];
    float constants[2];
    void * references[3];
} ConstantsEncodedWordsBlock13Layout;

/**
 * Constants block 15.
 * @behavior Game code reads two ids, two float constants and three references from this block.
 */
typedef struct ConstantsEncodedWordsBlock15Layout {
    s32 ids[2];
    float constants[2];
    void * references[3];
} ConstantsEncodedWordsBlock15Layout;

/**
 * Constants block 17.
 * @behavior Game code reads two ids, two float constants and three references from this block.
 */
typedef struct ConstantsEncodedWordsBlock17Layout {
    s32 ids[2];
    float constants[2];
    void * references[3];
} ConstantsEncodedWordsBlock17Layout;

/**
 * Constants block 19.
 * @behavior Game code reads two ids, two float constants and three references from this block.
 */
typedef struct ConstantsEncodedWordsBlock19Layout {
    s32 ids[2];
    float constants[2];
    void * references[3];
} ConstantsEncodedWordsBlock19Layout;

/**
 * Constants block 21.
 * @behavior Game code reads two ids, two float constants and three references from this block.
 */
typedef struct ConstantsEncodedWordsBlock21Layout {
    s32 ids[2];
    float constants[2];
    void * references[3];
} ConstantsEncodedWordsBlock21Layout;

/**
 * Constants block 9.
 * @behavior Game code reads two ids, two float constants and three references from this block.
 */
typedef struct ConstantsEncodedWordsBlock9Layout {
    s32 ids[2];
    float constants[2];
    void * references[3];
} ConstantsEncodedWordsBlock9Layout;

/**
 * Second constants data block.
 * @behavior Game code reads its text, packed values, ids and 61 float constants from this block.
 */
typedef struct RestConstantsDataVariant2 {
    char text[4];
    u32 packedValue;
    s32 ids[3];
    u32 packedValue2;
    void * references[4];
    s32 ids2[5];
    u32 packedValues[2];
    float constant;
    s32 ids3[6];
    u32 packedValues2[3];
    void * reference;
    s32 ids4[8];
    u32 packedValues3[3];
    float constants[61];
} RestConstantsDataVariant2;
typedef char RestConstantsDataVariant2SizeCheck[sizeof(RestConstantsDataVariant2) == 400 ? 1 : -1];

/**
 * Constants block 14.
 * @behavior Game code reads three packed values from this block.
 */
typedef struct ConstantsEncodedWordsBlock14Layout {
    u32 packedValues[3];
} ConstantsEncodedWordsBlock14Layout;
typedef char ConstantsEncodedWordsBlock14LayoutSizeCheck[sizeof(ConstantsEncodedWordsBlock14Layout) == 12 ? 1 : -1];

/**
 * Words of the thread start code.
 * @behavior The thread start code reads its references, text and constant from this block.
 */
typedef struct OsstartthreadEncodedWordsLayout {
    void * references[4];
    char text[4];
    float constant;
} OsstartthreadEncodedWordsLayout;

/**
 * Character preview definitions.
 * @behavior The character preview reads its constants, ids, references and slot definitions from this block.
 */
typedef struct CharacterPreviewDefinitionsDataLayout {
    float constants3[13];
    struct { s32 ids1[2]; void * reference; s32 ids2[3]; float constants[22]; } rows[2];
    s32 ids5[2];
    void * reference;
    s32 ids6[3];
    float constants4[20];
    s32 ids7[4];
    struct { void * reference; s32 ids1[3]; float constants[22]; s32 ids2[2]; } referenceIdConstantRows[13];
    void * reference2;
    s32 ids8[68];
} CharacterPreviewDefinitionsDataLayout;
typedef char CharacterPreviewDefinitionsDataLayoutSizeCheck[sizeof(CharacterPreviewDefinitionsDataLayout) == 2128 ? 1 : -1];

/**
 * Character preview definitions of the European extended build.
 * @behavior The character preview reads its ids and slot definitions from this block.
 */
typedef struct CharacterPreviewDefinitionsEuXLayout {
    s32 ids5[4];
    struct { void * name; s32 resource; s32 character; s32 animation; float scaleDistance[8]; float positions[12]; s32 lightOffsets[4]; } profiles[16]; /* CharacterPreviewProfile */
    void * reference2;
    s32 ids8[68];
} CharacterPreviewDefinitionsEuXLayout;
typedef char CharacterPreviewDefinitionsEuXLayoutSizeCheck[sizeof(CharacterPreviewDefinitionsEuXLayout) == 2084 ? 1 : -1];

/**
 * Character preview definitions of the European build.
 * @behavior The character preview reads its ids, slot definitions and packed value from this block.
 */
typedef struct CharacterPreviewDefinitionsEuLayout {
    s32 ids5[4];
    struct { void * name; s32 resource; s32 character; s32 animation; float scaleDistance[8]; float positions[12]; s32 lightOffsets[4]; } profiles[16]; /* CharacterPreviewProfile */
    void * reference2;
    s32 ids8[66];
    u32 packedValue;
    s32 id;
} CharacterPreviewDefinitionsEuLayout;
typedef char CharacterPreviewDefinitionsEuLayoutSizeCheck[sizeof(CharacterPreviewDefinitionsEuLayout) == 2084 ? 1 : -1];

/**
 * Data of the slot selection menu animation.
 * @behavior The slot selection menu reads its text entries, ids and rank name lists from this block.
 */
typedef struct RestFrontendAnimateslotselectionmenuData {
    struct { s32 textId; void * text; } textEntries[50];
    s32 ids[62];
    struct { s32 rank; void * rankName; } rankNameLists[3][17];
    void * references[3];
} RestFrontendAnimateslotselectionmenuData;
typedef char RestFrontendAnimateslotselectionmenuDataSizeCheck[sizeof(RestFrontendAnimateslotselectionmenuData) == 1068 ? 1 : -1];

/**
 * Second layout of the slot selection menu animation data.
 * @behavior The slot selection menu reads its text entries, ids and rank name lists from this block.
 */
typedef struct RestFrontendAnimateslotselectionmenuDataVariant2 {
    struct { s32 textId; void * text; } textEntries[50];
    s32 ids[62];
    struct { s32 rank; void * rankName; } rankNameLists[3][17];
    void * references[3];
} RestFrontendAnimateslotselectionmenuDataVariant2;
typedef char RestFrontendAnimateslotselectionmenuDataVariant2SizeCheck[sizeof(RestFrontendAnimateslotselectionmenuDataVariant2) == 1068 ? 1 : -1];

/**
 * Third layout of the slot selection menu animation data.
 * @behavior The slot selection menu reads its text entries, ids and rank name lists from this block.
 */
typedef struct RestFrontendAnimateslotselectionmenuDataVariant3 {
    struct { s32 textId; void * text; } textEntries[50];
    s32 ids[62];
    struct { s32 rank; void * rankName; } rankNameLists[3][17];
    void * references[3];
} RestFrontendAnimateslotselectionmenuDataVariant3;
typedef char RestFrontendAnimateslotselectionmenuDataVariant3SizeCheck[sizeof(RestFrontendAnimateslotselectionmenuDataVariant3) == 1068 ? 1 : -1];

/**
 * Fourth layout of the slot selection menu animation data.
 * @behavior The slot selection menu reads its text entries, ids and rank name lists from this block.
 */
typedef struct RestFrontendAnimateslotselectionmenuDataVariant4 {
    struct { s32 textId; void * text; } textEntries[50];
    s32 ids[62];
    struct { s32 rank; void * rankName; } rankNameLists[3][17];
    void * references[3];
} RestFrontendAnimateslotselectionmenuDataVariant4;
typedef char RestFrontendAnimateslotselectionmenuDataVariant4SizeCheck[sizeof(RestFrontendAnimateslotselectionmenuDataVariant4) == 1068 ? 1 : -1];

/**
 * Label id and pointer pairs of the slot selection menu.
 * @behavior The slot selection menu finds the text of each of 50 labels by its id.
 */
typedef struct SlotSelectionLabelIdPointerPairsUsRev1Layout {
    struct { s32 id; void * reference; } records[50];
} SlotSelectionLabelIdPointerPairsUsRev1Layout;
typedef char SlotSelectionLabelIdPointerPairsUsRev1LayoutSizeCheck[sizeof(SlotSelectionLabelIdPointerPairsUsRev1Layout) == 400 ? 1 : -1];

/**
 * One label of the slot selection menu.
 * @behavior The slot selection menu finds the text of the label by its id.
 */
typedef struct SlotSelectionLabel {
    s32 id;
    void *reference;
} SlotSelectionLabel;

/**
 * Label table of the slot selection menu.
 * @behavior The slot selection menu reads its 50 labels, menu event words and option lists from this table.
 */
typedef struct SlotSelectionLabelTable {
    SlotSelectionLabel labels[50];
    s32 menuEventWords[63];
    void *menuEventReference;
    SlotSelectionLabel rankLabels[15];
    s32 rankListId;
    void *rankListReferences[3];
    SlotSelectionLabel achievementLabels[15];
    s32 achievementListId;
    void *achievementListReferences[3];
    SlotSelectionLabel optionLabels[15];
    s32 optionListId;
    void *optionListReferences[4];
} SlotSelectionLabelTable;
typedef char SlotSelectionLabelTableSizeCheck[sizeof(SlotSelectionLabelTable) == 0x42C ? 1 : -1];

/**
 * Header of a character preview.
 * @behavior The character preview reads the widget id, unlock key, portrait and scales from this header.
 */
typedef struct CharacterPreviewHeader {
    s32 widgetId;
    s32 unlockKey;
    s32 portrait;
    f32 scale[4];
} CharacterPreviewHeader;
typedef char CharacterPreviewHeaderSizeCheck[sizeof(CharacterPreviewHeader) == 28 ? 1 : -1];

/**
 * Tail of the button widget handler data in US revision 1.
 * @behavior The button widget reads its rows, references and an id from this tail.
 */
typedef struct ButtonWidgetHandlerTailUsRev1Layout {
    struct { void * reference; s32 ids[2]; } rows[8];
    void * references[4];
    s32 id;
} ButtonWidgetHandlerTailUsRev1Layout;
typedef char ButtonWidgetHandlerTailUsRev1LayoutSizeCheck[sizeof(ButtonWidgetHandlerTailUsRev1Layout) == 116 ? 1 : -1];

/**
 * First data block of the pak dialog event dispatch.
 * @behavior The pak dialog event dispatch reads its ids, packed values, constants and reference from this block.
 */
typedef struct RestSmpOverlayDispatchPakDialogEventDataLayout455 {
    s32 ids[21];
    u32 packedValues[2];
    float constants[2];
    s32 ids2[2];
    void * reference;
    s32 id;
} RestSmpOverlayDispatchPakDialogEventDataLayout455;
typedef char RestSmpOverlayDispatchPakDialogEventDataLayout455SizeCheck[sizeof(RestSmpOverlayDispatchPakDialogEventDataLayout455) == 116 ? 1 : -1];

/**
 * Second data block of the pak dialog event dispatch.
 * @behavior The pak dialog event dispatch reads its ids, packed values, constants and reference from this block.
 */
typedef struct RestSmpOverlayDispatchPakDialogEventDataLayout456 {
    s32 ids[21];
    u32 packedValues[2];
    float constants[2];
    s32 ids2[2];
    float constant;
    u32 packedValue;
} RestSmpOverlayDispatchPakDialogEventDataLayout456;
typedef char RestSmpOverlayDispatchPakDialogEventDataLayout456SizeCheck[sizeof(RestSmpOverlayDispatchPakDialogEventDataLayout456) == 116 ? 1 : -1];

/**
 * Third data block of the pak dialog event dispatch.
 * @behavior The pak dialog event dispatch reads its ids, packed values and constants from this block.
 */
typedef struct RestSmpOverlayDispatchPakDialogEventDataLayout457 {
    s32 ids[21];
    u32 packedValues[2];
    float constants[2];
    s32 ids2[4];
} RestSmpOverlayDispatchPakDialogEventDataLayout457;
typedef char RestSmpOverlayDispatchPakDialogEventDataLayout457SizeCheck[sizeof(RestSmpOverlayDispatchPakDialogEventDataLayout457) == 116 ? 1 : -1];

/**
 * Style and text words of the pak dialog in the US build.
 * @behavior The pak dialog reads its packed values, constants, ids and text from this block.
 */
typedef struct PakDialogStyleAndTextWords_usLayout {
    u32 packedValues[2];
    float constants[2];
    s32 ids[2];
    char text[8];
} PakDialogStyleAndTextWords_usLayout;
typedef char PakDialogStyleAndTextWords_usLayoutSizeCheck[sizeof(PakDialogStyleAndTextWords_usLayout) == 32 ? 1 : -1];

/**
 * Data of the text entry character insert.
 * @behavior The text entry code reads its ids, references and text from this block.
 */
typedef struct RestEncodedInserttextentrycharacterHalfwords {
    s32 ids2[6];
    void * reference;
    char text[20];
    void * reference2;
    char text2[24];
    void * references[10];
    s32 id;
    u32 packedValue;
    s32 ids3[8];
    u32 packedValue2;
    s32 ids4[2];
    struct { void * reference; s32 ids[8]; } rows[3];
    void * reference3;
    s32 ids5[4];
    void * reference4;
    s32 ids6[28];
} RestEncodedInserttextentrycharacterHalfwords;
typedef char RestEncodedInserttextentrycharacterHalfwordsSizeCheck[sizeof(RestEncodedInserttextentrycharacterHalfwords) == 412 ? 1 : -1];

/**
 * Second layout of the text entry character insert data.
 * @behavior The text entry code reads its ids, references and text from this block.
 */
typedef struct RestEncodedInserttextentrycharacterHalfwordsVariant2 {
    s32 ids2[6];
    void * references[4];
    char text[20];
    void * references2[4];
    char text2[24];
    void * references3[24];
    s32 id;
    u32 packedValue;
    s32 ids3[8];
    u32 packedValue2;
    s32 ids4[2];
    void * reference;
    s32 ids5[8];
    void * reference2;
    struct { s32 ids[8]; void * reference; } rows[2];
    s32 ids6[4];
    void * reference3;
    s32 ids7[28];
} RestEncodedInserttextentrycharacterHalfwordsVariant2;
typedef char RestEncodedInserttextentrycharacterHalfwordsVariant2SizeCheck[sizeof(RestEncodedInserttextentrycharacterHalfwordsVariant2) == 492 ? 1 : -1];

/**
 * Third layout of the text entry character insert data.
 * @behavior The text entry code reads its ids, references and text from this block.
 */
typedef struct RestEncodedInserttextentrycharacterHalfwordsVariant3 {
    s32 ids2[6];
    void * references[4];
    char text[20];
    void * references2[4];
    char text2[24];
    void * references3[24];
    s32 id;
    u32 packedValue;
    s32 ids3[8];
    u32 packedValue2;
    s32 ids4[2];
    void * reference;
    s32 ids5[8];
    void * reference2;
    struct { s32 ids[8]; void * reference; } rows[2];
    s32 ids6[4];
    void * reference3;
    s32 ids7[28];
} RestEncodedInserttextentrycharacterHalfwordsVariant3;
typedef char RestEncodedInserttextentrycharacterHalfwordsVariant3SizeCheck[sizeof(RestEncodedInserttextentrycharacterHalfwordsVariant3) == 492 ? 1 : -1];

/**
 * Fourth layout of the text entry character insert data.
 * @behavior The text entry code reads its ids, references and text from this block.
 */
typedef struct RestEncodedInserttextentrycharacterHalfwordsVariant4 {
    s32 ids2[6];
    void * reference;
    char text[20];
    void * reference2;
    char text2[24];
    void * reference3;
    char text3[4];
    void * references[8];
    s32 id;
    u32 packedValue;
    s32 ids3[8];
    u32 packedValue2;
    s32 ids4[2];
    struct { void * reference; s32 ids[8]; } rows[3];
    void * reference4;
    s32 ids5[4];
    void * reference5;
    s32 ids6[28];
} RestEncodedInserttextentrycharacterHalfwordsVariant4;
typedef char RestEncodedInserttextentrycharacterHalfwordsVariant4SizeCheck[sizeof(RestEncodedInserttextentrycharacterHalfwordsVariant4) == 412 ? 1 : -1];

/**
 * Data of the profile reset widget pulse.
 * @behavior The profile reset widget reads its event handlers and node pair handlers from this block.
 */
typedef struct RestFrontendPulseProfileResetWidgetData {
    EventHandlerRecord profileResetHandlers[7];
    u32 retainedDispatchWords[2];
    EventHandlerRecord nodePairHandlers[4];
} RestFrontendPulseProfileResetWidgetData;
typedef char RestFrontendPulseProfileResetWidgetDataSizeCheck[sizeof(RestFrontendPulseProfileResetWidgetData) == 140 ? 1 : -1];

/**
 * Second layout of the profile reset widget pulse data.
 * @behavior The profile reset widget reads its ids and packed values from this block.
 */
typedef struct RestFrontendPulseProfileResetWidgetDataVariant2 {
    s32 ids[21];
    u32 packedValues[2];
    s32 ids2[12];
} RestFrontendPulseProfileResetWidgetDataVariant2;
typedef char RestFrontendPulseProfileResetWidgetDataVariant2SizeCheck[sizeof(RestFrontendPulseProfileResetWidgetDataVariant2) == 140 ? 1 : -1];

/**
 * Tail words of the profile reset widget in the US build.
 * @behavior The profile reset widget reads a packed value, text and ids from this tail.
 */
typedef struct FrontendPulseprofileresetwidgetPointerWordsTailUsLayout {
    u32 packedValue;
    char text[4];
    s32 ids[12];
} FrontendPulseprofileresetwidgetPointerWordsTailUsLayout;
typedef char FrontendPulseprofileresetwidgetPointerWordsTailUsLayoutSizeCheck[sizeof(FrontendPulseprofileresetwidgetPointerWordsTailUsLayout) == 56 ? 1 : -1];

/**
 * First words of the menu box corners data.
 * @behavior The menu box drawing reads its id, text and packed values from this block.
 */
typedef struct RestGMenuboxcornersWords1 {
    s32 id;
    char text[28];
    u32 packedValue;
    float constant;
    s32 id2;
} RestGMenuboxcornersWords1;
typedef char RestGMenuboxcornersWords1SizeCheck[sizeof(RestGMenuboxcornersWords1) == 44 ? 1 : -1];

/**
 * Second layout of the first menu box corners words.
 * @behavior The menu box drawing reads its id, text and packed values from this block.
 */
typedef struct RestGMenuboxcornersWords1Variant2 {
    s32 id;
    char text[28];
    u32 packedValue;
    s32 ids[2];
} RestGMenuboxcornersWords1Variant2;
typedef char RestGMenuboxcornersWords1Variant2SizeCheck[sizeof(RestGMenuboxcornersWords1Variant2) == 44 ? 1 : -1];

/**
 * Third layout of the first menu box corners words.
 * @behavior The menu box drawing reads its id, text and packed values from this block.
 */
typedef struct RestGMenuboxcornersWords1Variant3 {
    s32 id;
    char text[32];
    u32 packedValue;
    s32 id2;
} RestGMenuboxcornersWords1Variant3;
typedef char RestGMenuboxcornersWords1Variant3SizeCheck[sizeof(RestGMenuboxcornersWords1Variant3) == 44 ? 1 : -1];

/**
 * Fourth layout of the first menu box corners words.
 * @behavior The menu box drawing reads its id and text from this block.
 */
typedef struct RestGMenuboxcornersWords1Variant4 {
    s32 id;
    char text[36];
    s32 id2;
} RestGMenuboxcornersWords1Variant4;
typedef char RestGMenuboxcornersWords1Variant4SizeCheck[sizeof(RestGMenuboxcornersWords1Variant4) == 44 ? 1 : -1];

/**
 * Fifth layout of the first menu box corners words.
 * @behavior The menu box drawing reads its id and text from this block.
 */
typedef struct RestGMenuboxcornersWords1Variant5 {
    s32 id;
    char text[36];
    s32 id2;
} RestGMenuboxcornersWords1Variant5;
typedef char RestGMenuboxcornersWords1Variant5SizeCheck[sizeof(RestGMenuboxcornersWords1Variant5) == 44 ? 1 : -1];

/**
 * Menu box corner data.
 * @behavior The menu box drawing reads its ids, constants, packed values and text from this block.
 */
typedef struct RestMenuBoxCornersData {
    s32 id;
    float constants3[4];
    struct { u32 packedValue1; char text1[4]; s32 id; float constants1[4]; u32 packedValue2; char text2[12]; float constants2[3]; } rows[2];
    s32 id2;
    char text[4];
    s32 id3;
    float constants4[4];
    u32 packedValue;
    char text2[8];
    float constants5[4];
    u32 packedValue2;
    char text3[4];
    s32 id4;
    float constants6[4];
    u32 packedValue3;
    s32 ids[2];
    float constants7[4];
    u32 packedValue4;
    char text4[4];
} RestMenuBoxCornersData;
typedef char RestMenuBoxCornersDataSizeCheck[sizeof(RestMenuBoxCornersData) == 252 ? 1 : -1];

/**
 * First level text words of the menu box corners.
 * @behavior The menu box drawing reads its ids, constant, text and packed values from this block.
 */
typedef struct GMenuboxcornersLevelTextWords1Layout {
    s32 ids[2];
    float constant;
    char text[28];
    struct { void * reference; char text[24]; } rows[3];
    void * reference;
    u32 packedValue;
    u32 packedValues[11];
    void * reference2;
} GMenuboxcornersLevelTextWords1Layout;
typedef char GMenuboxcornersLevelTextWords1LayoutSizeCheck[sizeof(GMenuboxcornersLevelTextWords1Layout) == 180 ? 1 : -1];

/**
 * Second layout of the menu box corner data.
 * @behavior The menu box drawing reads its ids, constants, packed values and text from this block.
 */
typedef struct RestMenuBoxCornersDataVariant2 {
    s32 id;
    float constants2[4];
    u32 packedValue;
    char text[4];
    s32 id2;
    char text2[12];
    float constant;
    u32 packedValue2;
    char text3[12];
    float constants3[3];
    u32 packedValue3;
    char text4[4];
    s32 id3;
    float constants4[4];
    u32 packedValue4;
    char text5[12];
    float constants5[3];
    s32 id4;
    struct { char text[8]; float constants[4]; u32 packedValue; } rows[2];
    char text6[4];
    s32 id5;
    float constants6[4];
    u32 packedValue5;
    s32 ids[2];
    float constants7[4];
    u32 packedValue6;
    char text7[4];
} RestMenuBoxCornersDataVariant2;
typedef char RestMenuBoxCornersDataVariant2SizeCheck[sizeof(RestMenuBoxCornersDataVariant2) == 252 ? 1 : -1];

/**
 * First level text words of the menu box corners for the other level set.
 * @behavior The menu box drawing reads its ids, constant, text and packed values from this block.
 */
typedef struct GMenuboxcornersOurclevelTextWords1Layout {
    s32 ids[2];
    float constant;
    char text[28];
    struct { void * reference; char text[24]; } rows[3];
    void * reference;
    u32 packedValue;
    u32 packedValues[11];
    void * reference2;
} GMenuboxcornersOurclevelTextWords1Layout;
typedef char GMenuboxcornersOurclevelTextWords1LayoutSizeCheck[sizeof(GMenuboxcornersOurclevelTextWords1Layout) == 180 ? 1 : -1];

/**
 * One menu font style.
 * @behavior Menu text drawing reads the style's kind, size, spacing, colors and shadow color from this record.
 */
typedef struct MenuFontStyleRecord {
    s32 kind;
    float width;
    float height;
    float scaleX;
    float scaleY;
    u8 shadowOffset;
    u8 textColor[3];
    u8 shadowColor[3];
    u8 alignmentPadding;
} MenuFontStyleRecord;
typedef char MenuFontStyleRecordSizeCheck[sizeof(MenuFontStyleRecord) == 28 ? 1 : -1];

/**
 * Menu style records of the European extended build.
 * @behavior Menu text drawing picks a group of nine styles by the language index.
 */
typedef struct FloatRecordWordsEuXLayout {
    /* Three language groups of nine styles; Menu_DrawStyledMenuText uses languageIndex * 9. */
    MenuFontStyleRecord styles[27];
} FloatRecordWordsEuXLayout;
typedef char FloatRecordWordsEuXLayoutSizeCheck[sizeof(FloatRecordWordsEuXLayout) == 756 ? 1 : -1];

/**
 * Second level text words of the menu box corners.
 * @behavior The menu box drawing reads its ids, constant, level text, packed values and references from this block.
 */
typedef struct GMenuboxcornersLevelTextWords2Layout {
    s32 ids[2];
    float constant;
    char levelText[24];
    void * references[4];
    char lodChangeDistanceText[24];
    void * references2[4];
    char globalScalerText[24];
    void * references3[4];
    char musicText[24];
    void * references4[4];
    u32 packedValue;
    u32 packedValues[11];
    void * references5[4];
} GMenuboxcornersLevelTextWords2Layout;

/**
 * Menu style records of the European build.
 * @behavior Menu text drawing picks a group of nine styles by the language index.
 */
typedef struct FloatRecordWordsEuLayout {
    /* Three language groups of nine styles; Menu_DrawStyledMenuText uses languageIndex * 9. */
    MenuFontStyleRecord styles[27];
} FloatRecordWordsEuLayout;
typedef char FloatRecordWordsEuLayoutSizeCheck[sizeof(FloatRecordWordsEuLayout) == 756 ? 1 : -1];

/**
 * Third level text words of the menu box corners.
 * @behavior The menu box drawing reads its ids, constant, level text, packed values and references from this block.
 */
typedef struct GMenuboxcornersLevelTextWords3Layout {
    s32 ids[2];
    float constant;
    char levelText[24];
    void * references[4];
    char lodChangeDistanceText[24];
    void * references2[4];
    char globalScalerText[24];
    void * references3[4];
    char musicText[24];
    void * references4[4];
    u32 packedValue;
    u32 packedValues[11];
    void * references5[4];
} GMenuboxcornersLevelTextWords3Layout;

/**
 * Words that end with a minus one sentinel and a float.
 * @behavior The code that walks the table reads the ids and the float constant from this record.
 */
typedef struct RestMinusOneSentinelWords {
    s32 ids[3];
    float constant;
} RestMinusOneSentinelWords;
typedef char RestMinusOneSentinelWordsSizeCheck[sizeof(RestMinusOneSentinelWords) == 16 ? 1 : -1];

/**
 * Words that end with a minus one sentinel and a packed value.
 * @behavior The code that walks the table reads the ids and the packed value from this record.
 */
typedef struct RestMinusOneSentinelWordsVariant2 {
    s32 ids[3];
    u32 packedValue;
} RestMinusOneSentinelWordsVariant2;
typedef char RestMinusOneSentinelWordsVariant2SizeCheck[sizeof(RestMinusOneSentinelWordsVariant2) == 16 ? 1 : -1];

/**
 * Event handlers of the sound options screen.
 * @behavior The sound options screen reads its handler rows and the alternate handler rows from this block.
 */
typedef struct RestMenuCreateSoundOptionsScreenData {
    EventHandlerRecord soundOptionsHandlers[7];
    EventHandlerRecord alternateSoundOptionsHandlers[7];
} RestMenuCreateSoundOptionsScreenData;
typedef char RestMenuCreateSoundOptionsScreenDataSizeCheck[sizeof(RestMenuCreateSoundOptionsScreenData) == 168 ? 1 : -1];

/**
 * Second layout of the sound options event handlers.
 * @behavior The sound options screen reads its 14 handler rows from this block.
 */
typedef struct RestMenuCreateSoundOptionsScreenDataVariant2 {
    EventHandlerRecord records[14];
} RestMenuCreateSoundOptionsScreenDataVariant2;
typedef char RestMenuCreateSoundOptionsScreenDataVariant2SizeCheck[sizeof(RestMenuCreateSoundOptionsScreenDataVariant2) == 168 ? 1 : -1];

/**
 * Third layout of the sound options event handlers.
 * @behavior The sound options screen reads its handler rows and the alternate handler rows from this block.
 */
typedef struct RestMenuCreateSoundOptionsScreenDataVariant3 {
    EventHandlerRecord soundOptionsHandlers[7];
    EventHandlerRecord alternateSoundOptionsHandlers[7];
} RestMenuCreateSoundOptionsScreenDataVariant3;
typedef char RestMenuCreateSoundOptionsScreenDataVariant3SizeCheck[sizeof(RestMenuCreateSoundOptionsScreenDataVariant3) == 168 ? 1 : -1];

/**
 * Tail handlers of the sound options screen in the US build.
 * @behavior The sound options screen reads five handler rows and five alternate rows from this tail.
 */
typedef struct MenuCreatesoundoptionsscreenPointerWordsTailUsLayout {
    EventHandlerRecord soundOptionsHandlers[5];
    EventHandlerRecord alternateSoundOptionsHandlers[7];
} MenuCreatesoundoptionsscreenPointerWordsTailUsLayout;
typedef char MenuCreatesoundoptionsscreenPointerWordsTailUsLayoutSizeCheck[sizeof(MenuCreatesoundoptionsscreenPointerWordsTailUsLayout) == 144 ? 1 : -1];

/**
 * Words of the settings column event dispatcher.
 * @behavior The settings column dispatcher reads its ids and references from this block.
 */
typedef struct MenuDispatchsettingscolumneventPointerWords1Layout {
    s32 ids3[2];
    void * reference;
    s32 ids4[5];
    struct { void * reference; s32 ids[2]; } rows[3];
    void * references[4];
    struct { s32 ids[2]; void * reference; } idReferenceRows[5];
    s32 ids5[2];
    void * references2[4];
} MenuDispatchsettingscolumneventPointerWords1Layout;
typedef char MenuDispatchsettingscolumneventPointerWords1LayoutSizeCheck[sizeof(MenuDispatchsettingscolumneventPointerWords1Layout) == 168 ? 1 : -1];

/**
 * Event handlers of the settings table.
 * @behavior The settings table reads its 14 handler rows from this block.
 */
typedef struct RestMenuDispatchSettingsTableEventData {
    EventHandlerRecord records[14];
} RestMenuDispatchSettingsTableEventData;

/**
 * Second layout of the settings table event handlers.
 * @behavior The settings table reads its handler rows and the alternate handler rows from this block.
 */
typedef struct RestMenuDispatchSettingsTableEventDataVariant2 {
    EventHandlerRecord settingsHandlers[7];
    EventHandlerRecord alternateSettingsHandlers[7];
} RestMenuDispatchSettingsTableEventDataVariant2;
typedef char RestMenuDispatchSettingsTableEventDataVariant2SizeCheck[sizeof(RestMenuDispatchSettingsTableEventDataVariant2) == 168 ? 1 : -1];

/**
 * Event handlers of the player settings screen.
 * @behavior The player settings screen reads its handler rows and the alternate handler rows from this block.
 */
typedef struct RestPlayerDispatchPlayerSettingsEventData {
    EventHandlerRecord playerSettingsHandlers[10];
    EventHandlerRecord alternatePlayerSettingsHandlers[9];
    u32 alignmentPadding;
} RestPlayerDispatchPlayerSettingsEventData;
typedef char RestPlayerDispatchPlayerSettingsEventDataSizeCheck[sizeof(RestPlayerDispatchPlayerSettingsEventData) == 232 ? 1 : -1];

/**
 * Second layout of the player settings event handlers.
 * @behavior The player settings screen reads its handler rows and the alternate handler rows from this block.
 */
typedef struct RestPlayerDispatchPlayerSettingsEventDataVariant2 {
    EventHandlerRecord playerSettingsHandlers[10];
    EventHandlerRecord alternatePlayerSettingsHandlers[9];
    u32 alignmentPadding;
} RestPlayerDispatchPlayerSettingsEventDataVariant2;
typedef char RestPlayerDispatchPlayerSettingsEventDataVariant2SizeCheck[sizeof(RestPlayerDispatchPlayerSettingsEventDataVariant2) == 232 ? 1 : -1];

/**
 * Third layout of the player settings event data.
 * @behavior The player settings screen reads its ids and a float constant from this block.
 */
typedef struct RestPlayerDispatchPlayerSettingsEventDataVariant3 {
    s32 ids[57];
    float constant;
} RestPlayerDispatchPlayerSettingsEventDataVariant3;
typedef char RestPlayerDispatchPlayerSettingsEventDataVariant3SizeCheck[sizeof(RestPlayerDispatchPlayerSettingsEventDataVariant3) == 232 ? 1 : -1];

/**
 * Player settings event data of the US build.
 * @behavior The player settings screen reads its ids and a packed value from this block.
 */
typedef struct PlayerSettingsEventHandlersUsLayout {
    s32 ids[51];
    u32 packedValue;
    s32 ids2[44];
} PlayerSettingsEventHandlersUsLayout;
typedef char PlayerSettingsEventHandlersUsLayoutSizeCheck[sizeof(PlayerSettingsEventHandlersUsLayout) == 384 ? 1 : -1];

/**
 * A float constant with four references.
 * @behavior A caller reads the constant and the four references of the row.
 */
typedef struct EncodedConstantRow {
    float constant;
    void * references[4];
} EncodedConstantRow;

/**
 * A packed value with four references.
 * @behavior A caller reads the packed value and the four references of the row.
 */
typedef struct EncodedPackedRow {
    u32 packedValue;
    void * references[4];
} EncodedPackedRow;

/**
 * A float value with four links.
 * @behavior A caller reads the float and the four links of the row.
 */
typedef struct SelfLinkedFloatRow {
    float value;
    void * links[4];
} SelfLinkedFloatRow;
/**
 * A word value with four links.
 * @behavior A caller reads the word and the four links of the row.
 */
typedef struct SelfLinkedWordRow {
    u32 value;
    void * links[4];
} SelfLinkedWordRow;

/**
 * Graphics data words with screen message links.
 * @behavior The game reads its screen message links, power scales and linked rows from this block.
 */
typedef struct GfxdataEncodedWordsLayout {
    void * screenMessageLinks[2674];
    SelfLinkedFloatRow powerScales[15];
    SelfLinkedWordRow characterCodes[19];
    SelfLinkedFloatRow fractionScales[2];
    SelfLinkedWordRow formatCodes[3];
    void * trailingLinks[9];
    s32 trailingId;
} GfxdataEncodedWordsLayout;
typedef char GfxdataEncodedWordsLayoutSizeCheck[sizeof(GfxdataEncodedWordsLayout) == 11516 ? 1 : -1];


/**
 * Ids of the main code data.
 * @behavior The main code reads nine ids from this block.
 */
typedef struct MaincodeEncodedWordsLayout {
    s32 ids[9];
} MaincodeEncodedWordsLayout;
typedef char MaincodeEncodedWordsLayoutSizeCheck[sizeof(MaincodeEncodedWordsLayout) == 36 ? 1 : -1];

/**
 * Ids of the third overlay data.
 * @behavior The overlay reads three ids from this block.
 */
typedef struct Ovl3EncodedWordsLayout {
    s32 ids[3];
} Ovl3EncodedWordsLayout;
typedef char Ovl3EncodedWordsLayoutSizeCheck[sizeof(Ovl3EncodedWordsLayout) == 12 ? 1 : -1];

/**
 * Key label data of the on screen keyboard.
 * @behavior The keyboard reads its scale steps, packed values and references from this block.
 */
typedef struct KeyboardKeyLabelWordsLayout {
    struct { float constant; void * reference; } scaleStepRows[15];
    struct { u32 packedValue; void * reference; } keyCharacterRows[19];
    struct { float constant; void * reference; } fineScaleStepRows[2];
    struct { u32 packedValue; void * reference; } keyCodeRows[2];
    u32 packedValue;
    void * references[3];
} KeyboardKeyLabelWordsLayout;
typedef char KeyboardKeyLabelWordsLayoutSizeCheck[sizeof(KeyboardKeyLabelWordsLayout) == 320 ? 1 : -1];

/**
 * Ids of the overlay one constants.
 * @behavior The overlay reads four ids from this block.
 */
typedef struct OverlayOneCFloatConstantWordsLayout {
    s32 ids[4];
} OverlayOneCFloatConstantWordsLayout;

/**
 * Event handler address table of the European build.
 * @behavior The code reads its light words, camera view commands, director text and material mask texture from this table.
 */
typedef struct EventHandlerAddressTable_euLayout {
    u32 directionalLightWords[4];
    DisplayListCommandWords cameraView[6];
    DisplayListCommandWords cameraViewSecondary[12];
    DisplayListCommandWords textureTileDefault[16];
    DisplayListCommandWords textureTileWrapped[16];
    DisplayListCommandWords textureTileAlternate[19];
    DisplayListCommandWords textureTilePalette[19];
    DisplayListCommandWords textureTileFinish[19];
    DisplayListCommandWords geometryDefaultMaterial[17];
    DisplayListCommandWords geometryAlternateMaterial[17];
    char retainedProgrammerText[8];
    struct { u32 handler; u32 flags; } effectCallbacks[37];
    char retainedDirectorText[8];
    u8 materialIntensityMaskTexture[16][16];
} EventHandlerAddressTable_euLayout;
typedef char EventHandlerAddressTable_euLayoutSizeCheck[sizeof(EventHandlerAddressTable_euLayout) == 1712 ? 1 : -1];

/**
 * Character preview records of the US build.
 * @behavior The character preview reads its slot records, ids and text from this block.
 */
typedef struct CharacterPreviewRecordWordsUsLayout {
    struct { void * name; s32 resource; s32 character; s32 animation; float scaleDistance[8]; float positions[12]; s32 lightOffsets[4]; } profiles[16]; /* CharacterPreviewProfile */
    void * reference2;
    s32 ids7[66];
    char text[8];
} CharacterPreviewRecordWordsUsLayout;
typedef char CharacterPreviewRecordWordsUsLayoutSizeCheck[sizeof(CharacterPreviewRecordWordsUsLayout) == 2068 ? 1 : -1];

/**
 * Text and link block of the boss screens.
 * @behavior The boss screens read their screen message links and health text links from this block.
 */
typedef struct BossActivTextLayout {
    void * screenMessageLinks[24];
    void * health2TextLinks[4];
    void * health10TextLinks[4];
    void * health15TextLinks[4];
    void * health25TextLinks[4];
    void * health50TextLinks[4];
    void * fullHealthTextLinks[4];
    void * ultraHealthTextLinks[12];
    void * invincibilityTextLinks[4];
    void * planeWalkerTextLinks[4];
    void * flashlightTextLinks[4];
    void * flashlightBatteryTextLinks[4];
    void * infraredGogglesTextLinks[4];
    void * breathOfLifeTextLinks[4];
    void * eyeOfTruthTextLinks[4];
    void * leapOfFaithTextLinks[4];
    void * whispersTextLinks[4];
    void * heartOfFireTextLinks[4];
    void * blueEagleFeatherTextLinks[4];
    void * greyEagleFeatherTextLinks[4];
    void * brownEagleFeatherTextLinks[4];
    void * purpleEagleFeatherTextLinks[4];
    void * redEagleFeatherTextLinks[4];
    void * nukeWeaponPartTextLinks[4];
    void * retaliationTextLinks[284];
    void * energyRoundsTextLinks[4];
    void * energyRounds2TextLinks[4];
    void * bulletRoundsTextLinks[4];
    void * bulletRounds2TextLinks[4];
    void * explosiveRoundsTextLinks[4];
    void * explosiveRounds2TextLinks[4];
    void * ammoPackTextLinks[3132];
    SelfLinkedFloatRow powerScales[15];
    SelfLinkedWordRow characterCodes[19];
    SelfLinkedFloatRow fractionScales[2];
    SelfLinkedWordRow formatCodes[3];
    void * trailingLinks[9];
    char trailingText[12];
} BossActivTextLayout;
typedef char BossActivTextLayoutSizeCheck[sizeof(BossActivTextLayout) == 15084 ? 1 : -1];

/**
 * First widget data block of the arena catalogue hiding.
 * @behavior The scenario setup reads its ids, rows and references from this block.
 */
typedef struct ScenariosetupHidearenacataloguewidgetsEncodedWordsLayout866 {
    s32 ids2[201];
    struct { void * reference; s32 ids[2]; } rows[11];
    void * references[4];
    s32 ids3[40];
} ScenariosetupHidearenacataloguewidgetsEncodedWordsLayout866;
typedef char ScenariosetupHidearenacataloguewidgetsEncodedWordsLayout866SizeCheck[sizeof(ScenariosetupHidearenacataloguewidgetsEncodedWordsLayout866) == 1112 ? 1 : -1];

/**
 * Second widget data block of the arena catalogue hiding.
 * @behavior The scenario setup reads its ids, rows and references from this block.
 */
typedef struct ScenariosetupHidearenacataloguewidgetsEncodedWordsLayout867 {
    s32 ids2[201];
    struct { void * reference; s32 ids[2]; } rows[11];
    void * references[4];
    s32 ids3[40];
} ScenariosetupHidearenacataloguewidgetsEncodedWordsLayout867;
typedef char ScenariosetupHidearenacataloguewidgetsEncodedWordsLayout867SizeCheck[sizeof(ScenariosetupHidearenacataloguewidgetsEncodedWordsLayout867) == 1112 ? 1 : -1];

/**
 * Third widget data block of the arena catalogue hiding.
 * @behavior The scenario setup reads its ids, rows and references from this block.
 */
typedef struct ScenariosetupHidearenacataloguewidgetsEncodedWordsLayout868 {
    s32 ids2[201];
    struct { void * reference; s32 ids[2]; } rows[11];
    void * references[4];
    s32 ids3[40];
} ScenariosetupHidearenacataloguewidgetsEncodedWordsLayout868;
typedef char ScenariosetupHidearenacataloguewidgetsEncodedWordsLayout868SizeCheck[sizeof(ScenariosetupHidearenacataloguewidgetsEncodedWordsLayout868) == 1112 ? 1 : -1];

/**
 * Fourth widget data block of the arena catalogue hiding.
 * @behavior The scenario setup reads its ids, rows and references from this block.
 */
typedef struct ScenariosetupHidearenacataloguewidgetsEncodedWordsLayout869 {
    s32 ids2[201];
    struct { void * reference; s32 ids[2]; } rows[11];
    void * references[4];
    s32 ids3[40];
} ScenariosetupHidearenacataloguewidgetsEncodedWordsLayout869;
typedef char ScenariosetupHidearenacataloguewidgetsEncodedWordsLayout869SizeCheck[sizeof(ScenariosetupHidearenacataloguewidgetsEncodedWordsLayout869) == 1112 ? 1 : -1];

/**
 * Constants of the track overlay.
 * @behavior The track overlay reads three float constants from this block.
 */
typedef struct TrackDrawtrackoverlayEncodedWordsBlock1Layout {
    float constants[3];
} TrackDrawtrackoverlayEncodedWordsBlock1Layout;
typedef char TrackDrawtrackoverlayEncodedWordsBlock1LayoutSizeCheck[sizeof(TrackDrawtrackoverlayEncodedWordsBlock1Layout) == 12 ? 1 : -1];

/**
 * First controller state and event block of the widgets.
 * @behavior The widget code reads its ids, constants and a reference from this block.
 */
typedef struct RestsmpControllerStateAndEventWordsLayout872 {
    s32 ids[17];
    float constants[2];
    s32 ids2[2];
    void * reference;
    s32 id;
} RestsmpControllerStateAndEventWordsLayout872;
typedef char RestsmpControllerStateAndEventWordsLayout872SizeCheck[sizeof(RestsmpControllerStateAndEventWordsLayout872) == 92 ? 1 : -1];

/**
 * Second controller state and event block of the widgets.
 * @behavior The widget code reads its ids, packed values and constant from this block.
 */
typedef struct RestsmpControllerStateAndEventWordsLayout873 {
    s32 ids[17];
    u32 packedValues[2];
    s32 id;
    float constant;
    u32 packedValues2[2];
} RestsmpControllerStateAndEventWordsLayout873;
typedef char RestsmpControllerStateAndEventWordsLayout873SizeCheck[sizeof(RestsmpControllerStateAndEventWordsLayout873) == 92 ? 1 : -1];

/**
 * Third controller state and event block of the widgets.
 * @behavior The widget code reads 23 ids from this block.
 */
typedef struct RestsmpControllerStateAndEventWordsLayout874 {
    s32 ids[23];
} RestsmpControllerStateAndEventWordsLayout874;
typedef char RestsmpControllerStateAndEventWordsLayout874SizeCheck[sizeof(RestsmpControllerStateAndEventWordsLayout874) == 92 ? 1 : -1];

/**
 * Fourth controller state and event block of the widgets.
 * @behavior The widget code reads its ids, text and packed values from this block.
 */
typedef struct RestsmpControllerStateAndEventWordsLayout875 {
    s32 ids[17];
    char text[4];
    u32 packedValue;
    s32 ids2[2];
    u32 packedValue2;
    char text2[4];
} RestsmpControllerStateAndEventWordsLayout875;
typedef char RestsmpControllerStateAndEventWordsLayout875SizeCheck[sizeof(RestsmpControllerStateAndEventWordsLayout875) == 92 ? 1 : -1];

/**
 * Fifth controller state and event block of the widgets.
 * @behavior The widget code reads 23 ids from this block.
 */
typedef struct RestsmpControllerStateAndEventWordsLayout876 {
    s32 ids[23];
} RestsmpControllerStateAndEventWordsLayout876;
typedef char RestsmpControllerStateAndEventWordsLayout876SizeCheck[sizeof(RestsmpControllerStateAndEventWordsLayout876) == 92 ? 1 : -1];

/**
 * Tails of the widget controller event records.
 * @behavior The widget code reads its ids and references from these tails.
 */
typedef struct SmpControllerEventRecordTails {
    s32 ids[5];
    void * reference;
    s32 ids2[2];
    void * references[4];
    s32 ids3[5];
    void * reference2;
    s32 ids4[2];
    void * references2[5];
    s32 ids5[2];
} SmpControllerEventRecordTails;
typedef char SmpControllerEventRecordTailsSizeCheck[sizeof(SmpControllerEventRecordTails) == 108 ? 1 : -1];

/**
 * Ids of the widget event handler tables.
 * @behavior The widget event dispatch reads 132 ids from this block.
 */
typedef struct RestsmpEventHandlerTablesLayout880 {
    s32 ids[132];
} RestsmpEventHandlerTablesLayout880;
typedef char RestsmpEventHandlerTablesLayout880SizeCheck[sizeof(RestsmpEventHandlerTablesLayout880) == 528 ? 1 : -1];

/**
 * Event tables of the widget kinds.
 * @behavior Each widget kind reads its event table from here, which ends with a zero row and is padded to 16 bytes.
 */
typedef struct RestsmpEventHandlerTablesLayout881 {
    /* Each SMP widget kind's event table ends with a zero record and is padded to 16 bytes with stale words. */
    struct { EventHandlerRecord handlers[3]; u32 alignmentFill[3]; } frameAnimHandlers;
    struct { EventHandlerRecord handlers[3]; u32 alignmentFill[3]; } flickerHandlers;
    struct { EventHandlerRecord handlers[3]; u32 alignmentFill[3]; } sliderFadeHandlers;
    struct { EventHandlerRecord handlers[9]; u32 alignmentFill; } sliderListHandlers;
    struct { EventHandlerRecord handlers[7]; u32 alignmentFill[3]; } buttonListHandlers;
    struct { EventHandlerRecord handlers[5]; u32 alignmentFill; } buttonHandlers;
    struct { EventHandlerRecord handlers[9]; u32 alignmentFill; } overlayHandlers;
} RestsmpEventHandlerTablesLayout881;
typedef char RestsmpEventHandlerTablesLayout881SizeCheck[sizeof(RestsmpEventHandlerTablesLayout881) == 528 ? 1 : -1];


/**
 * Decimal powers pool.
 * @behavior The number formatting code reads the pool of decimal powers from this record.
 */
typedef struct RestDecimalPowersPool5 { u32 prefix[2]; double powers[9]; char tail[8]; } RestDecimalPowersPool5;

/**
 * Initial word of the player pool.
 * @behavior The player pool starts from this state word.
 */
typedef struct PlayerPoolInitWords {
    s32 state;
} PlayerPoolInitWords;

/**
 * Two raw bytes.
 * @behavior Data sections that hold two bytes with no further structure use this record.
 */
typedef struct RestBytes2 {
    u8 bytes[2];
} RestBytes2;

/**
 * Decimal powers pool with its prefix.
 * @behavior The number formatting code reads the powers table and the bytes around it from this record.
 */
typedef struct RestDecimalPowersPool621 { u32 prefix[2]; double powers[9]; char tail[8]; } RestDecimalPowersPool621;



/**
 * Decimal powers table with a prefix and tail.
 * @behavior The number formatting code reads the prefix, nine powers and the tail from this record.
 */
typedef struct RestDecimalPowersPool793 { u32 prefix[2]; double powers[9]; char tail[8]; } RestDecimalPowersPool793;

/**
 * Linker records that follow the block 17 of the tenth overlay data.
 * @behavior The overlay linker records are read as line increments, patches and switch offsets in this block.
 */
typedef struct Ovldat10EncodedWordsBlock17AfterLayout {
    u8 record0_line_inc_opcode;
    u8 record0_line_inc_offsetLE[2];
    u8 record0_line_inc_deltaLE;
    u8 record1_patch_opcode;
    u8 record1_patch_relocationKind;
    u8 record1_patch_offsetLE[2];
    u8 record1_patch_expression[9];
    u8 record2_patch_opcode;
    u8 record2_patch_relocationKind;
    u8 record2_patch_offsetLE[2];
    u8 record2_patch_expression[9];
    u8 record3_line_inc_opcode;
    u8 record3_line_inc_offsetLE[2];
    u8 record4_patch_opcode;
    u8 record4_patch_relocationKind;
    u8 record4_patch_offsetLE[2];
    u8 record4_patch_expression[9];
    u8 record5_line_inc_opcode;
    u8 record5_line_inc_offsetLE[2];
    u8 record5_line_inc_deltaLE;
    u8 record6_patch_opcode;
    u8 record6_patch_relocationKind;
    u8 record6_patch_offsetLE[2];
    u8 record6_patch_expression[9];
    u8 record7_patch_opcode;
    u8 record7_patch_relocationKind;
    u8 record7_patch_offsetLE[2];
    u8 record7_patch_expression[9];
    u8 record8_line_inc_opcode;
    u8 record8_line_inc_offsetLE[2];
    u8 record9_patch_opcode;
    u8 record9_patch_relocationKind;
    u8 record9_patch_offsetLE[2];
    u8 record9_patch_expression[9];
    u8 record10_line_inc_opcode;
    u8 record10_line_inc_offsetLE[2];
    u8 record10_line_inc_deltaLE;
    u8 record11_patch_opcode;
    u8 record11_patch_relocationKind;
    u8 record11_patch_offsetLE[2];
    u8 record11_patch_expression[9];
    u8 record12_patch_opcode;
    u8 record12_patch_relocationKind;
    u8 record12_patch_offsetLE[2];
    u8 record12_patch_expression[9];
    u8 record13_line_inc_opcode;
    u8 record13_line_inc_offsetLE[2];
    u8 record13_line_inc_deltaLE;
    u8 record14_patch_opcode;
    u8 record14_patch_relocationKind;
    u8 record14_patch_offsetLE[2];
    u8 record14_patch_expression[9];
    u8 record15_line_inc_opcode;
    u8 record15_line_inc_offsetLE[2];
    u8 record15_line_inc_deltaLE;
    u8 record16_patch_opcode;
    u8 record16_patch_relocationKind;
    u8 record16_patch_offsetLE[2];
    u8 record16_patch_expression[9];
    u8 record17_patch_opcode;
    u8 record17_patch_relocationKind;
    u8 record17_patch_offsetLE[2];
    u8 record17_patch_expression[9];
    u8 record18_line_inc_opcode;
    u8 record18_line_inc_offsetLE[2];
    u8 record19_patch_opcode;
    u8 record19_patch_relocationKind;
    u8 record19_patch_offsetLE[2];
    u8 record19_patch_expression[9];
    u8 record20_line_inc_opcode;
    u8 record20_line_inc_offsetLE[2];
    u8 record20_line_inc_deltaLE;
    u8 record21_patch_opcode;
    u8 record21_patch_relocationKind;
    u8 record21_patch_offsetLE[2];
    u8 record21_patch_expression[9];
    u8 record22_patch_opcode;
    u8 record22_patch_relocationKind;
    u8 record22_patch_offsetLE[2];
    u8 record22_patch_expression[9];
    u8 record23_line_inc_opcode;
    u8 record23_line_inc_offsetLE[2];
    u8 record24_patch_opcode;
    u8 record24_patch_relocationKind;
    u8 record24_patch_offsetLE[2];
    u8 record24_patch_expression[9];
    u8 record25_line_inc_opcode;
    u8 record25_line_inc_offsetLE[2];
    u8 record25_line_inc_deltaLE;
    u8 record26_patch_opcode;
    u8 record26_patch_relocationKind;
    u8 record26_patch_offsetLE[2];
    u8 record26_patch_expression[9];
    u8 record27_patch_opcode;
    u8 record27_patch_relocationKind;
    u8 record27_patch_offsetLE[2];
    u8 record27_patch_expression[9];
    u8 record28_patch_opcode;
    u8 record28_patch_relocationKind;
    u8 record28_patch_offsetLE[2];
    u8 record28_patch_expression[9];
    u8 record29_patch_opcode;
    u8 record29_patch_relocationKind;
    u8 record29_patch_offsetLE[2];
    u8 record29_patch_expression[9];
    u8 record30_patch_opcode;
    u8 record30_patch_relocationKind;
    u8 record30_patch_offsetLE[2];
    u8 record30_patch_expression[3];
    u8 record31_line_inc_opcode;
    u8 record31_line_inc_offsetLE[2];
    u8 record32_patch_opcode;
    u8 record32_patch_relocationKind;
    u8 record32_patch_offsetLE[2];
    u8 record32_patch_expression[9];
    u8 record33_line_inc_opcode;
    u8 record33_line_inc_offsetLE[2];
    u8 record33_line_inc_deltaLE;
    u8 record34_line_inc_opcode;
    u8 record34_line_inc_offsetLE[2];
    u8 record34_line_inc_deltaLE;
    u8 record35_line_inc_opcode;
    u8 record35_line_inc_offsetLE[2];
    u8 record35_line_inc_deltaLE;
    u8 record36_line_inc_opcode;
    u8 record36_line_inc_offsetLE[2];
    u8 record36_line_inc_deltaLE;
    u8 record37_line_inc_opcode;
    u8 record37_line_inc_offsetLE[2];
    u8 record38_line_inc_opcode;
    u8 record38_line_inc_offsetLE[2];
    u8 record38_line_inc_deltaLE;
    u8 record39_patch_opcode;
    u8 record39_patch_relocationKind;
    u8 record39_patch_offsetLE[2];
    u8 record39_patch_expression[9];
    u8 record40_patch_opcode;
    u8 record40_patch_relocationKind;
    u8 record40_patch_offsetLE[2];
    u8 record40_patch_expression[9];
    u8 record41_patch_opcode;
    u8 record41_patch_relocationKind;
    u8 record41_patch_offsetLE[2];
    u8 record41_patch_expression[9];
    u8 record42_patch_opcode;
    u8 record42_patch_relocationKind;
    u8 record42_patch_offsetLE[2];
    u8 record42_patch_expression[9];
    u8 record43_patch_opcode;
    u8 record43_patch_relocationKind;
    u8 record43_patch_offsetLE[2];
    u8 record43_patch_expression[9];
    u8 record44_patch_opcode;
    u8 record44_patch_relocationKind;
    u8 record44_patch_offsetLE[2];
    u8 record44_patch_expression[3];
    u8 record45_line_inc_opcode;
    u8 record45_line_inc_offsetLE[2];
    u8 record45_line_inc_deltaLE;
    u8 record46_line_inc_opcode;
    u8 record46_line_inc_offsetLE[2];
    u8 record47_patch_opcode;
    u8 record47_patch_relocationKind;
    u8 record47_patch_offsetLE[2];
    u8 record47_patch_expression[9];
    u8 record48_patch_opcode;
    u8 record48_patch_relocationKind;
    u8 record48_patch_offsetLE[2];
    u8 record48_patch_expression[9];
    u8 record49_line_inc_opcode;
    u8 record49_line_inc_offsetLE[2];
    u8 record49_line_inc_deltaLE;
    u8 record50_patch_opcode;
    u8 record50_patch_relocationKind;
    u8 record50_patch_offsetLE[2];
    u8 record50_patch_expression[9];
    u8 record51_patch_opcode;
    u8 record51_patch_relocationKind;
    u8 record51_patch_offsetLE[2];
    u8 record51_patch_expression[9];
    u8 record52_line_inc_opcode;
    u8 record52_line_inc_offsetLE[2];
    u8 record52_line_inc_deltaLE;
    u8 record53_patch_opcode;
    u8 record53_patch_relocationKind;
    u8 record53_patch_offsetLE[2];
    u8 record53_patch_expression[9];
    u8 record54_line_inc_opcode;
    u8 record54_line_inc_offsetLE[2];
    u8 record54_line_inc_deltaLE;
    u8 record55_line_inc_opcode;
    u8 record55_line_inc_offsetLE[2];
    u8 record55_line_inc_deltaLE;
    u8 record56_patch_opcode;
    u8 record56_patch_relocationKind;
    u8 record56_patch_offsetLE[2];
    u8 record56_patch_expression[9];
    u8 record57_line_inc_opcode;
    u8 record57_line_inc_offsetLE[2];
    u8 record57_line_inc_deltaLE;
    u8 record58_patch_opcode;
    u8 record58_patch_relocationKind;
    u8 record58_patch_offsetLE[2];
    u8 record58_patch_expression[9];
    u8 record59_patch_opcode;
    u8 record59_patch_relocationKind;
    u8 record59_patch_offsetLE[2];
    u8 record59_patch_expression[9];
    u8 record60_line_inc_opcode;
    u8 record60_line_inc_offsetLE[2];
    u8 record61_patch_opcode;
    u8 record61_patch_relocationKind;
    u8 record61_patch_offsetLE[2];
    u8 record61_patch_expression[3];
    u8 record62_patch_opcode;
    u8 record62_patch_relocationKind;
    u8 record62_patch_offsetLE[2];
    u8 record62_patch_expression[3];
    u8 record63_line_inc_opcode;
    u8 record63_line_inc_offsetLE[2];
    u8 record63_line_inc_deltaLE;
    u8 record64_patch_opcode;
    u8 record64_patch_relocationKind;
    u8 record64_patch_offsetLE[2];
    u8 record64_patch_expression[3];
    u8 record65_line_inc_opcode;
    u8 record65_line_inc_offsetLE[2];
    u8 record65_line_inc_deltaLE;
    u8 record66_line_inc_opcode;
    u8 record66_line_inc_offsetLE[2];
    u8 record66_line_inc_deltaLE;
    u8 record67_patch_opcode;
    u8 record67_patch_relocationKind;
    u8 record67_patch_offsetLE[2];
    u8 record67_patch_expression[9];
    u8 record68_patch_opcode;
    u8 record68_patch_relocationKind;
    u8 record68_patch_offsetLE[2];
    u8 record68_patch_expression[9];
    u8 record69_line_inc_opcode;
    u8 record69_line_inc_offsetLE[2];
    u8 record70_patch_opcode;
    u8 record70_patch_relocationKind;
    u8 record70_patch_offsetLE[2];
    u8 record70_patch_expression[9];
    u8 record71_line_inc_opcode;
    u8 record71_line_inc_offsetLE[2];
    u8 record71_line_inc_deltaLE;
    u8 record72_line_inc_opcode;
    u8 record72_line_inc_offsetLE[2];
    u8 record72_line_inc_deltaLE;
    u8 record73_patch_opcode;
    u8 record73_patch_relocationKind;
    u8 record73_patch_offsetLE[2];
    u8 record73_patch_expression[9];
    u8 record74_line_inc_opcode;
    u8 record74_line_inc_offsetLE[2];
    u8 record75_line_inc_opcode;
    u8 record75_line_inc_offsetLE[2];
    u8 record75_line_inc_deltaLE;
    u8 record76_switch_opcode;
    u8 record76_switch_offsetLE[2];
    u8 record77_code_opcode;
    u8 record77_code_payload[27];
    u8 record78_switch_opcode;
    u8 record78_switch_offsetLE[2];
    u8 recordContinuationTail[3];
} Ovldat10EncodedWordsBlock17AfterLayout;

/**
 * Linker records in the middle of block 17 of the tenth overlay data.
 * @behavior The overlay linker records are read as patches and switch offsets in this block.
 */
typedef struct Ovldat10EncodedWordsBlock17MidLayout {
    u8 record0_patch_opcode;
    u8 record0_patch_relocationKind;
    u8 record0_patch_offsetLE[2];
    u8 record0_patch_expression[9];
    u8 record1_patch_opcode;
    u8 record1_patch_relocationKind;
    u8 record1_patch_offsetLE[2];
    u8 record1_patch_expression[9];
    u8 record2_patch_opcode;
    u8 record2_patch_relocationKind;
    u8 record2_patch_offsetLE[2];
    u8 record2_patch_expression[9];
    u8 record3_patch_opcode;
    u8 record3_patch_relocationKind;
    u8 record3_patch_offsetLE[2];
    u8 record3_patch_expression[9];
    u8 record4_patch_opcode;
    u8 record4_patch_relocationKind;
    u8 record4_patch_offsetLE[2];
    u8 record4_patch_expression[9];
    u8 record5_switch_opcode;
    u8 record5_switch_offsetLE[2];
    u8 recordContinuationTail[3];
} Ovldat10EncodedWordsBlock17MidLayout;

/**
 * Linker records of block 14 of the tenth overlay data.
 * @behavior The overlay linker records are read as line increments and patches in this block.
 */
typedef struct Ovldat10EncodedWordsBlock14RestLayout {
    u8 record0_line_inc_opcode;
    u8 record0_line_inc_offsetLE[2];
    u8 record0_line_inc_deltaLE;
    u8 record1_patch_opcode;
    u8 record1_patch_relocationKind;
    u8 record1_patch_offsetLE[2];
    u8 record1_patch_expression[9];
    u8 record2_patch_opcode;
    u8 record2_patch_relocationKind;
    u8 record2_patch_offsetLE[2];
    u8 record2_patch_expression[9];
    u8 record3_line_inc_opcode;
    u8 record3_line_inc_offsetLE[2];
    u8 record4_line_inc_opcode;
    u8 record4_line_inc_offsetLE[2];
    u8 record4_line_inc_deltaLE;
    u8 record5_patch_opcode;
    u8 record5_patch_relocationKind;
    u8 record5_patch_offsetLE[2];
    u8 record5_patch_expression[3];
    u8 record6_line_inc_opcode;
    u8 record6_line_inc_offsetLE[2];
    u8 record6_line_inc_deltaLE;
    u8 record7_line_inc_opcode;
    u8 record7_line_inc_offsetLE[2];
    u8 record7_line_inc_deltaLE;
    u8 record8_line_inc_opcode;
    u8 record8_line_inc_offsetLE[2];
    u8 record8_line_inc_deltaLE;
    u8 record9_patch_opcode;
    u8 record9_patch_relocationKind;
    u8 record9_patch_offsetLE[2];
    u8 record9_patch_expression[9];
    u8 record10_line_inc_opcode;
    u8 record10_line_inc_offsetLE[2];
    u8 record10_line_inc_deltaLE;
    u8 record11_line_inc_opcode;
    u8 record11_line_inc_offsetLE[2];
    u8 record12_line_inc_opcode;
    u8 record12_line_inc_offsetLE[2];
    u8 record12_line_inc_deltaLE;
    u8 record13_line_inc_opcode;
    u8 record13_line_inc_offsetLE[2];
    u8 record13_line_inc_deltaLE;
    u8 record14_line_inc_opcode;
    u8 record14_line_inc_offsetLE[2];
    u8 record14_line_inc_deltaLE;
    u8 record15_line_inc_opcode;
    u8 record15_line_inc_offsetLE[2];
    u8 record16_line_inc_opcode;
    u8 record16_line_inc_offsetLE[2];
    u8 record16_line_inc_deltaLE;
    u8 record17_patch_opcode;
    u8 record17_patch_relocationKind;
    u8 record17_patch_offsetLE[2];
    u8 record17_patch_expression[9];
    u8 record18_patch_opcode;
    u8 record18_patch_relocationKind;
    u8 record18_patch_offsetLE[2];
    u8 record18_patch_expression[9];
    u8 record19_patch_opcode;
    u8 record19_patch_relocationKind;
    u8 record19_patch_offsetLE[2];
    u8 record19_patch_expression[9];
    u8 record20_patch_opcode;
    u8 record20_patch_relocationKind;
    u8 record20_patch_offsetLE[2];
    u8 record20_patch_expression[9];
    u8 record21_patch_opcode;
    u8 record21_patch_relocationKind;
    u8 record21_patch_offsetLE[2];
    u8 record21_patch_expression[9];
    u8 record22_patch_opcode;
    u8 record22_patch_relocationKind;
    u8 record22_patch_offsetLE[2];
    u8 record22_patch_expression[3];
    u8 record23_line_inc_opcode;
    u8 record23_line_inc_offsetLE[2];
    u8 record23_line_inc_deltaLE;
    u8 record24_line_inc_opcode;
    u8 record24_line_inc_offsetLE[2];
    u8 record25_patch_opcode;
    u8 record25_patch_relocationKind;
    u8 record25_patch_offsetLE[2];
    u8 record25_patch_expression[9];
    u8 record26_patch_opcode;
    u8 record26_patch_relocationKind;
    u8 record26_patch_offsetLE[2];
    u8 record26_patch_expression[9];
    u8 record27_patch_opcode;
    u8 record27_patch_relocationKind;
    u8 record27_patch_offsetLE[2];
    u8 record27_patch_expression[3];
    u8 record28_patch_opcode;
    u8 record28_patch_relocationKind;
    u8 record28_patch_offsetLE[2];
    u8 record28_patch_expression[3];
    u8 record29_patch_opcode;
    u8 record29_patch_relocationKind;
    u8 record29_patch_offsetLE[2];
    u8 record29_patch_expression[3];
    u8 record30_line_inc_opcode;
    u8 record30_line_inc_offsetLE[2];
    u8 record30_line_inc_deltaLE;
    u8 record31_patch_opcode;
    u8 record31_patch_relocationKind;
    u8 record31_patch_offsetLE[2];
    u8 record31_patch_expression[3];
    u8 record32_line_inc_opcode;
    u8 record32_line_inc_offsetLE[2];
    u8 record33_line_inc_opcode;
    u8 record33_line_inc_offsetLE[2];
    u8 record33_line_inc_deltaLE;
    u8 record34_line_inc_opcode;
    u8 record34_line_inc_offsetLE[2];
    u8 record34_line_inc_deltaLE;
    u8 record35_patch_opcode;
    u8 record35_patch_relocationKind;
    u8 record35_patch_offsetLE[2];
    u8 record35_patch_expression[9];
    u8 record36_line_inc_opcode;
    u8 record36_line_inc_offsetLE[2];
    u8 record36_line_inc_deltaLE;
    u8 record37_patch_opcode;
    u8 record37_patch_relocationKind;
    u8 record37_patch_offsetLE[2];
    u8 record37_patch_expression[9];
    u8 record38_line_inc_opcode;
    u8 record38_line_inc_offsetLE[2];
    u8 record39_line_inc_opcode;
    u8 record39_line_inc_offsetLE[2];
    u8 record39_line_inc_deltaLE;
    u8 record40_line_inc_opcode;
    u8 record40_line_inc_offsetLE[2];
    u8 record40_line_inc_deltaLE;
    u8 record41_line_inc_opcode;
    u8 record41_line_inc_offsetLE[2];
    u8 record41_line_inc_deltaLE;
    u8 record42_line_inc_opcode;
    u8 record42_line_inc_offsetLE[2];
    u8 record42_line_inc_deltaLE;
    u8 record43_line_inc_opcode;
    u8 record43_line_inc_offsetLE[2];
    u8 record43_line_inc_deltaLE;
    u8 record44_patch_opcode;
    u8 record44_patch_relocationKind;
    u8 record44_patch_offsetLE[2];
    u8 record44_patch_expression[3];
    u8 record45_line_inc_opcode;
    u8 record45_line_inc_offsetLE[2];
    u8 record45_line_inc_deltaLE;
    u8 record46_line_inc_opcode;
    u8 record46_line_inc_offsetLE[2];
    u8 record46_line_inc_deltaLE;
    u8 record47_patch_opcode;
    u8 record47_patch_relocationKind;
    u8 record47_patch_offsetLE[2];
    u8 record47_patch_expression[9];
    u8 record48_line_inc_opcode;
    u8 record48_line_inc_offsetLE[2];
    u8 record48_line_inc_deltaLE;
    u8 record49_patch_opcode;
    u8 record49_patch_relocationKind;
    u8 record49_patch_offsetLE[2];
    u8 record49_patch_expression[9];
    u8 record50_line_inc_opcode;
    u8 record50_line_inc_offsetLE[2];
    u8 record50_line_inc_deltaLE;
    u8 record51_patch_opcode;
    u8 record51_patch_relocationKind;
    u8 record51_patch_offsetLE[2];
    u8 record51_patch_expression[9];
    u8 record52_patch_opcode;
    u8 record52_patch_relocationKind;
    u8 record52_patch_offsetLE[2];
    u8 record52_patch_expression[9];
    u8 record53_line_inc_opcode;
    u8 record53_line_inc_offsetLE[2];
    u8 record53_line_inc_deltaLE;
    u8 record54_patch_opcode;
    u8 record54_patch_relocationKind;
    u8 record54_patch_offsetLE[2];
    u8 record54_patch_expression[9];
    u8 record55_line_inc_opcode;
    u8 record55_line_inc_offsetLE[2];
    u8 record56_line_set_opcode;
    u8 record56_line_set_offsetLE[2];
    u8 record56_line_set_lineLE[4];
    u8 record57_patch_opcode;
    u8 record57_patch_relocationKind;
    u8 record57_patch_offsetLE[2];
    u8 record57_patch_expression[9];
    u8 record58_line_inc_opcode;
    u8 record58_line_inc_offsetLE[2];
    u8 record58_line_inc_deltaLE;
    u8 record59_patch_opcode;
    u8 record59_patch_relocationKind;
    u8 record59_patch_offsetLE[2];
    u8 record59_patch_expression[9];
    u8 record60_patch_opcode;
    u8 record60_patch_relocationKind;
    u8 record60_patch_offsetLE[2];
    u8 record60_patch_expression[9];
    u8 record61_patch_opcode;
    u8 record61_patch_relocationKind;
    u8 record61_patch_offsetLE[2];
    u8 record61_patch_expression[3];
    u8 record62_patch_opcode;
    u8 record62_patch_relocationKind;
    u8 record62_patch_offsetLE[2];
    u8 record62_patch_expression[3];
    u8 record63_patch_opcode;
    u8 record63_patch_relocationKind;
    u8 record63_patch_offsetLE[2];
    u8 record63_patch_expression[3];
    u8 record64_line_inc_opcode;
    u8 record64_line_inc_offsetLE[2];
    u8 record64_line_inc_deltaLE;
    u8 record65_patch_opcode;
    u8 record65_patch_relocationKind;
    u8 record65_patch_offsetLE[2];
    u8 record65_patch_expression[9];
    u8 record66_patch_opcode;
    u8 record66_patch_relocationKind;
    u8 record66_patch_offsetLE[2];
    u8 record66_patch_expression[9];
    u8 record67_patch_opcode;
    u8 record67_patch_relocationKind;
    u8 record67_patch_offsetLE[2];
    u8 record67_patch_expression[3];
    u8 record68_patch_opcode;
    u8 record68_patch_relocationKind;
    u8 record68_patch_offsetLE[2];
    u8 record68_patch_expression[3];
    u8 record69_patch_opcode;
    u8 record69_patch_relocationKind;
    u8 record69_patch_offsetLE[2];
    u8 record69_patch_expression[3];
    u8 record70_line_inc_opcode;
    u8 record70_line_inc_offsetLE[2];
    u8 record70_line_inc_deltaLE;
    u8 record71_line_inc_opcode;
    u8 record71_line_inc_offsetLE[2];
    u8 record72_line_inc_opcode;
    u8 record72_line_inc_offsetLE[2];
    u8 record72_line_inc_deltaLE;
    u8 record73_line_inc_opcode;
    u8 record73_line_inc_offsetLE[2];
    u8 record73_line_inc_deltaLE;
    u8 record74_patch_opcode;
    u8 record74_patch_relocationKind;
    u8 record74_patch_offsetLE[2];
    u8 record74_patch_expression[9];
    u8 record75_patch_opcode;
    u8 record75_patch_relocationKind;
    u8 record75_patch_offsetLE[2];
    u8 record75_patch_expression[9];
    u8 record76_line_inc_opcode;
    u8 record76_line_inc_offsetLE[2];
    u8 record77_patch_opcode;
    u8 record77_patch_relocationKind;
    u8 record77_patch_offsetLE[2];
    u8 record77_patch_expression[9];
    u8 record78_patch_opcode;
    u8 record78_patch_relocationKind;
    u8 record78_patch_offsetLE[2];
    u8 record78_patch_expression[9];
    u8 record79_line_inc_opcode;
    u8 record79_line_inc_offsetLE[2];
    u8 record80_patch_opcode;
    u8 record80_patch_relocationKind;
    u8 record80_patch_offsetLE[2];
    u8 record80_patch_expression[9];
    u8 record81_line_inc_opcode;
    u8 record81_line_inc_offsetLE[2];
    u8 record81_line_inc_deltaLE;
    u8 record82_patch_opcode;
    u8 record82_patch_relocationKind;
    u8 record82_patch_offsetLE[2];
    u8 record82_patch_expression[9];
    u8 record83_line_inc_opcode;
    u8 record83_line_inc_offsetLE[2];
    u8 record84_line_inc_opcode;
    u8 record84_line_inc_offsetLE[2];
    u8 record84_line_inc_deltaLE;
    u8 record85_line_inc_opcode;
    u8 record85_line_inc_offsetLE[2];
    u8 record85_line_inc_deltaLE;
    u8 record86_line_inc_opcode;
    u8 record86_line_inc_offsetLE[2];
    u8 record86_line_inc_deltaLE;
    u8 record87_line_inc_opcode;
    u8 record87_line_inc_offsetLE[2];
    u8 record88_line_inc_opcode;
    u8 record88_line_inc_offsetLE[2];
    u8 record88_line_inc_deltaLE;
    u8 record89_patch_opcode;
    u8 record89_patch_relocationKind;
    u8 record89_patch_offsetLE[2];
    u8 record89_patch_expression[9];
    u8 record90_patch_opcode;
    u8 record90_patch_relocationKind;
    u8 record90_patch_offsetLE[2];
    u8 record90_patch_expression[9];
    u8 record91_patch_opcode;
    u8 record91_patch_relocationKind;
    u8 record91_patch_offsetLE[2];
    u8 record91_patch_expression[9];
    u8 record92_patch_opcode;
    u8 record92_patch_relocationKind;
    u8 record92_patch_offsetLE[2];
    u8 record92_patch_expression[9];
    u8 record93_patch_opcode;
    u8 record93_patch_relocationKind;
    u8 record93_patch_offsetLE[2];
    u8 record93_patch_expression[9];
    u8 record94_patch_opcode;
    u8 record94_patch_relocationKind;
    u8 record94_patch_offsetLE[2];
    u8 record94_patch_expression[3];
    u8 record95_line_inc_opcode;
    u8 record95_line_inc_offsetLE[2];
    u8 record95_line_inc_deltaLE;
    u8 record96_line_inc_opcode;
    u8 record96_line_inc_offsetLE[2];
    u8 record96_line_inc_deltaLE;
    u8 record97_patch_opcode;
    u8 record97_patch_relocationKind;
    u8 record97_patch_offsetLE[2];
    u8 record97_patch_expression[9];
    u8 record98_line_inc_opcode;
    u8 record98_line_inc_offsetLE[2];
    u8 record99_patch_opcode;
    u8 record99_patch_relocationKind;
    u8 record99_patch_offsetLE[2];
    u8 record99_patch_expression[9];
    u8 record100_patch_opcode;
    u8 record100_patch_relocationKind;
    u8 record100_patch_offsetLE[2];
    u8 record100_patch_expression[9];
    u8 record101_line_inc_opcode;
    u8 record101_line_inc_offsetLE[2];
    u8 record102_patch_opcode;
    u8 record102_patch_relocationKind;
    u8 record102_patch_offsetLE[2];
    u8 record102_patch_expression[3];
    u8 record103_line_inc_opcode;
    u8 record103_line_inc_offsetLE[2];
    u8 record104_line_inc_opcode;
    u8 record104_line_inc_offsetLE[2];
    u8 record104_line_inc_deltaLE;
    u8 record105_line_inc_opcode;
    u8 record105_line_inc_offsetLE[2];
    u8 record105_line_inc_deltaLE;
    u8 record106_patch_opcode;
    u8 record106_patch_relocationKind;
    u8 record106_patch_offsetLE[2];
    u8 record106_patch_expression[3];
    u8 record107_line_inc_opcode;
    u8 record107_line_inc_offsetLE[2];
    u8 record107_line_inc_deltaLE;
    u8 record108_line_inc_opcode;
    u8 record108_line_inc_offsetLE[2];
    u8 record108_line_inc_deltaLE;
    u8 record109_patch_opcode;
    u8 record109_patch_relocationKind;
    u8 record109_patch_offsetLE[2];
    u8 record109_patch_expression[9];
    u8 record110_line_inc_opcode;
    u8 record110_line_inc_offsetLE[2];
    u8 record111_line_inc_opcode;
    u8 record111_line_inc_offsetLE[2];
    u8 record112_patch_opcode;
    u8 record112_patch_relocationKind;
    u8 record112_patch_offsetLE[2];
    u8 record112_patch_expression[9];
    u8 record113_line_inc_opcode;
    u8 record113_line_inc_offsetLE[2];
    u8 record113_line_inc_deltaLE;
    u8 record114_patch_opcode;
    u8 record114_patch_relocationKind;
    u8 record114_patch_offsetLE[2];
    u8 record114_patch_expression[3];
    u8 record115_line_inc_opcode;
    u8 record115_line_inc_offsetLE[2];
    u8 record115_line_inc_deltaLE;
    u8 record116_patch_opcode;
    u8 record116_patch_relocationKind;
    u8 record116_patch_offsetLE[2];
    u8 record116_patch_expression[9];
    u8 record117_line_inc_opcode;
    u8 record117_line_inc_offsetLE[2];
    u8 record117_line_inc_deltaLE;
    u8 record118_patch_opcode;
    u8 record118_patch_relocationKind;
    u8 record118_patch_offsetLE[2];
    u8 record118_patch_expression[3];
    u8 record119_line_inc_opcode;
    u8 record119_line_inc_offsetLE[2];
    u8 record119_line_inc_deltaLE;
    u8 record120_line_inc_opcode;
    u8 record120_line_inc_offsetLE[2];
    u8 record120_line_inc_deltaLE;
    u8 record121_patch_opcode;
    u8 record121_patch_relocationKind;
    u8 record121_patch_offsetLE[2];
    u8 record121_patch_expression[9];
    u8 record122_patch_opcode;
    u8 record122_patch_relocationKind;
    u8 record122_patch_offsetLE[2];
    u8 record122_patch_expression[9];
    u8 record123_line_inc_opcode;
    u8 record123_line_inc_offsetLE[2];
    u8 record124_patch_opcode;
    u8 record124_patch_relocationKind;
    u8 record124_patch_offsetLE[2];
    u8 record124_patch_expression[9];
    u8 recordContinuationTail[7];
} Ovldat10EncodedWordsBlock14RestLayout;

/**
 * Linker records of block 3 of the tenth overlay data.
 * @behavior The overlay linker records are read as line increments in this block.
 */
typedef struct Ovldat10EncodedWordsBlock3Layout {
    u8 recordContinuation[11];
    u8 record0_line_inc_opcode;
    u8 record0_line_inc_offsetLE[2];
    u8 record1_line_inc_opcode;
    u8 record1_line_inc_offsetLE[2];
    u8 record1_line_inc_deltaLE;
    u8 record2_line_inc_opcode;
    u8 record2_line_inc_offsetLE[2];
    u8 record2_line_inc_deltaLE;
    u8 record3_line_inc_opcode;
    u8 record3_line_inc_offsetLE[2];
    u8 record3_line_inc_deltaLE;
    u8 recordContinuationTail[2];
} Ovldat10EncodedWordsBlock3Layout;

/**
 * Linker records of block 4 of the tenth overlay data.
 * @behavior The overlay linker records are read as line increments in this block.
 */
typedef struct Ovldat10EncodedWordsBlock4Layout {
    u8 recordContinuation;
    u8 record0_line_inc_opcode;
    u8 record0_line_inc_offsetLE[2];
    u8 record1_patch_opcode;
    u8 record1_patch_relocationKind;
    u8 record1_patch_offsetLE[2];
    u8 record1_patch_expression[9];
    u8 record2_line_inc_opcode;
    u8 record2_line_inc_offsetLE[2];
    u8 record2_line_inc_deltaLE;
    u8 recordContinuationTail[7];
} Ovldat10EncodedWordsBlock4Layout;

/**
 * Linker records of block 8 of the tenth overlay data.
 * @behavior The overlay linker records are read as patches in this block.
 */
typedef struct Ovldat10EncodedWordsBlock8Layout {
    u8 recordContinuation[6];
    u8 record0_patch_opcode;
    u8 record0_patch_relocationKind;
    u8 record0_patch_offsetLE[2];
    u8 record0_patch_expression[9];
    u8 record1_patch_opcode;
    u8 record1_patch_relocationKind;
    u8 record1_patch_offsetLE[2];
    u8 record1_patch_expression[9];
    u8 recordContinuationTail[4];
} Ovldat10EncodedWordsBlock8Layout;

/**
 * Linker records of block 17 of the tenth overlay data.
 * @behavior The overlay linker records are read as patches in this block.
 */
typedef struct Ovldat10EncodedWordsBlock17Layout {
    u8 recordContinuation[9];
    u8 record0_patch_opcode;
    u8 record0_patch_relocationKind;
    u8 record0_patch_offsetLE[2];
    u8 record0_patch_expression[9];
    u8 record1_patch_opcode;
    u8 record1_patch_relocationKind;
    u8 record1_patch_offsetLE[2];
    u8 record1_patch_expression[9];
    u8 record2_line_inc_opcode;
    u8 record2_line_inc_offsetLE[2];
    u8 record2_line_inc_deltaLE;
    u8 record3_line_set_opcode;
    u8 record3_line_set_offsetLE[2];
    u8 record3_line_set_lineLE[4];
    u8 record4_patch_opcode;
    u8 record4_patch_relocationKind;
    u8 record4_patch_offsetLE[2];
    u8 record4_patch_expression[9];
    u8 record5_line_inc_opcode;
    u8 record5_line_inc_offsetLE[2];
    u8 record5_line_inc_deltaLE;
    u8 record6_patch_opcode;
    u8 record6_patch_relocationKind;
    u8 record6_patch_offsetLE[2];
    u8 record6_patch_expression[9];
    u8 record7_line_inc_opcode;
    u8 record7_line_inc_offsetLE[2];
    u8 record8_line_inc_opcode;
    u8 record8_line_inc_offsetLE[2];
    u8 record8_line_inc_deltaLE;
    u8 record9_line_inc_opcode;
    u8 record9_line_inc_offsetLE[2];
    u8 record9_line_inc_deltaLE;
    u8 record10_line_inc_opcode;
    u8 record10_line_inc_offsetLE[2];
    u8 record10_line_inc_deltaLE;
    u8 record11_line_inc_opcode;
    u8 record11_line_inc_offsetLE[2];
    u8 record12_line_inc_opcode;
    u8 record12_line_inc_offsetLE[2];
    u8 record12_line_inc_deltaLE;
    u8 record13_line_inc_opcode;
    u8 record13_line_inc_offsetLE[2];
    u8 record14_patch_opcode;
    u8 record14_patch_relocationKind;
    u8 record14_patch_offsetLE[2];
    u8 record14_patch_expression[9];
    u8 record15_line_inc_opcode;
    u8 record15_line_inc_offsetLE[2];
    u8 record15_line_inc_deltaLE;
    u8 record16_patch_opcode;
    u8 record16_patch_relocationKind;
    u8 record16_patch_offsetLE[2];
    u8 record16_patch_expression[9];
    u8 record17_patch_opcode;
    u8 record17_patch_relocationKind;
    u8 record17_patch_offsetLE[2];
    u8 record17_patch_expression[9];
    u8 record18_patch_opcode;
    u8 record18_patch_relocationKind;
    u8 record18_patch_offsetLE[2];
    u8 record18_patch_expression[9];
    u8 record19_patch_opcode;
    u8 record19_patch_relocationKind;
    u8 record19_patch_offsetLE[2];
    u8 record19_patch_expression[9];
    u8 record20_line_inc_opcode;
    u8 record20_line_inc_offsetLE[2];
    u8 record20_line_inc_deltaLE;
    u8 record21_line_set_opcode;
    u8 record21_line_set_offsetLE[2];
    u8 record21_line_set_lineLE[4];
    u8 record22_patch_opcode;
    u8 record22_patch_relocationKind;
    u8 record22_patch_offsetLE[2];
    u8 record22_patch_expression[9];
    u8 record23_line_inc_opcode;
    u8 record23_line_inc_offsetLE[2];
    u8 record23_line_inc_deltaLE;
    u8 record24_patch_opcode;
    u8 record24_patch_relocationKind;
    u8 record24_patch_offsetLE[2];
    u8 record24_patch_expression[9];
    u8 record25_line_inc_opcode;
    u8 record25_line_inc_offsetLE[2];
    u8 record26_line_inc_opcode;
    u8 record26_line_inc_offsetLE[2];
    u8 record26_line_inc_deltaLE;
    u8 record27_line_inc_opcode;
    u8 record27_line_inc_offsetLE[2];
    u8 record27_line_inc_deltaLE;
    u8 record28_line_inc_opcode;
    u8 record28_line_inc_offsetLE[2];
    u8 record28_line_inc_deltaLE;
    u8 record29_line_inc_opcode;
    u8 record29_line_inc_offsetLE[2];
    u8 record30_line_inc_opcode;
    u8 record30_line_inc_offsetLE[2];
    u8 record30_line_inc_deltaLE;
    u8 record31_line_inc_opcode;
    u8 record31_line_inc_offsetLE[2];
    u8 record32_patch_opcode;
    u8 record32_patch_relocationKind;
    u8 record32_patch_offsetLE[2];
    u8 record32_patch_expression[9];
    u8 record33_line_inc_opcode;
    u8 record33_line_inc_offsetLE[2];
    u8 record33_line_inc_deltaLE;
    u8 record34_patch_opcode;
    u8 record34_patch_relocationKind;
    u8 record34_patch_offsetLE[2];
    u8 record34_patch_expression[9];
    u8 record35_patch_opcode;
    u8 record35_patch_relocationKind;
    u8 record35_patch_offsetLE[2];
    u8 record35_patch_expression[9];
    u8 record36_line_inc_opcode;
    u8 record36_line_inc_offsetLE[2];
    u8 record36_line_inc_deltaLE;
    u8 record37_line_set_opcode;
    u8 record37_line_set_offsetLE[2];
    u8 record37_line_set_lineLE[4];
    u8 record38_patch_opcode;
    u8 record38_patch_relocationKind;
    u8 record38_patch_offsetLE[2];
    u8 record38_patch_expression[9];
    u8 record39_line_inc_opcode;
    u8 record39_line_inc_offsetLE[2];
    u8 record39_line_inc_deltaLE;
    u8 record40_patch_opcode;
    u8 record40_patch_relocationKind;
    u8 record40_patch_offsetLE[2];
    u8 record40_patch_expression[9];
    u8 record41_line_inc_opcode;
    u8 record41_line_inc_offsetLE[2];
    u8 record42_line_inc_opcode;
    u8 record42_line_inc_offsetLE[2];
    u8 record42_line_inc_deltaLE;
    u8 record43_line_inc_opcode;
    u8 record43_line_inc_offsetLE[2];
    u8 record43_line_inc_deltaLE;
    u8 record44_line_inc_opcode;
    u8 record44_line_inc_offsetLE[2];
    u8 record44_line_inc_deltaLE;
    u8 record45_line_inc_opcode;
    u8 record45_line_inc_offsetLE[2];
    u8 record46_line_inc_opcode;
    u8 record46_line_inc_offsetLE[2];
    u8 record46_line_inc_deltaLE;
    u8 record47_patch_opcode;
    u8 record47_patch_relocationKind;
    u8 record47_patch_offsetLE[2];
    u8 record47_patch_expression[9];
    u8 record48_line_inc_opcode;
    u8 record48_line_inc_offsetLE[2];
    u8 record48_line_inc_deltaLE;
    u8 record49_patch_opcode;
    u8 record49_patch_relocationKind;
    u8 record49_patch_offsetLE[2];
    u8 record49_patch_expression[9];
    u8 record50_patch_opcode;
    u8 record50_patch_relocationKind;
    u8 record50_patch_offsetLE[2];
    u8 record50_patch_expression[9];
    u8 record51_patch_opcode;
    u8 record51_patch_relocationKind;
    u8 record51_patch_offsetLE[2];
    u8 record51_patch_expression[9];
    u8 record52_patch_opcode;
    u8 record52_patch_relocationKind;
    u8 record52_patch_offsetLE[2];
    u8 record52_patch_expression[9];
    u8 record53_patch_opcode;
    u8 record53_patch_relocationKind;
    u8 record53_patch_offsetLE[2];
    u8 record53_patch_expression[9];
    u8 record54_patch_opcode;
    u8 record54_patch_relocationKind;
    u8 record54_patch_offsetLE[2];
    u8 record54_patch_expression[9];
    u8 record55_line_inc_opcode;
    u8 record55_line_inc_offsetLE[2];
    u8 record55_line_inc_deltaLE;
    u8 record56_patch_opcode;
    u8 record56_patch_relocationKind;
    u8 record56_patch_offsetLE[2];
    u8 record56_patch_expression[9];
    u8 record57_line_set_opcode;
    u8 record57_line_set_offsetLE[2];
    u8 record57_line_set_lineLE[4];
    u8 record58_patch_opcode;
    u8 record58_patch_relocationKind;
    u8 record58_patch_offsetLE[2];
    u8 record58_patch_expression[9];
    u8 record59_line_inc_opcode;
    u8 record59_line_inc_offsetLE[2];
    u8 record59_line_inc_deltaLE;
    u8 record60_patch_opcode;
    u8 record60_patch_relocationKind;
    u8 record60_patch_offsetLE[2];
    u8 record60_patch_expression[9];
    u8 record61_line_inc_opcode;
    u8 record61_line_inc_offsetLE[2];
    u8 record61_line_inc_deltaLE;
    u8 record62_patch_opcode;
    u8 record62_patch_relocationKind;
    u8 record62_patch_offsetLE[2];
    u8 record62_patch_expression[9];
    u8 record63_patch_opcode;
    u8 record63_patch_relocationKind;
    u8 record63_patch_offsetLE[2];
    u8 record63_patch_expression[9];
    u8 record64_line_inc_opcode;
    u8 record64_line_inc_offsetLE[2];
    u8 record65_patch_opcode;
    u8 record65_patch_relocationKind;
    u8 record65_patch_offsetLE[2];
    u8 record65_patch_expression[9];
    u8 record66_line_set_opcode;
    u8 record66_line_set_offsetLE[2];
    u8 record66_line_set_lineLE[4];
    u8 record67_patch_opcode;
    u8 record67_patch_relocationKind;
    u8 record67_patch_offsetLE[2];
    u8 record67_patch_expression[9];
    u8 record68_line_inc_opcode;
    u8 record68_line_inc_offsetLE[2];
    u8 record68_line_inc_deltaLE;
    u8 record69_patch_opcode;
    u8 record69_patch_relocationKind;
    u8 record69_patch_offsetLE[2];
    u8 record69_patch_expression[9];
    u8 record70_line_inc_opcode;
    u8 record70_line_inc_offsetLE[2];
    u8 record71_line_inc_opcode;
    u8 record71_line_inc_offsetLE[2];
    u8 record71_line_inc_deltaLE;
    u8 record72_line_inc_opcode;
    u8 record72_line_inc_offsetLE[2];
    u8 record72_line_inc_deltaLE;
    u8 record73_line_inc_opcode;
    u8 record73_line_inc_offsetLE[2];
    u8 record73_line_inc_deltaLE;
    u8 record74_line_inc_opcode;
    u8 record74_line_inc_offsetLE[2];
    u8 record75_line_inc_opcode;
    u8 record75_line_inc_offsetLE[2];
    u8 record75_line_inc_deltaLE;
    u8 record76_line_inc_opcode;
    u8 record76_line_inc_offsetLE[2];
    u8 record76_line_inc_deltaLE;
    u8 record77_patch_opcode;
    u8 record77_patch_relocationKind;
    u8 record77_patch_offsetLE[2];
    u8 record77_patch_expression[9];
    u8 record78_patch_opcode;
    u8 record78_patch_relocationKind;
    u8 record78_patch_offsetLE[2];
    u8 record78_patch_expression[9];
    u8 record79_patch_opcode;
    u8 record79_patch_relocationKind;
    u8 record79_patch_offsetLE[2];
    u8 record79_patch_expression[3];
    u8 record80_patch_opcode;
    u8 record80_patch_relocationKind;
    u8 record80_patch_offsetLE[2];
    u8 record80_patch_expression[3];
    u8 record81_patch_opcode;
    u8 record81_patch_relocationKind;
    u8 record81_patch_offsetLE[2];
    u8 record81_patch_expression[3];
    u8 record82_line_inc_opcode;
    u8 record82_line_inc_offsetLE[2];
    u8 record82_line_inc_deltaLE;
    u8 record83_patch_opcode;
    u8 record83_patch_relocationKind;
    u8 record83_patch_offsetLE[2];
    u8 record83_patch_expression[9];
    u8 record84_line_inc_opcode;
    u8 record84_line_inc_offsetLE[2];
    u8 record84_line_inc_deltaLE;
    u8 record85_patch_opcode;
    u8 record85_patch_relocationKind;
    u8 record85_patch_offsetLE[2];
    u8 record85_patch_expression[3];
    u8 record86_patch_opcode;
    u8 record86_patch_relocationKind;
    u8 record86_patch_offsetLE[2];
    u8 record86_patch_expression[3];
    u8 record87_patch_opcode;
    u8 record87_patch_relocationKind;
    u8 record87_patch_offsetLE[2];
    u8 record87_patch_expression[3];
    u8 record88_line_inc_opcode;
    u8 record88_line_inc_offsetLE[2];
    u8 record89_line_set_opcode;
    u8 record89_line_set_offsetLE[2];
    u8 record89_line_set_lineLE[4];
    u8 record90_patch_opcode;
    u8 record90_patch_relocationKind;
    u8 record90_patch_offsetLE[2];
    u8 record90_patch_expression[9];
    u8 record91_line_inc_opcode;
    u8 record91_line_inc_offsetLE[2];
    u8 record91_line_inc_deltaLE;
    u8 record92_patch_opcode;
    u8 record92_patch_relocationKind;
    u8 record92_patch_offsetLE[2];
    u8 record92_patch_expression[9];
    u8 record93_line_inc_opcode;
    u8 record93_line_inc_offsetLE[2];
    u8 record93_line_inc_deltaLE;
    u8 record94_patch_opcode;
    u8 record94_patch_relocationKind;
    u8 record94_patch_offsetLE[2];
    u8 record94_patch_expression[9];
    u8 record95_patch_opcode;
    u8 record95_patch_relocationKind;
    u8 record95_patch_offsetLE[2];
    u8 record95_patch_expression[9];
    u8 record96_line_inc_opcode;
    u8 record96_line_inc_offsetLE[2];
    u8 record96_line_inc_deltaLE;
    u8 record97_line_inc_opcode;
    u8 record97_line_inc_offsetLE[2];
    u8 record97_line_inc_deltaLE;
    u8 record98_patch_opcode;
    u8 record98_patch_relocationKind;
    u8 record98_patch_offsetLE[2];
    u8 record98_patch_expression[3];
    u8 record99_patch_opcode;
    u8 record99_patch_relocationKind;
    u8 record99_patch_offsetLE[2];
    u8 record99_patch_expression[3];
    u8 record100_patch_opcode;
    u8 record100_patch_relocationKind;
    u8 record100_patch_offsetLE[2];
    u8 record100_patch_expression[9];
    u8 record101_patch_opcode;
    u8 record101_patch_relocationKind;
    u8 record101_patch_offsetLE[2];
    u8 record101_patch_expression[9];
    u8 record102_patch_opcode;
    u8 record102_patch_relocationKind;
    u8 record102_patch_offsetLE[2];
    u8 record102_patch_expression[3];
    u8 record103_line_inc_opcode;
    u8 record103_line_inc_offsetLE[2];
    u8 record103_line_inc_deltaLE;
    u8 record104_line_set_opcode;
    u8 record104_line_set_offsetLE[2];
    u8 record104_line_set_lineLE[4];
    u8 record105_patch_opcode;
    u8 record105_patch_relocationKind;
    u8 record105_patch_offsetLE[2];
    u8 record105_patch_expression[9];
    u8 record106_line_inc_opcode;
    u8 record106_line_inc_offsetLE[2];
    u8 record106_line_inc_deltaLE;
    u8 record107_patch_opcode;
    u8 record107_patch_relocationKind;
    u8 record107_patch_offsetLE[2];
    u8 record107_patch_expression[9];
    u8 record108_line_inc_opcode;
    u8 record108_line_inc_offsetLE[2];
    u8 record108_line_inc_deltaLE;
    u8 record109_patch_opcode;
    u8 record109_patch_relocationKind;
    u8 record109_patch_offsetLE[2];
    u8 record109_patch_expression[9];
    u8 record110_patch_opcode;
    u8 record110_patch_relocationKind;
    u8 record110_patch_offsetLE[2];
    u8 record110_patch_expression[9];
    u8 record111_line_inc_opcode;
    u8 record111_line_inc_offsetLE[2];
    u8 record111_line_inc_deltaLE;
    u8 record112_patch_opcode;
    u8 record112_patch_relocationKind;
    u8 record112_patch_offsetLE[2];
    u8 record112_patch_expression[9];
    u8 record113_line_inc_opcode;
    u8 record113_line_inc_offsetLE[2];
    u8 record113_line_inc_deltaLE;
    u8 record114_patch_opcode;
    u8 record114_patch_relocationKind;
    u8 record114_patch_offsetLE[2];
    u8 record114_patch_expression[9];
    u8 record115_patch_opcode;
    u8 record115_patch_relocationKind;
    u8 record115_patch_offsetLE[2];
    u8 record115_patch_expression[9];
    u8 record116_line_inc_opcode;
    u8 record116_line_inc_offsetLE[2];
    u8 record116_line_inc_deltaLE;
    u8 record117_patch_opcode;
    u8 record117_patch_relocationKind;
    u8 record117_patch_offsetLE[2];
    u8 record117_patch_expression[3];
    u8 record118_patch_opcode;
    u8 record118_patch_relocationKind;
    u8 record118_patch_offsetLE[2];
    u8 record118_patch_expression[3];
    u8 record119_patch_opcode;
    u8 record119_patch_relocationKind;
    u8 record119_patch_offsetLE[2];
    u8 record119_patch_expression[9];
    u8 record120_patch_opcode;
    u8 record120_patch_relocationKind;
    u8 record120_patch_offsetLE[2];
    u8 record120_patch_expression[9];
    u8 record121_patch_opcode;
    u8 record121_patch_relocationKind;
    u8 record121_patch_offsetLE[2];
    u8 record121_patch_expression[3];
    u8 record122_line_inc_opcode;
    u8 record122_line_inc_offsetLE[2];
    u8 record123_patch_opcode;
    u8 record123_patch_relocationKind;
    u8 record123_patch_offsetLE[2];
    u8 record123_patch_expression[9];
    u8 record124_line_set_opcode;
    u8 record124_line_set_offsetLE[2];
    u8 record124_line_set_lineLE[4];
    u8 record125_patch_opcode;
    u8 record125_patch_relocationKind;
    u8 record125_patch_offsetLE[2];
    u8 record125_patch_expression[9];
    u8 record126_line_set_opcode;
    u8 record126_line_set_offsetLE[2];
    u8 record126_line_set_lineLE[4];
    u8 record127_patch_opcode;
    u8 record127_patch_relocationKind;
    u8 record127_patch_offsetLE[2];
    u8 record127_patch_expression[9];
    u8 record128_line_inc_opcode;
    u8 record128_line_inc_offsetLE[2];
    u8 record128_line_inc_deltaLE;
    u8 record129_line_inc_opcode;
    u8 record129_line_inc_offsetLE[2];
    u8 record129_line_inc_deltaLE;
    u8 record130_line_inc_opcode;
    u8 record130_line_inc_offsetLE[2];
    u8 record130_line_inc_deltaLE;
    u8 record131_line_inc_opcode;
    u8 record131_line_inc_offsetLE[2];
    u8 record131_line_inc_deltaLE;
    u8 record132_line_inc_opcode;
    u8 record132_line_inc_offsetLE[2];
    u8 record132_line_inc_deltaLE;
    u8 record133_patch_opcode;
    u8 record133_patch_relocationKind;
    u8 record133_patch_offsetLE[2];
    u8 record133_patch_expression[9];
    u8 record134_patch_opcode;
    u8 record134_patch_relocationKind;
    u8 record134_patch_offsetLE[2];
    u8 record134_patch_expression[9];
    u8 record135_patch_opcode;
    u8 record135_patch_relocationKind;
    u8 record135_patch_offsetLE[2];
    u8 record135_patch_expression[9];
    u8 record136_patch_opcode;
    u8 record136_patch_relocationKind;
    u8 record136_patch_offsetLE[2];
    u8 record136_patch_expression[9];
    u8 record137_patch_opcode;
    u8 record137_patch_relocationKind;
    u8 record137_patch_offsetLE[2];
    u8 record137_patch_expression[9];
    u8 record138_patch_opcode;
    u8 record138_patch_relocationKind;
    u8 record138_patch_offsetLE[2];
    u8 record138_patch_expression[3];
    u8 record139_line_inc_opcode;
    u8 record139_line_inc_offsetLE[2];
    u8 record139_line_inc_deltaLE;
    u8 record140_line_inc_opcode;
    u8 record140_line_inc_offsetLE[2];
    u8 record140_line_inc_deltaLE;
    u8 record141_line_inc_opcode;
    u8 record141_line_inc_offsetLE[2];
    u8 record141_line_inc_deltaLE;
    u8 record142_line_inc_opcode;
    u8 record142_line_inc_offsetLE[2];
    u8 record142_line_inc_deltaLE;
    u8 record143_line_inc_opcode;
    u8 record143_line_inc_offsetLE[2];
    u8 record143_line_inc_deltaLE;
    u8 record144_patch_opcode;
    u8 record144_patch_relocationKind;
    u8 record144_patch_offsetLE[2];
    u8 record144_patch_expression[3];
    u8 record145_line_inc_opcode;
    u8 record145_line_inc_offsetLE[2];
    u8 record146_patch_opcode;
    u8 record146_patch_relocationKind;
    u8 record146_patch_offsetLE[2];
    u8 record146_patch_expression[9];
    u8 record147_patch_opcode;
    u8 record147_patch_relocationKind;
    u8 record147_patch_offsetLE[2];
    u8 record147_patch_expression[9];
    u8 record148_line_inc_opcode;
    u8 record148_line_inc_offsetLE[2];
    u8 record149_patch_opcode;
    u8 record149_patch_relocationKind;
    u8 record149_patch_offsetLE[2];
    u8 record149_patch_expression[9];
    u8 record150_patch_opcode;
    u8 record150_patch_relocationKind;
    u8 record150_patch_offsetLE[2];
    u8 record150_patch_expression[9];
    u8 record151_line_inc_opcode;
    u8 record151_line_inc_offsetLE[2];
    u8 record151_line_inc_deltaLE;
    u8 record152_patch_opcode;
    u8 record152_patch_relocationKind;
    u8 record152_patch_offsetLE[2];
    u8 record152_patch_expression[9];
    u8 record153_patch_opcode;
    u8 record153_patch_relocationKind;
    u8 record153_patch_offsetLE[2];
    u8 record153_patch_expression[9];
    u8 record154_line_inc_opcode;
    u8 record154_line_inc_offsetLE[2];
    u8 record154_line_inc_deltaLE;
    u8 record155_line_inc_opcode;
    u8 record155_line_inc_offsetLE[2];
    u8 record155_line_inc_deltaLE;
    u8 record156_patch_opcode;
    u8 record156_patch_relocationKind;
    u8 record156_patch_offsetLE[2];
    u8 record156_patch_expression[9];
    u8 record157_patch_opcode;
    u8 record157_patch_relocationKind;
    u8 record157_patch_offsetLE[2];
    u8 record157_patch_expression[9];
    u8 record158_patch_opcode;
    u8 record158_patch_relocationKind;
    u8 record158_patch_offsetLE[2];
    u8 record158_patch_expression[9];
    u8 record159_patch_opcode;
    u8 record159_patch_relocationKind;
    u8 record159_patch_offsetLE[2];
    u8 record159_patch_expression[9];
    u8 record160_switch_opcode;
    u8 record160_switch_offsetLE[2];
    u8 recordContinuationTail[3];
} Ovldat10EncodedWordsBlock17Layout;

/**
 * Labels of the debug color and thickness menu.
 * @behavior The debug menu reads the title, color and thickness texts and their pointers from this record.
 */
typedef struct DebugColorThicknessLabels {
    unsigned int titleTextPointer;
    unsigned char redText[20];
    unsigned int redTextPointer;
    unsigned char greenText[20];
    unsigned int greenTextPointer;
    unsigned char blueText[20];
    unsigned int blueTextPointer;
    unsigned char thicknessText[20];
    unsigned int thicknessTextPointer;
} DebugColorThicknessLabels;
extern DebugColorThicknessLabels g_debugColorThicknessLabels;

#endif

#if defined(VERSION_US)
extern Ovldat2ConstantWordsLayout k_playerNavDirectionAndHandlerTable;
#endif
