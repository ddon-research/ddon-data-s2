---
status: reconstructed
---

# rEmEffectTable

The effects attached to an enemy: per entry which effect index and element of its effect provider to play, on which bone and offset, when it syncs and ends, and whether it plays on death *([inferred](../../glossary.md#inferred) from the record fields `mEffectIndexNo`, `mEffectElementNo`, `mBoneNo`, `mOffsetPos`, `mEffectSyncBitNo`, `mEffectEndType`, `mDieNoCall` and the files' folder `obj/em/.../params`)*.

## At a glance

| | |
| --- | --- |
| Extension | `.eef` |
| Version | `cEmEffectTable::DATA_VERSION` 258 (`u16` at 0x4, after the `rTable` magic `TBL\0`) |
| [DTI](../../glossary.md#dti) id | `0x24a96715` |
| [Base chain](../../glossary.md#base-chain) | `rEmEffectTable : rTable : cResource : MtObject` |
| Category | [Effect](index.md) |
| Header | [`recompilation/src/DD_ONLINE/prog/rEmEffectTable.h`](/recompilation/src/DD_ONLINE/prog/rEmEffectTable.h) |

## Status

| | |
| --- | --- |
| In scope | yes: no whole-root line in the format [census](../../glossary.md#census) |
| Files | 141 loose files; 141 archive entries |
| [Load and save](../../glossary.md#load-and-save) code | load: out-of-line; save: out-of-line |
| Load | 141 of 141 files |
| Save | own 141 of 141 |
| [Status](../../glossary.md#whole) | whole |

## Inner workings

An `rTable` table, not an [rTbl2](../../glossary.md#rtbl2) one. `rEmEffectTable::load` (0x1a86ae0) opens an `MtDataReader` and calls `loadData(MtDataReader&)` (0x1a86c80, a [recorded body](../../glossary.md#recorded-body)):

1. `u32` magic, which must equal `rTable::mMagic`, and `u16` version, which must equal `cEmEffectTable::DATA_VERSION`; then a `u16` that is skipped.
2. `u32` record count; per record a new `cEmEffectTable`, read by `loadData(in, pData)` (0x666db0) and added to `mArray`.

Each record holds `mIdx`, `mEffectSyncBitNo`, `mEffectResNo` (`u32`), `mEffectEndType`, `mEffectIndexNo`, `mEffectElementNo` (`s32`), `mBoneNo` (`u32`), `mOffsetPos` (three floats) and `mDieNoCall` (one byte).

`rEmEffectTable::save` (0x1a86b50, a recorded body) opens an `MtDataWriter` and calls `saveData`; the per-record `saveData` (0x666e80, an [approximate body](../../glossary.md#approximate-body)) writes the fields in the same order.

## Data model

An enemy's effect table lists the effects attached to its body: each record a group and element of the enemy's effect provider ([rEffectProvider](rEffectProvider.md)), the bone and offset it shows at, the sync bit that sets it, how it ends and whether it stops once the enemy has died. Its sound counterpart is [rEmSoundTable](../sound/rEmSoundTable.md). 141 files.

<!-- data-model:generated begin -->
The classes `rEmEffectTable` holds its data in: 2 types with 9 fields; of the types, its own code names 2 directly. Generated from the reconstruction's layout records; the *Meaning* and *Places* cells and the text outside this block are written by hand, the rest is not edited by hand.

```mermaid
--8<-- "diagrams/data-model-rEmEffectTable.mmd"
```

Green: game classes, the resource class and the classes its data is held in; blue: the MT framework; amber: the other resources a member names. A hollow arrow points from a class to its base; a filled diamond marks a member the class holds by value, a plain arrow a pointer member (the members' names on the arrow); a dashed arrow a kind the class's own code creates.

### The kinds of data

| Kind | Places | Bases | Fields |
| --- | --- | --- | --- |
| [`cEmEffectTable`](../../data-classes/effect/cEmEffectTable.md) | One effect an enemy shows: which group and element of its effect provider, on which bone and offset, when it syncs and ends, and whether it shows after death. | `MtObject` | 9 |
| `rEmEffectTable::MyDTI` | The class's run-time type record ([DTI](../../glossary.md#dti)); it holds no data. | `MtDTI` | 0 |

### Fields of `rEmEffectTable`

No data members.

### Nested types

#### `rEmEffectTable::MyDTI`

A class of 56 bytes (0x38); bases `MtDTI`.

No data members.

### Types reached

| Type | Fields | Size | Page |
| --- | --- | --- | --- |
| `cEmEffectTable` | 9 | 64 | [`cEmEffectTable`](../../data-classes/effect/cEmEffectTable.md) |

### Readers

- `cpEnemyEffect::playEffect` (`recompilation/src/DD_ONLINE/prog/cpEnemyEffect.cpp`)
- `cpEnemyEffect::playEffectResTableIdx` (`recompilation/src/DD_ONLINE/prog/cpEnemyEffect.cpp`)
- `cpEnemyEffect::setResource` (`recompilation/src/DD_ONLINE/prog/cpEnemyEffect.cpp`)
- `uEnemy::setResource` (`recompilation/src/DD_ONLINE/prog/uEnemy.cpp`)

<!-- data-model:generated end -->

### Statistics

<!-- data-model:statistics begin -->
No value source: the reconstruction's own `load` ran over 141 files of this class, and no value of them is recorded; ddon-extractor's JSON has none of them. Generated from the client's files; do not edit by hand.

<!-- data-model:statistics end -->

## References

| Direction | Class | Kind |
| --- | --- | --- |
| named by | [rArchiveListArray](../archive-and-container/rArchiveListArray.md), [rLanguageResIDConverter](../archive-and-container/rLanguageResIDConverter.md) | 17 and 105 DTI ids |
| held by | [rArchive](../archive-and-container/rArchive.md) | entries of the enemies' `.arc` |

## Sample files

| File | Bytes | Folder |
| --- | --- | --- |
| `nativePC/rom/EM/EM010105/obj/em/em010105/params/em010105.eef` | 53 | `EM/EM010105/obj/em/em010105/params` |
| `nativePC/rom/EM/EM015017/obj/em/em015017/params/em015017.eef` | 12 | `EM/EM015017/obj/em/em015017/params` |
| `EM/EM010105.arc:obj\em\em010105\params\em010105` | 32 packed, 53 unpacked | `nativePC/rom/EM` |

One file as a JSON document of the client's text dump, with the names the client's own tables give its ids and enum values beside them: [`client/02030004-v2/EM/EM010105/obj/em/em010105/params/em010105.eef.json`](/client/02030004-v2/EM/EM010105/obj/em/em010105/params/em010105.eef.json).
