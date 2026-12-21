<!-- cakeunbake:generated, do not edit by hand -->

[Prev](PakDirectoryViews) | [Up](Home) | [Next](PakPreviewViews)

# PakLoad

Source: `Include/Menu/pak_load.h`

## Data

### struct Dialog

```c
struct Dialog
```

No docblock yet.

## Functions

### rw_pak_profile_name

```c
static __inline__ char *rw_pak_profile_name(struct Shared_Game *settings);
```

No docblock yet.

### rw_pak_block_name

```c
static __inline__ char *rw_pak_block_name(struct Shared_Game *settings);
```

No docblock yet.

### rw_pak_company

```c
static __inline__ char *rw_pak_company(struct Shared_Game *settings);
```

No docblock yet.

### rw_pak_game_code

```c
static __inline__ char *rw_pak_game_code(struct Shared_Game *settings);
```

No docblock yet.

### rw_pak_invalid_name

```c
static __inline__ char *rw_pak_invalid_name(struct Shared_Game *settings);
```

No docblock yet.

### rw_pak_note_text

```c
static __inline__ u8 *rw_pak_note_text(struct Shared_Game *settings);
```

No docblock yet.

### rw_pak_loaded_block_dialog

```c
static __inline__ struct Dialog *rw_pak_loaded_block_dialog(void);
```

No docblock yet.

### rw_pak_selected_block_dialog

```c
static __inline__ struct Dialog *rw_pak_selected_block_dialog(void);
```

No docblock yet.

### rw_pak_loaded_profile_dialog

```c
static __inline__ struct Dialog *rw_pak_loaded_profile_dialog(void);
```

No docblock yet.

### rw_pak_selected_profile_dialog

```c
static __inline__ struct Dialog *rw_pak_selected_profile_dialog(void);
```

No docblock yet.

### rw_pak_other_note_dialog

```c
static __inline__ struct Dialog *rw_pak_other_note_dialog(void);
```

No docblock yet.

### rw_pak_load_error_dialog

```c
static __inline__ struct Dialog *rw_pak_load_error_dialog(void);
```

No docblock yet.

### rw_pak_loaded_profile

```c
static __inline__ struct Saved *rw_pak_loaded_profile(void);
```

No docblock yet.

---

## Related

- Uses: [PakMenu](PakMenu), [PakProfileLoad](PakProfileLoad), [PlayerMessageMenu](PlayerMessageMenu), [SharedOptionsscreen](SharedOptionsscreen)
- Used By: [AiDevicesMovingai](AiDevicesMovingai), [AiPlayer](AiPlayer), [Cbarrel](Cbarrel), [FrontendMatch](FrontendMatch), [Items](Items), [MenuPak](MenuPak), [OvlgamePlayer](OvlgamePlayer), [Pakinterfacescreen](Pakinterfacescreen), [Profile](Profile), [Prompt](Prompt), [Snapshot](Snapshot), [Timer](Timer), [Weaponai](Weaponai)
- Related Blobs: none
