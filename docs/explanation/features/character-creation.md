# Character creation

One editor makes every new character, every new [pawn](../../reference/glossary.md#pawn) and every change at the beauty parlour. The client offers the choices, from the palettes and presets in its files, and the server unlocks some of them and stores the result. This page explains the editor's classes and steps, the palettes and presets it offers, the files of the NPCs' and enemies' looks that share the editor's format, and which side decides what. It assumes the [game logic](../architecture/game-logic.md).

!!! warning "Partial"
    The classes, members, enums and parameter names come from the [ELF](../../reference/glossary.md#elf)'s debug information ([DWARF](../../reference/glossary.md#dwarf)), so they are facts. The editor's units (`aCharacterEdit`, `uCharacterEdit`, `cpCharacterEdit`, `nCharacterEdit`, `uGUICharacterEdit`, `uGUICharacterEditPopCard`, `uGUICharaEditPartsWrap`, [`cCharacterEditPaletteBase`](../../reference/data-classes/game-data-tables/cCharacterEditPaletteBase.md), the eleven resource classes and `Protocol/PacketData/CharacterEdit`) hold 763 methods with code: 485 have a [*rendered*](../../reference/glossary.md#rendered-body) body (code the reconstruction recovered) and 278 are [*stubs*](../../reference/glossary.md#stub) (a body not recovered). The step driver `aCharacterEditGame::moveMain` is a stub, as are 60 of `cpCharacterEdit`'s 77 methods; where this page tells what they do, it reads the enums and the members, and says so.

## At a glance

| | Client side (files) | Server side ([packets](../../reference/glossary.md#packet)) |
| --- | --- | --- |
| What can be chosen: hair, beards, makeup, scars, eyebrows, colours, voices | the palettes `character_edit_common/obj/pl/pl000000/edit/palette/` (23 files) | which parts a character has unlocked: `S2C_GET_UNLOCKED_EDIT_PARTS_LIST_RES`, `S2C_RELEASED_EDIT_PARTS_LIST_GET_RES` |
| The face shapes | the face presets (`.fedt_jntpreset`, 625 files) and their palettes (`.edt_pset_pal`) | |
| The body: presets and muscle | `human_m_preset.edt`, `human_f_preset.edt`, `body_<4>_<2>.edt`, `.edt_muscle` | |
| The editor's [stage](../../reference/glossary.md#stage) and cameras | `character_edit_select/scr/ce/edit_stage.esp`, `ui/05_edit/camera_param.cecp` | |
| A character's or pawn's look | | `CDataEditInfo` (71 values), sent and answered by `S2C_UPDATE_CHARACTER_EDIT_PARAM_RES`, `S2C_UPDATE_PAWN_EDIT_PARAM_RES`; others see `S2C_UPDATE_EDIT_PARAM_NOTICE` |
| What an edit costs | the charge flags in the palettes (`mFlag`, `CHARGE_TYPE`) | the [GP](../../reference/glossary.md#gp): `m_unGP`, `S2C_GP_EDIT_GET_GP_PRICE_RES`, `GP_EDIT_GET_VOICE_LIST_RES` |
| The NPCs' and human enemies' looks | `npc/n<4>/obj/np/np400000/edit/n<4>_00.edt` (392), in events (163), `human_enemy_edit_<2>` (23) | |

So the client holds every choice the editor can show; the server says which of them a character may use and stores the result.

## The construction

The editor is a game state of its own, with a unit that shows the character and a GUI that offers the choices. This section describes them from the state down.

At the top is **`aCharacterEditGame : aStage`** ([`DD_ONLINE/prog/aCharacterEdit.h`](/recompilation/src/DD_ONLINE/prog/aCharacterEdit.h)), the editor as a game state, entered like a stage. It owns the character being edited, held as pawn data (`mEditData : cCharacterData::stPawnData`) and says which is edited (`mEditType`, `mCharEditPawnSlotNo`). It holds the editor unit (`mpCharacterEdit : uCharacterEdit*`), the music (`mprBgm : rSoundStreamRequest*`) and a loader for the editor's archives (`mArcLoader : cArcLoader04`). Its steps are an unnamed enum of 25, `MOVE_R1_INIT` 0 to `MOVE_R1_END` 24, which the next section follows.

The work of editing is the unit's, **`uCharacterEdit : uCharacterEditBase`**. Its enums show the editor's tasks one by one: the main steps (`MOVE_MAIN`, 30 values), loading (`EDIT_LOAD_RNO`), registering a new character (`CHARA_REGIST_ROUTINE`, `CHARA_REGIST_RESULT`), paying for a change with gold stones (`GOLD_STONE_ROUTINE`, `GOLD_STONE_RESULT`, `GOLD_DIALOG_POS`), and saving and loading a look (`EDIT_SAVE_LOAD_ROUTINE`). Every edit can be undone and redone (`registerRedoUndo(EDIT_TYPE)`, with a rendered caller in `uGUICharacterEdit`), and the unit moves its own camera around the character (`uCharacterEditCameraBase`, with `CAMERA_MOVE` and `MODE`). Its rendered bodies load the stage parameters `RES_ID_STG_PARAM` from `character_edit_select` ([rEditStageParam](../../reference/resource-classes/stage-and-map/rEditStageParam.md)) and the voice pitches `RES_ID_VOICE_PITCH`.

A look is put on the model by a component, **`cpCharacterEdit`**. String literals of its rendered bodies show what it needs from `character_edit_common`: the body presets for each sex (`RES_ID_HUMAN_M_PRESET_EDT`, `RES_ID_HUMAN_F_PRESET_EDT`) and three fat adjustments (`RES_ID_JOB_FAT_ADJUST`, `RES_ID_EVENT_FAT_ADJUST`, `RES_ID_CUSTOM_FAT_ADJUST`), for jobs, events and the player's own setting *([inferred](../../reference/glossary.md#inferred) from the names)*.

The parts share their vocabulary through the namespace **`nCharacterEdit`**. Its largest enums map the editor itself:

- `CATE`, the editor's 17 menus: `NAME`, `SEX`, `PRISET`, `FACE`, `HAIR`, `FACE_RINKAKU` (the outline), `EYE`, `EYEBROW`, `NOSE`, `MOUSE`, `EAR`, `MAKE`, `COLOR`, `BODY`, `VOICE`, `PERSONAL`, `VOICE_FREQUENTLY`;
- `EDIT_TYPE`, each value an edit changes, 73 enumerators;
- `PALETTE`, the parts chosen from a palette: `HAIR`, `BEARD`, `EYEBROW`, `MAKE`, `SCAR`, `EYE`, `NOSE`, `MOUSE`.

The smaller ones serve payment and the name: whether a change costs (`CHARGE_TYPE`: `EDIT_CHARGE_NONE`, `_YET`, `_BUY`), how an update was paid (`EDIT_UPDATE_FLAG`: `PAY`, `FREE`, `ERROR`), the name check (`EDIT_NAME_CHECK`) and the name's parts (`EDIT_NAME_FIRST`, `_LAST`). `BODY_TYPE` is `MALE` or `FEMALE`, and `cPaletteParams` is one palette choice (`mUID`, `mRandom`, `mFlag`).

On screen, the editor is three GUI units. `uGUICharacterEdit` draws its screens, with its layout and texts (`RES_ID_CHAREDIT_GUI`, `RES_ID_CHARACTER_EDIT_GMD`, `_HELP_GMD`, `_DIALOG_GMD`, `_VOICECAST_GMD`); `uGUICharaEditPartsWrap` holds the controls, the sliders, images, name entry and voice pitch; and `uGUICharacterEditPopCard` is the pop-up card.

What the player can choose comes from palettes, each an `rTbl2` table of entries derived from `cCharacterEditPaletteBase` (`mIconNo`, `mReleaseVersion`, `mFlag`). The palettes differ in what an entry points at. A model palette, [rCharacterEditModelPalette](../../reference/resource-classes/game-data-tables/rCharacterEditModelPalette.md), names a model for hair and beards (`mUID`, `mPath : cResPath<rModel>`, `mRandom`); a texture palette, [rCharacterEditTexturePalette](../../reference/resource-classes/game-data-tables/rCharacterEditTexturePalette.md), a texture for makeup, scars and eyebrows (`mUID`, `mPath : cResPath<rTexture>`, `mRandom`); and a preset palette, [rCharacterEditPresetPalette](../../reference/resource-classes/game-data-tables/rCharacterEditPresetPalette.md), a joint preset for eyes, noses and mouths (`mUID`, `mPath : cResPath<rFacialEditJointPreset>`). Colours for skin, hair and makeup come from [rCharacterEditColorDef](../../reference/resource-classes/game-data-tables/rCharacterEditColorDef.md) (`mUse`, `mColor`, `mUIColor`), and voices from [rCharacterEditVoicePalette](../../reference/resource-classes/game-data-tables/rCharacterEditVoicePalette.md) (`mUID`, `mNameIndex`, and `mVoiceFlag`, which can forbid a pitch change or mark a voice as paid: `VOICE_FLAG_DISABLE_PITCH_CHANGE`, `VOICE_FLAG_CHARGE_VOICE`).

A chosen face part changes the face's joints, and the presets say how. An [rFacialEditJointPreset](../../reference/resource-classes/animation-and-motion/rFacialEditJointPreset.md) moves, turns and scales joints (per joint `mJntNo`, `mTrans`, `mRot`, `mScale`); an [rCharacterEditMuscle](../../reference/resource-classes/game-data-tables/rCharacterEditMuscle.md) sets the body's fat and muscle (`mFatP`, `mFatM`, `mMuscle`); and an [rCharacterEdit](../../reference/resource-classes/game-data-other/rCharacterEdit.md) holds one `cEditParam`, a whole look.

## How a character is made

This section follows a new character from entering the editor to the server storing it.

```mermaid
--8<-- "diagrams/feature-character-creation-flow.mmd"
```

The steps are `aCharacterEditGame`'s enum; their order is *inferred from the names and values*, since `moveMain` is a stub:

1. **What is edited.** `MOVE_R1_INIT` for a new character, `MOVE_R1_CREATE_PAWN_INIT` for a new pawn, `MOVE_R1_BEAUTY_PARLOR_PLAYER_INIT` or `_PAWN_INIT` for the beauty parlour (with `MOVE_R1_GET_PAWN_WAIT`, the pawn's data from the server).
2. **Loading** (`MOVE_R1_LOAD_INIT`, `LOAD_WAIT`, `GUI_INIT`): the editor's archives and its stage.
3. **Editing** (`MOVE_R1_EDIT`, `EDIT_INPUT_NAME`, `EDIT_END`, then `CHARA_EDIT_INIT`, `CHARA_EDIT`, `CHARA_EDIT_END`, `PERSONALITY_INIT`, `PERSONALITY`, `PERSONALITY_END`): the menus of `CATE`, each choice an `EDIT_TYPE`, a palette entry by its `mUID`; the name's check (`EDIT_NAME_CHECK`: `OK`, `NONE_BOTH`, `NONE_EACH`, `FORBIT_LENGTH`, `FORBIT_NAME_FORBIT_CHAR`, `OTHER`).
4. **Registering a pawn** (`MOVE_R1_PAWN_REGISTER`, `_WAIT`, `GET_PAWN_DATA_WAIT`, `JOIN_PARTY_MY_PAWN`, `_WAIT`): the server stores the pawn, and it joins the party.
5. **The end** (`MOVE_R1_MOVE`, `MOVE_R1_END`).

A palette entry carries when it is offered: `mFlag` has `FLAG_IS_AVAILABLE_PLAYER_FIRST_EDIT` 1, `_PLAYER_HAIR_SALOON` 2, `_PAWN_FIRST_EDIT` 4, `_PAWN_HAIR_SALOON` 8 and `_REWARD` 16. In the files, read through their DWARF layout, only 4 entries set a flag, all `FLAG_IS_AVAILABLE_REWARD`, all in `pl/pl_hair.edt_mod_pal`; every other entry is 0. `mReleaseVersion` is 256, 257, 258 or 512 *(inferred: releases 1.0, 1.1, 1.2 and 2.0, from the values against the seasons)*, and every `mIconNo` is 0.

## The resources

| Class | Files | Path | Who loads it |
| --- | --- | --- | --- |
| [rCharacterEditModelPalette](../../reference/resource-classes/game-data-tables/rCharacterEditModelPalette.md) | 6 | `.../edit/palette/{pl,np,np_one}/*_hair`, `*_beard.edt_mod_pal` | the editor *(the loader is a stub)* |
| [rCharacterEditTexturePalette](../../reference/resource-classes/game-data-tables/rCharacterEditTexturePalette.md) | 7 | `{pl,np,np_one}/*_makeup`, `*_scar`, `common/eyebrow.edt_tex_pal` | the editor |
| [rCharacterEditPresetPalette](../../reference/resource-classes/game-data-tables/rCharacterEditPresetPalette.md) | 3 | `common/preset_eye`, `_mouth`, `_nose.edt_pset_pal` | the editor |
| [rCharacterEditColorDef](../../reference/resource-classes/game-data-tables/rCharacterEditColorDef.md) | 3 | `common/color_skin`, `_hair`, `_makeup.edt_color_def` | the editor |
| [rCharacterEditVoicePalette](../../reference/resource-classes/game-data-tables/rCharacterEditVoicePalette.md) | 4 | `common/hm_m`, `hm_f`, `pw_m`, `pw_f.edt_voice_pal` | the editor |
| [rFacialEditJointPreset](../../reference/resource-classes/animation-and-motion/rFacialEditJointPreset.md) | 625 | `.../edit/preset/face/eye<n>`, `nose<n>`, `mouth<n>.fedt_jntpreset` in `character_edit`, `character_edit_facial`, `edit/<part><n>_fedt_jntpreset` and 372 in event archives | the preset palettes' `mPath`; the ELF formats `eye%d_fedt_jntpreset` |
| [rCharacterEditMuscle](../../reference/resource-classes/game-data-tables/rCharacterEditMuscle.md) | 2 | `character_edit_common/.../preset/body/human_m_muscle`, `human_f_muscle` | `cpCharacterEdit` *(inferred)* |
| [rCharacterEdit](../../reference/resource-classes/game-data-other/rCharacterEdit.md) | 610 | below | `cpCharacterEdit` (`RES_ID_HUMAN_M_PRESET_EDT`, `_F_`), the NPCs |
| [rEditStageParam](../../reference/resource-classes/stage-and-map/rEditStageParam.md) | 1 | `character_edit_select/scr/ce/edit_stage.esp` | `uCharacterEdit` (`RES_ID_STG_PARAM`) |
| [rCharacterEditCameraParam](../../reference/resource-classes/gui-and-text/rCharacterEditCameraParam.md) | 1 | `character_edit_select/ui/05_edit/camera_param.cecp` | the editor's camera |
| [rTexDetailEdit](../../reference/resource-classes/texture-and-material/rTexDetailEdit.md) | 1 | `base/etc/ddo_texture_detail.tde` | the texture detail levels (`DETAIL_TYPE`, `TEX_LIMIT`), not the editor's own |

The palette folders: `common/` holds what every editor shares, `pl/` the player's, `np/` and `np_one/` two NPC sets *(inferred from the names; the reader of each folder is a stub)*. The voices are `hm_` (12 each, the player's, *inferred*) and `pw_` (9 each, the pawn's). [All paths and counts](../../reference/character-creation/files.md).

**Data classes.** The classes these files hold are under [Game data tables](../../reference/data-classes/game-data-tables/index.md) ([`cCharacterEditColorDef`](../../reference/data-classes/game-data-tables/cCharacterEditColorDef.md), [`cCharacterEditModelPalette`](../../reference/data-classes/game-data-tables/cCharacterEditModelPalette.md), [`cCharacterEditMuscle`](../../reference/data-classes/game-data-tables/cCharacterEditMuscle.md)), [GUI and text](../../reference/data-classes/gui-and-text/index.md) ([`cCharacterEditCameraParam`](../../reference/data-classes/gui-and-text/cCharacterEditCameraParam.md), [`cCharacterEditCameraParam::cCameraParam`](../../reference/data-classes/gui-and-text/cCharacterEditCameraParam.cCameraParam.md), [`uCharacterEditCameraBase::cLimit`](../../reference/data-classes/gui-and-text/uCharacterEditCameraBase.cLimit.md)) and [Game data (other)](../../reference/data-classes/game-data-other/index.md) ([`cEditParam`](../../reference/data-classes/game-data-other/cEditParam.md), [`cEditValue`](../../reference/data-classes/game-data-other/cEditValue.md)), with classes in 2 more categories.

## Naming

| Pattern | What | Files |
| --- | --- | --- |
| `npc/n<4>/obj/np/np400000/edit/n<4>_00.edt` | an NPC's look, one per NPC, named by the NPC's number (ELF: `obj\np\np400000\edit\n%04d_%02d`) | 392 NPCs, each with one file, all `_00` |
| `event/st<4>/st<4>ev<3>/obj/np/np400000/edit/n<4>_00.edt` | an NPC's look inside an event's archive | 163, for 61 NPCs, all of them also under `npc/` |
| `character_edit/obj/pl/pl000000/edit/preset/body/body_<4>_<2>.edt` | the body presets | 30 |
| `human_enemy_edit_<2>/param/hmem/edit/<2>/hmem_m_<2>.edt`, `hmem_f_<2>.edt` | the human enemies' looks | 18, 5 |
| `.../edit/preset/face/eye<n>`, `nose<n>`, `mouth<n>` | the face presets, numbered as the preset palettes list them | 36 eyes, 24 noses, 24 mouths per set |

So an NPC is built with the same look record as the player: `rCharacterEdit` holds one `cEditParam`, and the NPC's number names the file.

## Types and categories

The enums are DWARF's ([all 53 named ones and the classes' unnamed ones](../../reference/character-creation/enums.md)). The editor's menus are `CATE`; each edit is an `EDIT_TYPE`, from `EDIT_TYPE_SEX`, `COLOR_SKIN`, `HAIR`, `HAIR_COLOR`, `BEARD` through the eyebrow's texture, colour, position and rotation, to the face's and the body's shape values and the redo and undo markers (`EDIT_TYPE_REDOUNDO_INIT`, `_RANDOM`; the rendered `uCharacterEdit` bodies test them). Money is `CHARGE_TYPE` and `EDIT_UPDATE_FLAG`; the warnings before a reset are `EDIT_WARN_TYPE` (`INIT_WARN_RANDOM`, `_SEX`, `_PRISET`, `_DEFAULT`, `CHRGE_VOICE_GP_SHOP`).

## Client side and server side

Putting the pieces together, each side decides its own part of a character's look, as far as the evidence reaches.

- **The client decides** what can be chosen, how each value changes the model, the cameras, the stage, the presets, and the name's characters before it asks the server.
- **The server decides** which parts are unlocked (`S2C_GET_UNLOCKED_EDIT_PARTS_LIST_RES`: per sex a list of `CDataEditParts`, `m_unParamType` and `m_PartsIdList`; `S2C_RELEASED_EDIT_PARTS_LIST_GET_RES`: `CDataUnlockEditParam`, a palette entry by `m_unParamTypeId` and `m_unUID` with `m_ucUnlockType`), what an edit costs and whether it is paid (`S2C_UPDATE_CHARACTER_EDIT_PARAM_RES`: `m_unGP`; the GP voice lists and prices), and it stores the look and tells the others (`S2C_UPDATE_EDIT_PARAM_NOTICE`: `m_unCharacterId`, `m_unPawnId`, `m_EditInfo`). The palette's `mUID` is the id the unlock names *(inferred from the shared member name)*. The ELF holds no server code.
- **The look on the wire** is `CDataEditInfo`: sex, voice and pitch, personality and speech frequency, body type, the palette choices (`m_ucHair`, `m_ucBeard`, `m_ucMakeup`, `m_ucScar`, the eye, nose and mouth presets, the eyebrow texture), seven colours, and 50 `u16` values for the face's shape, named in romanised Japanese (`m_usSokutobu` the side of the head, `m_usHitai` the forehead, `m_usMimiJyouge` the ear's height, ...), and the body's (`m_usHeight`, `m_usHeadSize`, `m_usFat`, `m_usMuscle`, `m_usMotionFilter`) *(the glosses inferred from the romanisation)*.
- **Where the evidence stops:** the step driver and most of the component are stubs, so which palette folder serves which editor and how an unlock filters the palette are not read.

## Two looks, file by file

Two looks make the rest concrete: the player's hair, chosen in the editor, and an NPC's look, kept in the editor's own format.

### The player's hair

`character_edit_common/obj/pl/pl000000/edit/palette/pl/pl_hair.edt_mod_pal`: version 34, 76 records of 28 bytes, each `mIconNo` 0, `mReleaseVersion` (48 at 256, 8 at 257, 6 at 258, 14 at 512), `mFlag` (72 at 0, 4 at `FLAG_IS_AVAILABLE_REWARD`), `mUID`, the model (`mPath`, 8 bytes on disk: a path and [rModel](../../reference/resource-classes/model-and-mesh/rModel.md)'s [DTI](../../reference/glossary.md#dti) id) and `mRandom`. The 4 reward hairs are offered only once the server lists them as unlocked *(inferred from the flag's name and the unlock packets)*.

### An NPC: n0001

`npc/n0001/obj/np/np400000/edit/n0001_00.edt`: one [rCharacterEdit](../../reference/resource-classes/game-data-other/rCharacterEdit.md), the NPC's whole look as one `cEditParam`, in the folder the ELF's `obj\np\np400000\edit\n%04d_%02d` names; `np400000` is the NPCs' shared model folder *(inferred from the path)*.

## Sources and method

- The classes, members, enums and parameter names: the exported headers (`aCharacterEdit.h`, `uCharacterEdit.h`, `cpCharacterEdit.h`, `nCharacterEdit.h`, `uGUICharacterEdit.h`, `uGUICharaEditPartsWrap.h`, `cCharacterEditPaletteBase.h`, the `rCharacterEdit*.h` and `rFacialEditJointPreset.h` headers, `Protocol/PacketData/CharacterEdit.h`, `Character.h`, `Protocol/UserSession/S2C.h`).
- The bodies and their counts: the reconstruction the [Home](../../index.md) page names.
- The files: the raw tree `nativePC/rom/` (paths; the palettes' common head read through its DWARF layout). The extractor writes no JSON for the model and preset palettes and prints a texture palette's path as one number, so this page reads the raw files.
- Corroboration only: the ELF's strings (the path formats). No [IDA](../../reference/glossary.md#ida) read was needed for this page.
