#include "Common/menu_match_globals.h"
#include "Menu/Items/Scene/scene_updatependingobjects.h"
#include "Menu/optionscene.h"
#include "Engine/Cinema/cinema.h"

/* Sets up the match display: calls Menu_ConfigureOptionsCamera, starts the options-screen objects and the player pool
   through Pools_ResetActorPools and Player_InitializePlayerPool, loads the resource Track_RequestTrackByKey names for
   0x27D into g_world_AchieveUpdateresultsscreen through Scene_SetSelection_MenuInitializeoptionsscene, and calls Cache_SetResourceActivityState with one when Cache_GetResourceActivityState
   reports nothing. */

/* Tears down the match display: calls Cinema_ReleaseSequenceContext_FrontendHandletaboptionsshortcut, stops the options-screen objects and the player pool
   through Pools_ResetActorPools and Player_InitializePlayerPool, releases resource 0x24 of g_world_AchieveUpdateresultsscreen through
   Scene_LoadLevelResources, calls Cache_SetResourceActivityState with one when Cache_GetResourceActivityState reports nothing, then calls
   Cinema_ClearResponse_Optionscene, Cinema_SetLoopMode with zero and Cinema_ResetViewport. */
/**
 * Tears down the scene shown behind the options menu.
 * @behavior Releases the cinema sequence, empties the actor and player pools of g_playerViewRenderContext, calls
 * Scene_LoadLevelResources on g_world with 36, sets the resource activity state to 1 if it is 0, then clears the
 * sequence response and loop mode and resets the viewport.
 */
void Menu_ReleaseOptionsScene(void) {
    Cinema_ReleaseSequenceContext();
    Pools_ResetActorPools(&g_playerViewRenderContext.object, 0);
    Player_InitializePlayerPool(&g_playerViewRenderContext, 0, 0);
    Scene_LoadLevelResources(&g_world, 36, 0);
    if (Cache_GetResourceActivityState() == 0) {
        Cache_SetResourceActivityState(1);
    }
    Cinema_ClearResponse();
    Cinema_SetLoopMode(0);
    Cinema_ResetViewport();
}

/**
 * Switches the track shown behind the options menu.
 * @param key Track key passed to Track_RequestTrackByKey.
 * @behavior Gives the g_gameplayCameraList camera a 45 degree field of view, the aspect g_cameraAspectRatios[1] and
 * the viewport held in the cinema sequence state. It requests the track, sets the resource activity state to 1 if
 * it is 0, stores the complemented track id as the g_world selection and records the field of view and aspect
 * beside the camera list.
 */
void Menu_SetOptionsSceneSelection(int key) {
 GlobalsMenuSetOptionsSceneSelection *g = &g_gameplayCameraList;
 GameplayCamera *o = g->camera;
 float width = 45.0f;
 float height = g_cameraAspectRatios[1];
 StateMenuSetOptionsSceneSelection *state = g_cinemaSequenceState;
 int selection;
 o->fovY = width; o->aspect = height;
 o->viewWidth = state->a; o->viewHeight = state->b; o->viewLeft = state->c; o->viewTop = state->d;
 selection = Track_RequestTrackByKey(key);
 if (!Cache_GetResourceActivityState()) Cache_SetResourceActivityState(1);
 Scene_SetSelection(&g_world, ~selection, 0);
 g->width = width; width = height; g->height = width;
}

#if defined(VERSION_EU)
unsigned int k_menuOptionSceneAspectRatio[1] = {
    0x0800002A,
};
#endif
/**
 * Builds the scene shown behind the options menu.
 * @behavior Configures the sequence camera, creates one actor pool and one player in g_playerViewRenderContext,
 * requests track key 637 and selects it in g_world, and sets the resource activity state to 1 if it is 0.
 */
void Menu_InitializeOptionsScene(void) {
    Menu_ConfigureOptionsCamera();
    Pools_ResetActorPools(&g_playerViewRenderContext.object, 1);
    Player_InitializePlayerPool(&g_playerViewRenderContext, 1, 0);
    Scene_SetSelection(&g_world, ~Track_RequestTrackByKey(637), 0);
    if (Cache_GetResourceActivityState() == 0) {
        Cache_SetResourceActivityState(1);
    }
}

/* Calls Cinema_SetLoopMode with 1, Cinema_SetResponse_Setn64Drawsplashimage with the pooled constant k_optionsCameraResponse and
   Cinema_SetViewport with 0x43, 0x4F, 0x12 and 0x80. */
/**
 * Sets up the cinema sequence view used behind the options menu.
 * @behavior Sets loop mode 1, sequence response 45.0 and a viewport 67 wide and 79 high at left 18, top 128.
 */
void Menu_ConfigureOptionsCamera(void) {
    Cinema_SetLoopMode(1);
    Cinema_SetResponse((45.0f));
    Cinema_SetViewport(67, 79, 18, 128);
}


#if defined(VERSION_EU_X)
unsigned int k_menuOptionSceneAspectRatio[1] = {
    0x0044333C,
};
#endif

#if defined(VERSION_DE)
unsigned int k_menuOptionSceneAspectRatio[1] = {
    0x00422E30,
};
#endif

#if defined(VERSION_US)
char k_menuOptionSceneAspectRatio[4] =
    "2equ";
#endif

#if defined(VERSION_US_REV1)
unsigned int g_optionSceneRetainedWord[1] = {
    0x00442454,
};
#endif

#if defined(VERSION_DE) || defined(VERSION_EU) || defined(VERSION_EU_X) || defined(VERSION_US)
const float k_OptionsceneEncodedWords[1] = {
    1.333333f,
};
#endif

#if defined(VERSION_US_REV1)
const float k_menuOptionSceneAspectRatio[1] = {
    1.333333f,
};
#endif
