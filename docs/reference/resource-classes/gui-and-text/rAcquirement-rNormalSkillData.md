---
status: reconstructed
---

# rAcquirement::rNormalSkillData

One job's core skills: per skill the job points and level it needs, its skill number, icon, index, message, category, the skill it follows and its slot; one file per job *([inferred](../../glossary.md#inferred) from the members and the file names `normal_skill_data_NN`)*.

## At a glance

| | |
| --- | --- |
| Extension | `.nsd` |
| Version | 5: `u32` at 0x0, compared with `getDataVersion()` by `rTbl2<T>::loadRoot`; 5 in 10 of 10 files |
| [DTI](../../glossary.md#dti) id | `0x77ff6b7e` |
| Base chain | `rAcquirement::rNormalSkillData : rTbl2<rAcquirement::cNormalSkillData> : rTbl2Base : cResource : MtObject` |
| Category | [GUI and text](index.md) |
| Header | `recompilation/src/DD_ONLINE/prog/rAcquirement.h` |

## Status

| | |
| --- | --- |
| In scope | yes: no whole-root line in `format-census.txt` |
| Files | 10 loose; 10 archive entries, each with a loose twin |
| [Load and save](../../glossary.md#load-and-save) code | load: out-of-line (`loadData`, `rTbl2<T>::load`, `rTbl2<T>::loadCore`; `loadRoot` inlined); save: absent |
| Load | 10 of 10 |
| Save | own 0; derived 10 of 10 |
| [Status](../../glossary.md#whole) | whole |

## Inner workings

A default [rTbl2](../../formats/rtbl2.md) table: version, record count, then the records. `loadData` (0x63df00, a [recorded body](../../glossary.md#body)) reads each `cNormalSkillData` member by member: `mNeedJp` (0x8, `u32`), `mNeedLv`, `mSkillNo`, `mIconId` (`u16`), then `mIndex`, `mMsgIndex`, `mCategory`, `mPreSkillIndex`, `mSlotNo` (`u8`, 0x12 to 0x16). The class has no `save`; the round trip uses the reconstruction's derived save.

## Sample values

`nativePC/rom/skill/normal_skill_data_01/ui/00_param/skill_ability/normal_skill_data_01.nsd` (173 bytes): 11 records of `rAcquirement::cNormalSkillData` (24 bytes), the first 5 shown. Decoded by the reconstruction's load (the harness's field dump, t663).

| Field | Record 0 | Record 1 | Record 2 | Record 3 | Record 4 |
| --- | --- | --- | --- | --- | --- |
| `mNeedJp` | 0 | 700 | 0 | 1200 | 0 |
| `mNeedLv` | 0 | 9 | 0 | 13 | 0 |
| `mSkillNo` | 0 | 1 | 0 | 2 | 0 |
| `mIconId` | 20 | 20 | 20 | 20 | 20 |
| `mIndex` | 1 | 2 | 3 | 4 | 8 |
| `mMsgIndex` | 0 | 1 | 2 | 3 | 4 |
| `mCategory` | 1 | 1 | 1 | 1 | 2 |
| `mPreSkillIndex` | 0 | 0 | 0 | 3 | 0 |

The first 8 of 9 members. ddon-extractor's JSON agrees on all 99 values compared.

## References

| Direction | Class | Kind |
| --- | --- | --- |
| loaded or held by | [rArchive](../archive-and-container/rArchive.md) | inner: archive entries, 10 loaded by the harness |
| loaded or held by | [rLanguageResIDConverter](../archive-and-container/rLanguageResIDConverter.md) | DTI in files: 9 in `lng_jpn.lrc` |

Part of the [rAcquirement](rAcquirement.md) namespace.

## Algorithms

The rTbl2 family ([rTbl2](../../formats/rtbl2.md)).

## Sample files

| File | Bytes | Folder |
| --- | --- | --- |
| `nativePC/rom/skill/normal_skill_data_01/ui/00_param/skill_ability/normal_skill_data_01.nsd` | 173 | `skill/normal_skill_data_01/ui/00_param/skill_ability` |
| `nativePC/rom/skill/normal_skill_data_04/ui/00_param/skill_ability/normal_skill_data_04.nsd` | 143 | `skill/normal_skill_data_04/ui/00_param/skill_ability` |
| `skill/normal_skill_data_01.arc:ui\00_param\skill_ability\normal_skill_data_01` | 96 packed, 173 unpacked | `skill` |
