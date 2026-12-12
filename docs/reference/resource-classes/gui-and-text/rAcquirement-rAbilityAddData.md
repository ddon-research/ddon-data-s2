---
status: reconstructed
---

# rAcquirement::rAbilityAddData

The levels at which each augment (ability) becomes available: per ability id, a sort category and a list of level records, each the level needed and the job points it costs *([inferred](../../glossary.md#inferred) from the members and the file name `ability_add_data`)*.

## At a glance

| | |
| --- | --- |
| Extension | `.aad` |
| Version | 1: `u32` at 0x0, compared with `getDataVersion()` by `rTbl2<T>::loadRoot`; 1 in 3 of 3 files |
| [DTI](../../glossary.md#dti) id | `0x3ab280a4` |
| [Base chain](../../glossary.md#base-chain) | `rAcquirement::rAbilityAddData : rTbl2<rAcquirement::cAbilityAddData> : rTbl2Base : cResource : MtObject` |
| Category | [GUI and text](index.md) |
| Header | [`recompilation/src/DD_ONLINE/prog/rAcquirement.h`](/recompilation/src/DD_ONLINE/prog/rAcquirement.h) |

## Status

| | |
| --- | --- |
| In scope | yes: no whole-root line in the format [census](../../glossary.md#census) |
| Files | 3 loose; 3 archive entries, each with a loose twin |
| [Load and save](../../glossary.md#load-and-save) code | load: out-of-line (`loadData`, `rTbl2<T>::load`, `rTbl2<T>::loadCore`; `loadRoot` inlined); save: absent |
| Load | 3 of 3 files |
| Save | own 0; derived 3 of 3 [round trips](../../glossary.md#round-trip) |
| [Status](../../glossary.md#whole) | whole |

## Inner workings

A default [rTbl2](../../formats/rtbl2.md) table: version, record count (452 in each file), then the records. `loadData` (0x63e0e0) reads each `cAbilityAddData` with `nDDOIO::readData`: `mId` (0x8, `u16`), `mSortCategory` (0xa, `u8`), then `mLvArray` (0x10) with `readMtArray`, a count and that many `cAbilityLevelData` (`mNeedLv`, `u16`; `mNeedJp`, `u32`). The class has no `save`; the [round trip](../../glossary.md#round-trip) uses the reconstruction's derived save.

## Sample values

`nativePC/rom/ui/uGUICharacter/ui/00_param/skill_ability/ability_add_data.aad` (19,054 bytes): 452 records of `rAcquirement::cAbilityAddData` (48 bytes), the first 5 shown. Decoded by the reconstruction's load (the [harness](../../glossary.md#harness)'s field dump).

| `mId` | `mSortCategory` | `mLvArray` † |
| --- | --- | --- |
| 27 | 0 | [6 entries] |
| 62 | 4 | [6 entries] |
| 82 | 0 | [6 entries] |
| 111 | 5 | [6 entries] |
| 126 | 2 | [6 entries] |

† [ddon-extractor](../../glossary.md#ddon-extractor)'s value: the dump does not print this member's type. ddon-extractor's JSON agrees on all 904 values compared.

## Data model

Each record gives one augment's levels: for the augment `mId` (the ids of [rAbilityData](rAcquirement-rAbilityData.md)), `mLvArray` lists, level by level, the job level needed and the job points it costs (6 levels for the first records). [DWARF](../../glossary.md#dwarf) has no layout record of `rAcquirement::rAbilityAddData`, so this section is written by hand from the member reads of `loadData`.

| Field | Type | Meaning |
| --- | --- | --- |
| `mId` | `u16` | The augment's id, as in `rAbilityData`. |
| `mSortCategory` | `u8` | The category the augment is sorted under. *(inferred: the name)* |
| `mLvArray` | `cAbilityLevelData` array | One entry per level of the augment. |
| `cAbilityLevelData::mNeedLv` | `u16` | The job level needed for the level. *(inferred: the name)* |
| `cAbilityLevelData::mNeedJp` | `u32` | The job points the level costs. *(inferred: the name)* |

## References

| Direction | Class | Kind |
| --- | --- | --- |
| loaded or held by | [rArchive](../archive-and-container/rArchive.md) | inner: archive entries, 3 loaded by the harness |

Part of the [rAcquirement](rAcquirement.md) namespace.

## Algorithms

The [rTbl2](../../glossary.md#rtbl2) family ([rTbl2](../../formats/rtbl2.md)).

## Sample files

| File | Bytes | Folder |
| --- | --- | --- |
| `nativePC/rom/ui/uGUICharacter/ui/00_param/skill_ability/ability_add_data.aad` | 19,054 | `ui/uGUICharacter/ui/00_param/skill_ability` |
| `nativePC/rom/ui/uGUISkill/ui/00_param/skill_ability/ability_add_data.aad` | 19,054 | `ui/uGUISkill/ui/00_param/skill_ability` |
| `ui/uGUICharacter.arc:ui\00_param\skill_ability\ability_add_data` | 2,248 packed, 19,054 unpacked | `ui` |

**See also:** how the game uses this class in [Jobs, skills and abilities](../../../explanation/features/jobs.md).

One file as a JSON document of the client's text dump, with the names the client's own tables give its ids and enum values beside them: [`client/02030004-v2/ui/uGUICharacter/ui/00_param/skill_ability/ability_add_data.aad.json`](/client/02030004-v2/ui/uGUICharacter/ui/00_param/skill_ability/ability_add_data.aad.json).
