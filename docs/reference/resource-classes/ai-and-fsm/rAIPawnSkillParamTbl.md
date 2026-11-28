---
status: reconstructed
---

# rAIPawnSkillParamTbl

When a pawn may use a skill: per job and action, the normal skill id, the horizontal and vertical ranges, the input it sends and the conditions that enable it *(inferred from the members and the file name `pw_skl_prm`)*.

## At a glance

| | |
| --- | --- |
| Extension | `.aps` |
| Version | 6: `u32` at 0x0, compared with `getDataVersion()` by `rTbl2<T>::loadRoot`; 6 in the one file |
| DTI id | `0x369bc4b5` |
| Base chain | `rAIPawnSkillParamTbl : rTbl2<cAIPawnSkillParamNode> : rTbl2Base : cResource : MtObject` |
| Category | [AI and FSM](index.md) |
| Header | `recompilation/src/DD_ONLINE/prog/rAIPawnSkillParam.h` |

## Status

| | |
| --- | --- |
| In scope | yes: no whole-root line in `format-census.txt` |
| Files | 1 loose; 1 archive entry, with a loose twin |
| Load and save code | load: out-of-line (`loadCore`, `loadData`, `rTbl2<T>::load`; `loadRoot` inlined); save: absent |
| Load | 1 of 1 |
| Save | own 0; derived 1 of 1 |
| Status | whole |

## Inner workings

An [rTbl2](../../formats/rtbl2.md) table. After the version, `loadCore` (0x640ae0) reads one more `u32` (named `magic` in DWARF) and calls the default `rTbl2<T>::loadCore`. `loadData` (0x1a73050) calls the record's own `cAIPawnSkillParamNode::load`, which fills `mJob`, `mActNo`, `mNormalSkillId` (`s32`), `mSkillRange` (`stSkillRangeXZY`: max and min range in XZ and in Y, `f32`), `mInputInfo`, `mInputInfoReady`, `mAIPawnSkillParamFlag` and `mSkillOcd` (`cAIPawnOcdArray`). The class has no `save`; the round trip uses the reconstruction's derived save.

## Sample values

`nativePC/rom/game_common/pw/pw_skl_prm.aps` (24,852 bytes): 230 records of `cAIPawnSkillParamNode` (112 bytes), the first 5 shown. Decoded by the reconstruction's load (the harness's field dump, t663).

| `mJob` | `mActNo` | `mNormalSkillId` | `mInputInfo` | `mInputInfoReady` | `mAIPawnSkillParamFlag` † | `mSkillOcd` † |
| --- | --- | --- | --- | --- | --- | --- |
| 255 | -1 | 255 | 0 | 0 | [0] | [0, 0, 0, 0, …] (16) |
| 255 | 0 | 255 | 0 | 0 | [0] | [0, 0, 0, 0, …] (16) |
| 255 | 11 | 255 | 4 | 0 | [0] | [0, 0, 0, 0, …] (16) |
| 255 | 195 | 255 | 8 | 0 | [0] | [0, 0, 0, 0, …] (16) |
| 255 | 13 | 255 | 12 | 0 | [0] | [0, 0, 0, 0, …] (16) |

† ddon-extractor's value: the dump does not print this member's type. 1 member the dump does not print and the extractor does not name is left out. ddon-extractor's JSON agrees on all 1,150 values compared.

## References

| Direction | Class | Kind |
| --- | --- | --- |
| loaded or held by | [rArchive](../archive-and-container/rArchive.md) | inner: archive entry, loaded by the harness |

## Algorithms

The rTbl2 family ([rTbl2](../../formats/rtbl2.md)).

## Sample files

| File | Bytes | Folder |
| --- | --- | --- |
| `nativePC/rom/game_common/pw/pw_skl_prm.aps` | 24,852 | `game_common/pw` |
| `game_common.arc:pw\pw_skl_prm` | 1,864 packed, 24,852 unpacked | `.` |
