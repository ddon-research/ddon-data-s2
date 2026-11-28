---
status: reconstructed
---

# rEmSoundTable

The sounds attached to an enemy: per entry which sound resource and number to play, on which bone and offset, how it is requested and attached, and whether it plays on death *([inferred](../../glossary.md#inferred) from the record fields `mSoundResNo`, `mSoundNo`, `mBoneNo`, `mOffsetPos`, `mRequestType`, `mAttachFlag`, `mDieIsNoCall` and the files' folder `obj/em/.../params`)*.

## At a glance

| | |
| --- | --- |
| Extension | `.esn` |
| Version | 261 (`u32` at 0x0, the [rTbl2](../../glossary.md#rtbl2) version) |
| [DTI](../../glossary.md#dti) id | `0x15ccaa0c` |
| [Base chain](../../glossary.md#base-chain) | `rEmSoundTable : rTbl2Base : cResource : MtObject` |
| Category | [Sound](index.md) |
| Header | `recompilation/src/DD_ONLINE/prog/rEmSoundTable.h` |

## Status

| | |
| --- | --- |
| In scope | yes: no layout difference recorded |
| Files | 126 loose files; 126 archive entries |
| [Load and save](../../glossary.md#load-and-save) code | load: out of line; save: absent (only `cResource::save`) |
| Load | 126 of 126 files |
| Save | derived 126 of 126 (an inverted derived save) |
| [Status](../../glossary.md#whole) | whole |

## Inner workings

An [rTbl2](../../formats/rtbl2.md) table of `cEmSoundTable` records, read by `rTbl2<cEmSoundTable>::load` (0x1a889c0) and `loadCore` (0x1a88ad0). `rEmSoundTable::loadData` (0x669d30) reads per record `mIdx`, `mSoundResNo`, `mSoundNo`, `mAttachFlag`, `mRequestType` (`u32`), `mBoneNo` (`s32`), `mOffsetPos` (three floats) and `mDieIsNoCall`. Its effect counterpart is [rEmEffectTable](../effect/rEmEffectTable.md).

## Sample values

`nativePC/rom/EM/EM010211/obj/em/em010211/params/em010211.esn` (76 bytes): 2 records of `cEmSoundTable` (64 bytes). Decoded by the reconstruction's load (the [harness](../../glossary.md#harness)'s field dump, t663).

| `mIdx` | `mDieIsNoCall` | `mSoundResNo` | `mSoundNo` | `mAttachFlag` | `mRequestType` | `mBoneNo` | `mOffsetPos` † |
| --- | --- | --- | --- | --- | --- | --- | --- |
| 1 | true | 0 | 360 | true | 0 | 2 | {X: 0, Y: 0, Z: 0} |
| 2 | false | 0 | 370 | true | 0 | 2 | {X: 0, Y: 0, Z: 0} |

† [ddon-extractor](../../glossary.md#ddon-extractor)'s value: the dump does not print this member's type. ddon-extractor's JSON agrees on all 14 values compared.

## Data model

An enemy's sound table lists the sounds attached to its body: each `cEmSoundTable` a sound number, the bone it plays at with an offset, whether it follows the bone and whether it stops once the enemy has died. 243 records over 126 enemies; the sound numbers (100 to 602, mostly 501) are request numbers of the enemy's sound requests *(inferred from the names)*. Its effect counterpart is [rEmEffectTable](../effect/rEmEffectTable.md).

<!-- data-model:generated begin -->
The classes `rEmSoundTable` holds its data in, from the DWARF layout records: 2 types with 8 fields, 2 of them created by its own code. This block is generated (`cargo xtask data-model`); the *Meaning* and *Places* cells and the text outside it are written by hand.

```mermaid
--8<-- "diagrams/data-model-rEmSoundTable.mmd"
```

Green: game classes, the resource class and the classes its data is held in; blue: the MT framework; amber: the other resources a member names. A hollow arrow points from a class to its base; a filled diamond marks a member the class holds by value, a plain arrow a pointer member (the members' names on the arrow); a dashed arrow a kind the class's own code creates.

### The kinds of data

| Kind | Places | Bases | Fields |
| --- | --- | --- | --- |
| [`cEmSoundTable`](../../data-classes/sound/cEmSoundTable.md) | One sound an enemy plays: which sound number, on which bone and offset, whether it follows the bone and whether it plays on death; 243 over 126 files. | `MtObject` | 8 |
| `rEmSoundTable::MyDTI` | The class's run-time type record ([DTI](../../glossary.md#dti)); it holds no data. | `MtDTI` | 0 |

### Fields of `rEmSoundTable`

No data members.

### Nested types

#### `rEmSoundTable::MyDTI`

A class of 56 bytes (0x38); bases `MtDTI`.

No data members.

### Types reached

| Type | Fields | Size | Page |
| --- | --- | --- | --- |
| `cEmSoundTable` | 8 | 64 | [`cEmSoundTable`](../../data-classes/sound/cEmSoundTable.md) |

### Readers

- `allocData` (`shared/rTbl2.cpp`)
- `cEmSoundTable::MyDTI::newInstance` (`rEmSoundTable/rEmSoundTable.cpp`)
- `cpEnemySound::playSound` (`shared/cpEnemySound.cpp`)
- `cpEnemySound::playSoundIdx` (`shared/cpEnemySound.cpp`)
- `cpEnemySound::setResource` (`shared/cpEnemySound.cpp`)
- `deleteData` (`shared/rTbl2.cpp`)
- `getData` (`rEmSoundTable/rEmSoundTable.cpp`)
- `getDataNum` (`rEmSoundTable/rEmSoundTable.cpp`)
- `load` (`rEmSoundTable/rEmSoundTable.cpp`)
- `loadCore` (`rEmSoundTable/rEmSoundTable.cpp`)
- `save` (`derived/rEmSoundTable.save.cpp`)
- `~rTbl2` (`rEmSoundTable/rEmSoundTable.cpp`)

<!-- data-model:generated end -->

### Statistics

<!-- data-model:statistics begin -->
<!-- data-model:statistics end -->

## References

| Direction | Class | Kind |
| --- | --- | --- |
| named by | [rArchiveListArray](../archive-and-container/rArchiveListArray.md), [rLanguageResIDConverter](../archive-and-container/rLanguageResIDConverter.md) | 16 and 103 DTI ids |
| held by | [rArchive](../../formats/archive.md) | entries of the enemies' `.arc` |

## Sample files

| File | Bytes | Folder |
| --- | --- | --- |
| `nativePC/rom/EM/EM010211/obj/em/em010211/params/em010211.esn` | 76 | `EM/EM010211/obj/em/em010211/params` |
| `nativePC/rom/EM/EM015104/obj/em/em015104/params/em015104.esn` | 314 | `EM/EM015104/obj/em/em015104/params` |
| `EM/EM010211.arc:obj\em\em010211\params\em010211` | 40 packed, 76 unpacked | `nativePC/rom/EM` |
