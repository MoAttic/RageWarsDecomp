<!-- cakeunbake:generated, do not edit by hand -->

[Prev](option.md) | [Up](../../Home.md) | [Next](optiontransition.md)

# optionscene

Source: `Source/Menu/optionscene.c`

## Data

None.

## Functions

### Menu_ReleaseOptionsScene

```c
void Menu_ReleaseOptionsScene(void);
```

Tears down the scene shown behind the options menu.

Behavior:

- Releases the cinema sequence, empties the actor and player pools of g_playerViewRenderContext, calls Scene_LoadLevelResources on g_world with 36, sets the resource activity state to 1 if it is 0, then clears the sequence response and loop mode and resets the viewport.

### Menu_SetOptionsSceneSelection

```c
void Menu_SetOptionsSceneSelection(int key);
```

Switches the track shown behind the options menu.

Behavior:

- Gives the g_gameplayCameraList camera a 45 degree field of view, the aspect g_cameraAspectRatios[1] and the viewport held in the cinema sequence state. It requests the track, sets the resource activity state to 1 if it is 0, stores the complemented track id as the g_world selection and records the field of view and aspect beside the camera list.

Parameters:

- `key`: Track key passed to Track_RequestTrackByKey.

### Menu_InitializeOptionsScene

```c
void Menu_InitializeOptionsScene(void);
```

Builds the scene shown behind the options menu.

Behavior:

- Configures the sequence camera, creates one actor pool and one player in g_playerViewRenderContext, requests track key 637 and selects it in g_world, and sets the resource activity state to 1 if it is 0.

### Menu_ConfigureOptionsCamera

```c
void Menu_ConfigureOptionsCamera(void);
```

Sets up the cinema sequence view used behind the options menu.

Behavior:

- Sets loop mode 1, sequence response 45.0 and a viewport 67 wide and 79 high at left 18, top 128.

---

## Related

- Uses: [menu_match_globals](../../Include/Common/menu_match_globals.md)
- Used By: none
- Related Blobs: none
