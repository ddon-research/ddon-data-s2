---
status: reconstructed
---

# rCameraParamList

A list of camera parameter sets for an enemy, an event or a [stage](../../glossary.md#stage), each set a `cCamExParam` object, with the camera list it plays *([inferred](../../glossary.md#inferred) from the members `mParamList`, `mCameraListPath` and from the files' folders `camera/cam` and `event/.../fsm`)*.

## At a glance

| | |
| --- | --- |
| Extension | `.cpl` |
| Version | `DATA_VERSION` 6, the [XFS](../../glossary.md#xfs) minor version (`u16` at 0x6) |
| [DTI](../../glossary.md#dti) id | `0x12c3bfa7` |
| [Base chain](../../glossary.md#base-chain) | `rCameraParamList : cResource : MtObject` |
| Category | [Event and camera](index.md) |
| Header | [`recompilation/src/DD_ONLINE/prog/rCameraParamList.h`](/recompilation/src/DD_ONLINE/prog/rCameraParamList.h) |

## Status

| | |
| --- | --- |
| In scope | yes: the host translates the PC layout at staging (32-bit XFS, `xfs::to_ps4`) |
| Files | 326 loose files; 326 archive entries, each with a loose twin |
| [Load and save](../../glossary.md#load-and-save) code | load: out-of-line; save: out-of-line |
| Load | 326 of 326 files |
| Save | own 32,; derived 326 of 326 |
| [Status](../../glossary.md#whole) | whole |

## Inner workings

`rCameraParamList::load` (0x64e660, a [recorded body](../../glossary.md#recorded-body)):

1. An `MtSerializer` (64 KiB work buffer) deserializes the [XFS](../../formats/xfs.md) database into `this` with `DATA_VERSION` and `MODE_STATE`; a null result fails the load.
2. It releases any previous `mprCameraList` and creates the [rCameraList](rCameraList.md) named by `mCameraListPath` through `sArchiveManager::createRes` (`ARC_LOAD_MODE_ONCE`).
3. For each `cCamExParam` in `mParamList`, it sets `mprCameraParamList` back to `this` and `mCameraParamListIndex` to its index.

`rCameraParamList::save` (0x64e780) serializes `this` as XFS version 6 with the class's DTI.

## Data model

A camera parameter list is a set of game-camera settings for an enemy, an event or a stage: each `cCamExParam` says which kind of camera to use (third person, talk, lock-on, an animated cut and others), what it follows, its distance, height and field of view, its limits, how it blends in and out, and its depth of field. The settings are stored as an XFS object database, so each entry is an object of its concrete kind, such as `cCamExParamTps` or `cCamExParamAnim`; an animated setting plays a cut of the [rCameraList](rCameraList.md) the file names. The 326 files are the cameras of enemies (`camera/cam`) and of events' scripts.

<!-- data-model:generated begin -->
The classes `rCameraParamList` holds its data in: 2 types with 55 fields; of the types, its own code names 2 directly. Generated from the reconstruction's layout records; the *Meaning* and *Places* cells and the text outside this block are written by hand, the rest is not edited by hand.

```mermaid
--8<-- "diagrams/data-model-rCameraParamList.mmd"
```

Green: game classes, the resource class and the classes its data is held in; blue: the MT framework; amber: the other resources a member names. A hollow arrow points from a class to its base; a filled diamond marks a member the class holds by value, a plain arrow a pointer member (the members' names on the arrow); a dashed arrow a kind the class's own code creates.

### The kinds of data

| Kind | Places | Bases | Fields |
| --- | --- | --- | --- |
| [`cCamExParam`](../../data-classes/event-and-camera/cCamExParam.md) | One game-camera setting: the camera kind (`nCameraGame::CAMERA_TYPE`) with its target, distance, height, field of view, limits, blends in and out and depth of field; the base of the per-kind classes such as `cCamExParamTps` or `cCamExParamAnim`. | `MtObject` | 55 |
| `rCameraParamList::MyDTI` | The class's run-time type record ([DTI](../../glossary.md#dti)); it holds no data. | `MtDTI` | 0 |

### Fields of `rCameraParamList`

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x70 | `mParamList` | `MtArray` | 32 | The camera settings, an `MtArray` of `cCamExParam` objects of their concrete kinds, deserialized from the XFS data; `load` points each back at its list and index. |
| 0x90 | `mCameraListPath` | `MtString` | 8 | The path of the [rCameraList](rCameraList.md) whose cuts the animated settings play; empty when the list has none. *(inferred: the name and the load)* |
| 0x98 | `mprCameraList` | `rCameraList*` |  | The camera list `load` creates from `mCameraListPath` through `sArchiveManager::createRes`. |

### Nested types

#### `rCameraParamList::MyDTI`

A class of 56 bytes (0x38); bases `MtDTI`.

No data members.

### Types reached

| Type | Fields | Size | Page |
| --- | --- | --- | --- |
| `cCamExParam` | 55 | 480 | [`cCamExParam`](../../data-classes/event-and-camera/cCamExParam.md) |

### Enums

#### `cCamInterPreset::FRAME_TYPE`

| Enumerator | Value | Meaning |
| --- | --- | --- |
| `FRAME_NORMAL` | 0 |  |
| `FRAME_CAMERA_DIST_SPEED` | 1 |  |
| `FRAME_TARGET_DIST_SPEED` | 2 |  |

#### `cCamInterPreset::INTER_TYPE`

| Enumerator | Value | Meaning |
| --- | --- | --- |
| `INTER_TYPE_PL_LINER` | 0 |  |
| `INTER_TYPE_PL_ROTATE` | 1 |  |
| `INTER_TYPE_WORLD_LINER` | 2 |  |
| `INTER_TYPE_WORLD_ROTATE` | 3 |  |

#### `nCameraGame::CAMERA_TYPE`

| Enumerator | Value | Meaning |
| --- | --- | --- |
| `TYPE_NML` | 0 |  |
| `TYPE_TPS` | 1 |  |
| `TYPE_TALK` | 2 |  |
| `TYPE_FPS` | 3 |  |
| `TYPE_LOCK` | 4 |  |
| `TYPE_QFPS` | 5 |  |
| `TYPE_MAGIC` | 6 |  |
| `TYPE_ANIM` | 7 |  |
| `TYPE_SDR` | 8 |  |
| `TYPE_MOT` | 9 |  |
| `TYPE_MOT_T` | 10 |  |
| `TYPE_ANIM_T` | 11 |  |
| `TYPE_TARGET` | 12 |  |
| `TYPE_EM_CLIMB` | 13 |  |
| `TYPE_TEMPLATE` | 14 |  |
| `TYPE_PHOTO` | 15 |  |
| `TYPE_NML2` | 16 |  |
| `TYPE_TPS2` | 17 |  |
| `TYPE_ANIM2` | 18 |  |

#### `nCameraGame::TARGET_TYPE`

| Enumerator | Value | Meaning |
| --- | --- | --- |
| `TARGET_TYPE_PLAYER` | 0 |  |
| `TARGET_TYPE_REQ_OWNER` | 1 |  |
| `TARGET_TYPE_WORLD` | 2 |  |
| `TARGET_TYPE_SHL` | 3 |  |
| `TARGET_TYPE_TALK` | 4 |  |
| `TARGET_TYPE_SET_EM` | 5 |  |
| `TARGET_TYPE_SET_NPC` | 6 |  |
| `TARGET_TYPE_SET_OM` | 7 |  |
| `TARGET_TYPE_PL_EX` | 8 |  |
| `TARGET_TYPE_TEMP_A` | 9 |  |
| `TARGET_TYPE_TEMP_B` | 10 |  |

### Other resources it names

- [`rCameraList`](rCameraList.md)
- `rCameraParamList`

### Readers

- `aStage::getCameraParamEvt` (`recompilation/src/DD_ONLINE/prog/aStage.cpp`)
- `aStage::getCameraParamFld` (`recompilation/src/DD_ONLINE/prog/aStage.cpp`)
- `aStage::requestCameraEvt` (`recompilation/src/DD_ONLINE/prog/aStage.cpp`)
- `cCamExParamAnim2::copy` (`recompilation/src/DD_ONLINE/prog/cCameraGameAnim.cpp`)
- `cCamExParamAnim2::createCamImpInstance` (`recompilation/src/DD_ONLINE/prog/cCameraGameAnim.cpp`)
- `cCamExParamAnim::copy` (`recompilation/src/DD_ONLINE/prog/cCameraGameAnim.cpp`)
- `cCamExParamAnim::createCamImpInstance` (`recompilation/src/DD_ONLINE/prog/cCameraGameAnim.cpp`)
- `cCamExParamLock::copy` (`recompilation/src/DD_ONLINE/prog/cCameraGameLock.cpp`)
- `cCamExParamMot::copy` (`recompilation/src/DD_ONLINE/prog/cCameraGameMot.cpp`)
- `cCamExParamMot::createCamImpInstance` (`recompilation/src/DD_ONLINE/prog/cCameraGameMot.cpp`)
- `cCamExParamNml2::copy` (`recompilation/src/DD_ONLINE/prog/cCameraGameNml.cpp`)
- `cCamExParamNml::copy` (`recompilation/src/DD_ONLINE/prog/cCameraGameNml.cpp`)
- `cCamExParamPhoto::copy` (`recompilation/src/DD_ONLINE/prog/cCameraGamePhoto.cpp`)
- `cCamExParamPhoto::createCamImpInstance` (`recompilation/src/DD_ONLINE/prog/cCameraGamePhoto.cpp`)
- `cCamExParamSdr::copy` (`recompilation/src/DD_ONLINE/prog/uCameraGame.cpp`)
- `cCamExParamSdr::createCamImpInstance` (`recompilation/src/DD_ONLINE/prog/uCameraGame.cpp`)
- `cCamExParamTarget::copy` (`recompilation/src/DD_ONLINE/prog/uCameraGame.cpp`)
- `cCamExParamTemplate::copy` (`recompilation/src/DD_ONLINE/prog/cCameraGameTemplate.cpp`)
- `cCamExParamTemplate::createCamImpInstance` (`recompilation/src/DD_ONLINE/prog/cCameraGameTemplate.cpp`)
- `cCamExParamTps2::copy` (`recompilation/src/DD_ONLINE/prog/cCameraGameTps.cpp`)
- `cCamExParamTps2::createCamImpInstance` (`recompilation/src/DD_ONLINE/prog/cCameraGameTps.cpp`)
- `cCamExParamTps::copy` (`recompilation/src/DD_ONLINE/prog/cCameraGameTps.cpp`)
- `cCamExParamTps::createCamImpInstance` (`recompilation/src/DD_ONLINE/prog/cCameraGameTps.cpp`)
- `cCamImpBase::getCameraTarget` (`recompilation/src/DD_ONLINE/prog/uCameraGame.cpp`)
- `cCamImpBase::setEndInterporate` (`recompilation/src/DD_ONLINE/prog/uCameraGame.cpp`)
- and 19 more

<!-- data-model:generated end -->

### Statistics

<!-- data-model:statistics begin -->
No value source: the reconstruction's own `load` ran over 326 files of this class, and no value of them is recorded; ddon-extractor's JSON has none of them. Generated from the client's files; do not edit by hand.

<!-- data-model:statistics end -->

## References

```mermaid
--8<-- "diagrams/classes-cameraparamlist.mmd"
```

Blue: framework classes (`XFramework` headers); green: game classes (`DD_ONLINE` headers); amber: the file. An arrow points from a holder to what it holds or reads, labelled with its edge kinds (member, inner, load-call, file path, DTI in files). The archive and index classes are left out.

| Direction | Class | Kind |
| --- | --- | --- |
| loads or holds | [rCameraList](rCameraList.md) | member `mprCameraList` at 0x98 |
| held by | [rStageInfo](../stage-and-map/rStageInfo.md) | member `mprCmrPrmLstFld` at 0xd8; inner resource (49 loads); 3 paths in 3 of 24 sampled `.sti` |
| named by | [rEventParam](rEventParam.md) | 116 paths in `event_list.evp` |
| named by | [rArchiveListArray](../archive-and-container/rArchiveListArray.md) | 27 DTI ids in 10 of 24 sampled `.ala` |
| named by | [rLanguageResIDConverter](../archive-and-container/rLanguageResIDConverter.md) | 73 DTI ids in `lng_jpn.lrc` |
| held by | [rArchive](../archive-and-container/rArchive.md) | archive entries such as `camera.arc` and `job01.arc` |

## Layout differences

The PC files are 32-bit XFS databases; the host widens them with `xfs::to_ps4` at staging ([XFS, PS4 and PC](../../formats/xfs.md#ps4-and-pc)).

## Sample files

| File | Bytes | Folder |
| --- | --- | --- |
| `nativePC/rom/EM/EM010205/camera/cam/em/em010205.cpl` | 9,405 | `EM/EM010205/camera/cam/em` |
| `nativePC/rom/event/st0201/st0201ev130/event/st0201/ev130/fsm/st0201ev130.cpl` | 7,045 | `event/st0201/st0201ev130/event/st0201/ev130/fsm` |
| `camera.arc:camera\cam\template` | 2,896 packed, 33,975 unpacked | `nativePC/rom` |

One file as a JSON document of the client's text dump, with the names the client's own tables give its ids and enum values beside them: [`client/02030004-v2/EM/EM010205/camera/cam/em/em010205.cpl.json`](/client/02030004-v2/EM/EM010205/camera/cam/em/em010205.cpl.json).
