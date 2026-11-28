---
status: reconstructed
---

# rAIPawnOrder

The orders a player can give pawns: each row an order id, type, group and category, the frames it stays enabled, and the action it triggers or cancels *(inferred from the members and the file name `pw_odr`)*.

## At a glance

| | |
| --- | --- |
| Extension | `.pao` |
| Version | 15: `u32` at 0x0, compared with `getDataVersion()` by `rTbl2<T>::loadRoot`; 15 in the one file |
| DTI id | `0x3edae6e3` |
| Base chain | `rAIPawnOrder : rTbl2<cAIPawnOrderParam> : rTbl2Base : cResource : MtObject` |
| Category | [AI and FSM](index.md) |
| Header | `recompilation/src/DD_ONLINE/prog/rAIPawnOrder.h` |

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

An [rTbl2](../../formats/rtbl2.md) table; `loadCore` (0x6402a0) hands over to the default `rTbl2<T>::loadCore` (count 43 in the one file). `loadData` (0x640350) reads each `cAIPawnOrderParam` in this order: `mID`, `mOrderType`, `mOrderGroup`, `mOrderCategory` (`u32`), `mEnableFrame` (`f32`), `mOrderAttrFlag`, then `mOrderSpID` (the file order swaps these two against the member order), `mOrderAttrActID`, `mOrderAttrActGroup` (a word count and the words of a `cAIPawnActionGroupFlag`) and `mActionCancelFlag`. The class has no `save`; the round trip uses the reconstruction's derived save.

## References

| Direction | Class | Kind |
| --- | --- | --- |
| loaded or held by | `rArchive` ([Archive and container](../archive-and-container/index.md)) | inner: archive entry, loaded by the harness |

## Algorithms

The rTbl2 family ([rTbl2](../../formats/rtbl2.md)).

## Sample files

| File | Bytes | Folder |
| --- | --- | --- |
| `nativePC/rom/game_common/pw/pw_odr.pao` | 2,416 | `game_common/pw` |
| `game_common.arc:pw\pw_odr` | 456 packed, 2,416 unpacked | `.` |
