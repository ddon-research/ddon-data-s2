---
status: reconstructed
---

# rTargetCursorOffset

Where the lock-on cursor sits on each enemy: per id, the joint it follows and an offset from that joint *(inferred from the members and the file name `emTargetCursorOfs` in `ui/01_hud`)*.

## At a glance

| | |
| --- | --- |
| Extension | `.tco` |
| Version | 272: `u32` at 0x0, compared with `getDataVersion()` by `rTbl2<T>::loadRoot`; 272 in the one file |
| DTI id | `0x5fc0f1e5` |
| Base chain | `rTargetCursorOffset : rTbl2<cTargetCursorOffset> : rTbl2Base : cResource : MtObject` |
| Category | [GUI and text](index.md) |
| Header | `recompilation/src/DD_ONLINE/prog/rTargetCursorOffset.h` |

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

A default [rTbl2](../../formats/rtbl2.md) table: version, record count (379), then the records. `loadData` (0x712d60) reads each `cTargetCursorOffset`: `mId` (`u32`), `mJointNo` (`s32`) and `mOffsetFromJoint` (`readV3`, an `MtVector3`). The class has no `save`; the round trip uses the reconstruction's derived save.

## Sample values

`nativePC/rom/ui/gui_cmn/ui/01_hud/emTargetCursorOfs.tco` (7,588 bytes): 379 records of `cTargetCursorOffset` (32 bytes), the first 5 shown. Decoded by the reconstruction's load (the harness's field dump, t663).

| `mId` | `mJointNo` | `mOffsetFromJoint` † |
| --- | --- | --- |
| 10100 | 4 | {X: 0, Y: 60, Z: 0} |
| 10101 | 4 | {X: 0, Y: 60, Z: 0} |
| 10102 | 4 | {X: 0, Y: 60, Z: 0} |
| 10103 | 4 | {X: 0, Y: 60, Z: 0} |
| 10104 | 4 | {X: 0, Y: 60, Z: 0} |

† ddon-extractor's value: the dump does not print this member's type. ddon-extractor's JSON agrees on all 379 values compared.

## References

| Direction | Class | Kind |
| --- | --- | --- |
| loaded or held by | [rArchive](../archive-and-container/rArchive.md) | inner: archive entry, loaded by the harness |

## Sample files

| File | Bytes | Folder |
| --- | --- | --- |
| `nativePC/rom/ui/gui_cmn/ui/01_hud/emTargetCursorOfs.tco` | 7,588 | `ui/gui_cmn/ui/01_hud` |
| `ui/gui_cmn.arc:ui\01_hud\emTargetCursorOfs` | 1,144 packed, 7,588 unpacked | `ui` |
