#ifndef AI_SOURCE_H
#define AI_SOURCE_H
#include <Pr/abi.h>
#include "Common/audio_callbacks.h"
#include "Common/vector4f.h"
#include "Common/actor_definition.h"
#include "Common/aiprofile.h"
#include "Common/runtime_declarations.h"
#include "Common/argb_color.h"
#include "Pr/ultratypes.h"
#include "Pr/rcp.h"
#include "Pr/os_thread.h"
#include "Pr/os_message.h"
#include "Pr/os_exception.h"
#include "Pr/os_tlb.h"
#include "Pr/os_pi.h"
#include "Pr/os_vi.h"
#include "Pr/os_ai.h"
#include "Pr/os_time.h"
#include "Pr/os_cont.h"
#include "Pr/os_pfs.h"
#include "Pr/os_gbpak.h"
#include "Pr/os_voice.h"
#include "Pr/os_cache.h"
#include "Pr/os_debug.h"
#include "Pr/os_system.h"
#include "Pr/os_eeprom.h"
#include "Pr/os_flash.h"
#include "Pr/os_host.h"
#include "Pr/os_convert.h"
#include "Pr/os_rdp.h"
#include "Pr/os_motor.h"
#include "Pr/os_libc.h"
#include "Pr/region.h"
#include "Pr/rmon.h"
#include "Pr/sptask.h"
#include "Pr/mbi.h"
#include "Pr/libaudio.h"
#include "Pr/gu.h"
#include "Pr/ramrom.h"
#include "Pr/sp.h"
#include "Pr/ucode.h"
#include "Pr/ultraerror.h"
#include "Pr/ultralog.h"
#include "Common/multiplayeroptions.h"
#include "Common/loadout.h"
#include "Common/virtual_pager.h"
#include "Common/group.h"
#include "Common/object_instance_transform_and_render_views.h"
#include "Common/manager.h"
#include "Common/cartridgereadworker.h"
#include "Common/audio_voice_slots.h"
#include "Common/soundvoicepool.h"
#include "Common/lightdata.h"
#include "Common/geometry_blend_and_instance_views.h"
#include "Common/mtx.h"
#include "Common/packed_callback_symbols.h"
#include "Common/colorentry.h"
#include "Common/worldsortentry.h"
#include "Common/results.h"
#include "Common/round_session.h"
#include "Common/menu_screen_elements.h"
#include "Common/hud_effects.h"
#include "Common/albank_s.h"
#include "Common/sequence_timing.h"
#include "Common/alparam_s.h"
#include "Common/audio_effect_chain.h"
#include "Common/packed_callback_symbols.h"
#include "Common/osviscale.h"
#include "Common/ctx.h"
#include "Common/audio_loaddecodedsamples.h"
#include "Common/cheatcode.h"
#include "Common/note_state.h"
#include "Common/frontend_video_mode.h"
#include "Common/archive_chunk_images.h"
#include "Common/texture.h"
#include "Common/label.h"
#include "Common/player_join_requests.h"
#include "Common/characterselectionroot.h"
#include "types.h"
#include "Common/level_actor.h"
#include "Menu/optionscene.h"
#include "Common/weapon_unlock_presets.h"
#include "Common/resultsoptionsscreen.h"
#include "Common/match_settings.h"
#include "Common/menu_model_preview.h"
#include "Common/player_item_inventory.h"
#include "Common/objb.h"
#include "types.h"
#include "Common/packed_callback_symbols.h"
#include "Common/packed_callback_symbols.h"
#include "Common/sharedplayer.h"
#include "Actor/actor.h"
#include "Common/obj.h"
extern float g_actorDefaultLevelPair;

extern double g_actorMovementKindUnsignedHealthBias;

extern double g_actorHealthKindUnsignedHealthBias;

extern float g_timedJumpRouteArrivalDistance;

extern float g_actorSceneMaskSecondaryLevel;

struct AiTarget;





extern int g_navigationNodeCount;

extern float g_actorSceneMaskHealthScale;

struct Brain;

extern float g_actorSceneMaskHealthLimits;



struct Brain;



struct Source;
typedef struct Source Source;



extern f32 InstHdr_GetActorTargetHeight(u8 *player);

/* Measured 1-byte access at 0x1D9; storage view, complete object unknown. */
/* Measured 4-byte access at 0x138; storage view, complete object unknown. */
/* Measured 4-byte access at 0x130; storage view, complete object unknown. */
/* Measured 4-byte access at 0x1E4; storage view, complete object unknown. */
#endif
