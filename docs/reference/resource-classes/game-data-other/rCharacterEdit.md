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
The classes `rCharacterEdit` holds its data in: 3 types with 95 fields; of the types, its own code names 2 directly. Generated from the reconstruction's layout records; the *Meaning* and *Places* cells and the text outside this block are written by hand, the rest is not edited by hand.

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

- `cContextInterface::getCharacterEdit` (`recompilation/src/DD_ONLINE/prog/cContextInterface.cpp`)
- `cNetGameServer::copyEditInfo` (`recompilation/src/DD_ONLINE/prog/cNetGameServer.cpp`)
- `cNetGameServer::updateCharacterEditInfo` (`recompilation/src/DD_ONLINE/prog/cNetGameServer.cpp`)
- `cNetGameServer::updatePawnEditInfo` (`recompilation/src/DD_ONLINE/prog/cNetGameServer.cpp`)
- `cPlayerLoadManager::loadRequest` (`recompilation/src/DD_ONLINE/prog/cPlayerLoadManager.cpp`)
- `cpCharacterEdit::createBodyPresetResource` (`recompilation/src/DD_ONLINE/prog/cpCharacterEdit.cpp`)
- `cpCharacterEdit::setResource` (`recompilation/src/DD_ONLINE/prog/cpCharacterEdit.cpp`)
- `sPlayerManager::playerSyncLoadCoreSub` (`recompilation/src/DD_ONLINE/prog/sPlayerManager.cpp`)
- `sSavedataExt::saveEditData` (`recompilation/src/DD_ONLINE/prog/sSavedataExt.cpp`)
- `uCharacterEdit::applyRedoUndo` (`recompilation/src/DD_ONLINE/prog/uCharacterEdit.cpp`)
- `uCharacterEdit::checkDiffEditParam` (`recompilation/src/DD_ONLINE/prog/uCharacterEdit.cpp`)
- `uCharacterEdit::checkGoldStoneSaveMove` (`recompilation/src/DD_ONLINE/prog/uCharacterEdit.cpp`)
- `uCharacterEdit::getEditParam` (`recompilation/src/DD_ONLINE/prog/uCharacterEdit.cpp`)
- `uCharacterEdit::getEditParameter` (`recompilation/src/DD_ONLINE/prog/uCharacterEdit.cpp`)
- `uCharacterEdit::getEditValue` (`recompilation/src/DD_ONLINE/prog/uCharacterEdit.cpp`)
- `uCharacterEdit::getEditValueParameter` (`recompilation/src/DD_ONLINE/prog/uCharacterEdit.cpp`)
- `uCharacterEdit::getPropertyEditParameter` (`recompilation/src/DD_ONLINE/prog/uCharacterEdit.cpp`)
- `uCharacterEdit::randamFace` (`recompilation/src/DD_ONLINE/prog/uCharacterEdit.cpp`)
- `uCharacterEdit::searchDiffEditParam` (`recompilation/src/DD_ONLINE/prog/uCharacterEdit.cpp`)
- `uCharacterEdit::setParlorEditParam` (`recompilation/src/DD_ONLINE/prog/uCharacterEdit.cpp`)
- `uEditSaveLoadFlow::setEditParam` (`recompilation/src/DD_ONLINE/prog/uEditSaveLoadFlow.cpp`)
- `uGUICharaEditPartsWrap::cPartsColorEye::evInputPartsOpen` (`recompilation/src/DD_ONLINE/prog/uGUICharaEditPartsWrap.cpp`)
- `uGUICharacterEdit::evInputEditDefault` (`recompilation/src/DD_ONLINE/prog/uGUICharacterEdit.cpp`)
- `uGUICharacterEdit::getSliderPosFromVal` (`recompilation/src/DD_ONLINE/prog/uGUICharacterEdit.cpp`)
- `uGUICharacterEdit::moveSaveLoad` (`recompilation/src/DD_ONLINE/prog/uGUICharacterEdit.cpp`)
- and 2 more

<!-- data-model:generated end -->

### Statistics

<!-- data-model:statistics begin -->
No value source: the reconstruction's own `load` ran over 610 files of this class, and no value of them is recorded; ddon-extractor's JSON has none of them. Generated from the client's files; do not edit by hand.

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

One file as a JSON document of the client's text dump, with the names the client's own tables give its ids and enum values beside them: [`client/02030004-v2/character_edit/obj/pl/pl000000/edit/preset/body/body_0000_00.edt.json`](/client/02030004-v2/character_edit/obj/pl/pl000000/edit/preset/body/body_0000_00.edt.json).
