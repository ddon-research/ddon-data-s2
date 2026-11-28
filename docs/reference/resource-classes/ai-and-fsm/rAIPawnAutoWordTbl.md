---
status: reconstructed
---

# rAIPawnAutoWordTbl

What a pawn says on its own: each row a situation, the message and sound numbers for each of nine personalities, and the automatic motion that goes with it *(inferred from the members and the file name `talk_w`)*.

## At a glance

| | |
| --- | --- |
| Extension | `.paw` |
| Version | 4: `u32` at 0x0, compared with `getDataVersion()` by `rTbl2<T>::loadRoot`; 4 in the one file |
| DTI id | `0x17cc6507` |
| Base chain | `rAIPawnAutoWordTbl : rTbl2<cAIPawnAutoWordNode> : rTbl2Base : cResource : MtObject` |
| Category | [AI and FSM](index.md) |
| Header | `recompilation/src/DD_ONLINE/prog/rAIPawnAutoWordTbl.h` |

## Status

| | |
| --- | --- |
| In scope | yes: no whole-root line in `format-census.txt` |
| Files | 1 loose; 1 archive entry, with a loose twin |
| Load and save code | load: out-of-line (`loadData`, `rTbl2<T>::load`, `rTbl2<T>::loadCore`; `loadRoot` inlined); save: absent |
| Load | 1 of 1 |
| Save | own 0; derived 1 of 1 |
| Status | whole |

## Inner workings

A default [rTbl2](../../formats/rtbl2.md) table: version, record count (106 in the one file), then the records. `loadData` (0x63f740) reads each `cAIPawnAutoWordNode` as 21 `u32` values:

| Order | Member | Offset | Read |
| --- | --- | --- | --- |
| 1 | `mAutoWordSituationID` | 0x8 | `u32` |
| 2 | `mAutoCommonSituationID` | 0xc | `u32` |
| 3 | `mLinkAutoMotionType` | 0x10 | `u32` |
| 4 | `mPersonalityMsgNos.elems[0..8]` | 0x14 | 9 × `u32` |
| 5 | `mPersonalitySndNos.elems[0..8]` | 0x38 | 9 × `u32` |

The class has no `save`; the round trip uses the reconstruction's derived save.

## Sample values

`nativePC/rom/game_common/pw/talk_w.paw` (8,912 bytes): 106 records of `cAIPawnAutoWordNode` (96 bytes), the first 5 shown. Decoded by the reconstruction's load (the harness's field dump, t663).

| `mAutoWordSituationID` | `mAutoCommonSituationID` | `mLinkAutoMotionType` | `mPersonalityMsgNos` † | `mPersonalitySndNos` † |
| --- | --- | --- | --- | --- |
| 1 | 1 | 1 | [0, 1, 1, 1, …] (9) | [0, 1, 1, 1, …] (9) |
| 2 | 1 | 1 | [0, 2, 2, 2, …] (9) | [0, 2, 2, 2, …] (9) |
| 3 | 1 | 2 | [0, 3, 3, 3, …] (9) | [0, 3, 3, 3, …] (9) |
| 4 | 1 | 2 | [0, 4, 4, 4, …] (9) | [0, 4, 4, 4, …] (9) |
| 5 | 1 | 4 | [0, 5, 5, 5, …] (9) | [0, 5, 5, 5, …] (9) |

† ddon-extractor's value: the dump does not print this member's type. ddon-extractor's JSON agrees on all 318 values compared.

## References

| Direction | Class | Kind |
| --- | --- | --- |
| loaded or held by | [rArchive](../archive-and-container/rArchive.md) | inner: archive entry, loaded by the harness |

The motion table beside it is [rAIPawnAutoMotionTbl](rAIPawnAutoMotionTbl.md).

## Algorithms

The rTbl2 family ([rTbl2](../../formats/rtbl2.md)).

## Sample files

| File | Bytes | Folder |
| --- | --- | --- |
| `nativePC/rom/game_common/pw/talk_w.paw` | 8,912 | `game_common/pw` |
| `game_common.arc:pw\talk_w` | 744 packed, 8,912 unpacked | `.` |

How pawns use this class: [Pawns](../../../explanation/features/pawns.md).
