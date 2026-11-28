---
status: reconstructed
---

# rTargetCursorOffset

Where the lock-on cursor sits on each enemy: per id, the joint it follows and an offset from that joint *([inferred](../../glossary.md#inferred) from the members and the file name `emTargetCursorOfs` in `ui/01_hud`)*.

## At a glance

| | |
| --- | --- |
| Extension | `.tco` |
| Version | 272: `u32` at 0x0, compared with `getDataVersion()` by `rTbl2<T>::loadRoot`; 272 in the one file |
| [DTI](../../glossary.md#dti) id | `0x5fc0f1e5` |
| [Base chain](../../glossary.md#base-chain) | `rTargetCursorOffset : rTbl2<cTargetCursorOffset> : rTbl2Base : cResource : MtObject` |
| Category | [GUI and text](index.md) |
| Header | `recompilation/src/DD_ONLINE/prog/rTargetCursorOffset.h` |

## Status

| | |
| --- | --- |
| In scope | yes: no whole-root line in `format-census.txt` |
| Files | 1 loose; 1 archive entry, with a loose twin |
| [Load and save](../../glossary.md#load-and-save) code | load: out-of-line (`loadData`, `rTbl2<T>::load`, `rTbl2<T>::loadCore`; `loadRoot` inlined); save: absent |
| Load | 1 of 1 |
| Save | own 0; derived 1 of 1 |
| [Status](../../glossary.md#whole) | whole |

## Inner workings

A default [rTbl2](../../formats/rtbl2.md) table: version, record count (379), then the records. `loadData` (0x712d60) reads each `cTargetCursorOffset`: `mId` (`u32`), `mJointNo` (`s32`) and `mOffsetFromJoint` (`readV3`, an `MtVector3`). The class has no `save`; the [round trip](../../glossary.md#round-trip) uses the reconstruction's derived save.

## Sample values

`nativePC/rom/ui/gui_cmn/ui/01_hud/emTargetCursorOfs.tco` (7,588 bytes): 379 records of `cTargetCursorOffset` (32 bytes), the first 5 shown. Decoded by the reconstruction's load (the [harness](../../glossary.md#harness)'s field dump, t663).

| `mId` | `mJointNo` | `mOffsetFromJoint` † |
| --- | --- | --- |
| 10100 | 4 | {X: 0, Y: 60, Z: 0} |
| 10101 | 4 | {X: 0, Y: 60, Z: 0} |
| 10102 | 4 | {X: 0, Y: 60, Z: 0} |
| 10103 | 4 | {X: 0, Y: 60, Z: 0} |
| 10104 | 4 | {X: 0, Y: 60, Z: 0} |

† [ddon-extractor](../../glossary.md#ddon-extractor)'s value: the dump does not print this member's type. ddon-extractor's JSON agrees on all 379 values compared.

## Data model

Where the lock-on cursor appears on each enemy: a joint and an offset from it, for 379 enemies. The id is the enemy's number written in decimal digits that read as the hex model name: 10100 is `em010100`, a Goblin.

<!-- data-model:generated begin -->
The classes `rTargetCursorOffset` holds its data in, from the DWARF layout records: 3 types with 3 fields, 2 of them created by its own code. This block is generated (`cargo xtask data-model`); the *Meaning* and *Places* cells and the text outside it are written by hand.

```mermaid
--8<-- "diagrams/data-model-rTargetCursorOffset.mmd"
```

Green: game classes, the resource class and the classes its data is held in; blue: the MT framework; amber: the other resources a member names. A hollow arrow points from a class to its base; a filled diamond marks a member the class holds by value, a plain arrow a pointer member (the members' names on the arrow); a dashed arrow a kind the class's own code creates.

### The kinds of data

| Kind | Places | Bases | Fields |
| --- | --- | --- | --- |
| [`cTargetCursorOffset`](../../data-classes/gui-and-text/cTargetCursorOffset.md) | Where the lock-on cursor sits on one enemy. *(inferred)* | `cUIResource` | 3 |
| `rTargetCursorOffset::MyDTI` | The run-time type record; no data. | `MtDTI` | 0 |

### Fields of `rTargetCursorOffset`

No data members.

### Nested types

#### `rTargetCursorOffset::MyDTI`

A class of 56 bytes (0x38); bases `MtDTI`.

No data members.

### Types reached

| Type | Fields | Size | Page |
| --- | --- | --- | --- |
| `cTargetCursorOffset` | 3 | 32 | [`cTargetCursorOffset`](../../data-classes/gui-and-text/cTargetCursorOffset.md) |
| `cUIResource` | 0 | 8 | [`cUIResource`](../../data-classes/shared/cUIResource.md) |

### Readers

- `allocData` (`shared/rTbl2.cpp`)
- `cTargetCursorOffset::MyDTI::newInstance` (`rTargetCursorOffset/rTargetCursorOffset.cpp`)
- `cUIResource::MyDTI::newInstance` (`shared/cUIObject.cpp`)
- `deleteData` (`shared/rTbl2.cpp`)
- `getData` (`rTargetCursorOffset/rTargetCursorOffset.cpp`)
- `getDataNum` (`rTargetCursorOffset/rTargetCursorOffset.cpp`)
- `load` (`rTargetCursorOffset/rTargetCursorOffset.cpp`)
- `loadCore` (`rTargetCursorOffset/rTargetCursorOffset.cpp`)
- `save` (`derived/rTargetCursorOffset.save.cpp`)
- `~rTbl2` (`rTargetCursorOffset/rTargetCursorOffset.cpp`)

<!-- data-model:generated end -->

### Statistics

<!-- data-model:statistics begin -->
<!-- data-model:statistics end -->

## References

| Direction | Class | Kind |
| --- | --- | --- |
| loaded or held by | [rArchive](../archive-and-container/rArchive.md) | inner: archive entry, loaded by the harness |

## Sample files

| File | Bytes | Folder |
| --- | --- | --- |
| `nativePC/rom/ui/gui_cmn/ui/01_hud/emTargetCursorOfs.tco` | 7,588 | `ui/gui_cmn/ui/01_hud` |
| `ui/gui_cmn.arc:ui\01_hud\emTargetCursorOfs` | 1,144 packed, 7,588 unpacked | `ui` |
