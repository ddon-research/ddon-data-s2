---
status: reconstructed
---

# rCharacterEdit

A character's look as the character editor stores it: one edit parameter block per player preset, NPC or human enemy; 610 files *([inferred](../../glossary.md#inferred) from the member and the folders `edit/preset`, `obj/np/.../edit`, `hmem/edit`)*.

## At a glance

| | |
| --- | --- |
| Extension | `.edt` |
| Version | 23: `u32` at 0x4 after the magic `EDT\0` (0x544445); 23 in 64 of 64 sampled files |
| [DTI](../../glossary.md#dti) id | `0x3e894fe7` |
| [Base chain](../../glossary.md#base-chain) | `rCharacterEdit : cResource : MtObject` |
| Category | [Game data (other)](index.md) |
| Header | [`recompilation/src/DD_ONLINE/prog/rCharacterEdit.h`](/recompilation/src/DD_ONLINE/prog/rCharacterEdit.h) |

## Status

| | |
| --- | --- |
| In scope | yes: no whole-root line in the format [census](../../glossary.md#census) |
| Files | 610 loose; 610 archive entries, each with a loose twin |
| [Load and save](../../glossary.md#load-and-save) code | load: out-of-line; save: out-of-line |
| Load | 610 of 610 files |
| Save | own 610 of 610 |
| [Status](../../glossary.md#whole) | whole |

## Inner workings

`rCharacterEdit::load` (0x651fc0) reads the magic and the version and, when both match and `mpEditParam` (0x70, `cEditParam*`) is set, hands the reader to `cEditParam::load`, whose result it returns. `rCharacterEdit::save` (0x6520a0) writes the magic and 23 and calls `cEditParam::save`. Every file in the sample is 983 bytes, so the block has a fixed size *(inferred from the sizes)*.

## Data model

The limits of character creation: for each slider of the face and body, its default, range and step (`cEditValue`), with the preset and colour numbers; 610 files. The sliders keep their Japanese names (`mHanatakasa`, the height of the nose); the meanings translate them, and no reader of the fields is examined.

<!-- data-model:generated begin -->
The classes `rCharacterEdit` holds its data in, from the DWARF layout records: 3 types with 95 fields, 2 of them created by its own code. Generated from the client's files; the *Meaning* and *Places* cells and the text outside this block are written by hand, the rest is not edited by hand.

```mermaid
--8<-- "diagrams/data-model-rCharacterEdit.mmd"
```

Green: game classes, the resource class and the classes its data is held in; blue: the MT framework; amber: the other resources a member names. A hollow arrow points from a class to its base; a filled diamond marks a member the class holds by value, a plain arrow a pointer member (the members' names on the arrow); a dashed arrow a kind the class's own code creates.

### The kinds of data

| Kind | Places | Bases | Fields |
| --- | --- | --- | --- |
| [`cEditParam`](../../data-classes/game-data-other/cEditParam.md) | The character-creation limits of one body kind: per slider its default, range and step (`cEditValue`), and the preset numbers. | `MtObject` | 89 |
| `rCharacterEdit::MyDTI` | The run-time type record of the class; no data. | `MtDTI` | 0 |

### Fields of `rCharacterEdit`

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x70 | `mpEditParam` | `cEditParam*` |  | The edit parameters the file holds. *(inferred: the name)* |

### Nested types

#### `rCharacterEdit::MyDTI`

A class of 56 bytes (0x38); bases `MtDTI`.

No data members.

### Types reached

| Type | Fields | Size | Page |
| --- | --- | --- | --- |
| `cEditParam` | 89 | 2128 | [`cEditParam`](../../data-classes/game-data-other/cEditParam.md) |
| `cEditValue` | 6 | 32 | [`cEditValue`](../../data-classes/game-data-other/cEditValue.md) |

### Readers

- `cContextInterface::getCharacterEdit` (`shared/cContextInterface.cpp`)
- `cEditParam::MyDTI::newInstance` (`shared/cEditParam.cpp`)
- `cEditValue::MyDTI::newInstance` (`shared/cEditParam.cpp`)
- `cNetGameServer::copyEditInfo` (`shared/cNetGameServer.cpp`)
- `cNetGameServer::updateCharacterEditInfo` (`shared/cNetGameServer.cpp`)
- `cNetGameServer::updatePawnEditInfo` (`shared/cNetGameServer.cpp`)
- `cPlayerLoadManager::loadRequest` (`shared/cPlayerLoadManager.cpp`)
- `cpCharacterEdit::createBodyPresetResource` (`shared/cpCharacterEdit.cpp`)
- `cpCharacterEdit::setResource` (`shared/cpCharacterEdit.cpp`)
- `sPlayerManager::playerSyncLoadCoreSub` (`shared/sPlayerManager.cpp`)
- `sSavedataExt::saveEditData` (`shared/sSavedataExt.cpp`)
- `uCharacterEdit::applyRedoUndo` (`shared/uCharacterEdit.cpp`)
- `uCharacterEdit::checkDiffEditParam` (`shared/uCharacterEdit.cpp`)
- `uCharacterEdit::checkGoldStoneSaveMove` (`shared/uCharacterEdit.cpp`)
- `uCharacterEdit::getEditParam` (`shared/uCharacterEdit.cpp`)
- `uCharacterEdit::getEditParameter` (`shared/uCharacterEdit.cpp`)
- `uCharacterEdit::getEditValue` (`shared/uCharacterEdit.cpp`)
- `uCharacterEdit::getEditValueParameter` (`shared/uCharacterEdit.cpp`)
- `uCharacterEdit::getPropertyEditParameter` (`shared/uCharacterEdit.cpp`)
- `uCharacterEdit::randamFace` (`shared/uCharacterEdit.cpp`)
- `uCharacterEdit::searchDiffEditParam` (`shared/uCharacterEdit.cpp`)
- `uCharacterEdit::setParlorEditParam` (`shared/uCharacterEdit.cpp`)
- `uEditSaveLoadFlow::setEditParam` (`rCharacterEditCameraParam/uEditSaveLoadFlow.cpp`)
- `uGUICharaEditPartsWrap::cPartsColorEye::evInputPartsOpen` (`rCharacterEditCameraParam/uGUICharaEditPartsWrap.cpp`)
- `uGUICharacterEdit::evInputEditDefault` (`rCharacterEditCameraParam/uGUICharacterEdit.cpp`)
- and 4 more

<!-- data-model:generated end -->

### Statistics

<!-- data-model:statistics begin -->
No value source: the reconstruction's own `load`, run over the client's files, stored no record of this class's files (610 files read), and ddon-extractor's JSON has none of them. Generated from the client's files; do not edit by hand.

<!-- data-model:statistics end -->

## References

| Direction | Class | Kind |
| --- | --- | --- |
| loaded or held by | [rScheduler](../event-and-camera/rScheduler.md) | inner: 163 loaded by the [harness](../../glossary.md#harness); paths in 1 of 24 sampled `.sdl` |
| loaded or held by | [rArchive](../archive-and-container/rArchive.md) | inner: archive entries, 610 loaded by the harness |
| loaded or held by | [rArchiveListArray](../archive-and-container/rArchiveListArray.md) | DTI in files: 41 in 12 of 24 sampled `.ala` |
| loaded or held by | [rLanguageResIDConverter](../archive-and-container/rLanguageResIDConverter.md) | DTI in files: 323 in `lng_jpn.lrc` |

## Sample files

| File | Bytes | Folder |
| --- | --- | --- |
| `nativePC/rom/character_edit/obj/pl/pl000000/edit/preset/body/body_0000_00.edt` | 983 | `character_edit/obj/pl/pl000000/edit/preset/body` |
| `nativePC/rom/npc/n1601/obj/np/np400000/edit/n1601_00.edt` | 983 | `npc/n1601/obj/np/np400000/edit` |
| `nativePC/rom/human_enemy_edit_02/param/hmem/edit/02/hmem_m_04.edt` | 983 | `human_enemy_edit_02/param/hmem/edit/02` |

**See also:** how the game uses this class in [NPCs and dialogue](../../../explanation/features/npcs.md) and [Character creation](../../../explanation/features/character-creation.md).
