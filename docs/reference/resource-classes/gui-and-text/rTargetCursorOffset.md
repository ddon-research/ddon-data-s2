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
| Header | [`recompilation/src/DD_ONLINE/prog/rTargetCursorOffset.h`](/recompilation/src/DD_ONLINE/prog/rTargetCursorOffset.h) |

## Status

| | |
| --- | --- |
| In scope | yes: no whole-root line in the format [census](../../glossary.md#census) |
| Files | 1 loose; 1 archive entry, with a loose twin |
| [Load and save](../../glossary.md#load-and-save) code | load: out-of-line (`loadData`, `rTbl2<T>::load`, `rTbl2<T>::loadCore`; `loadRoot` inlined); save: absent |
| Load | 1 of 1 file |
| Save | own 0; derived 1 of 1 [round trips](../../glossary.md#round-trip) |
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
The classes `rTargetCursorOffset` holds its data in, from the DWARF layout records: 3 types with 3 fields, 2 of them created by its own code. Generated from the client's files; the *Meaning* and *Places* cells and the text outside this block are written by hand, the rest is not edited by hand.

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
From the reconstruction's own `load`, run over the client's files: 379 records of `cTargetCursorOffset` in 1 file. Generated from the client's files; do not edit by hand.

ddon-extractor's JSON agrees on all 379 values compared in 1 file.

#### Records per file

| Files | Records | Fewest | Median | Most |
| --- | --- | --- | --- | --- |
| 1 | 379 | 379 | 379 | 379 |

#### Records by path

Each run of digits is `#`.

| Path | Files | Records |
| --- | --- | --- |
| `nativePC/rom/ui/gui_cmn/ui/#_hud/*.tco` | 1 | 379 |

#### Field values

| Field | Offset | Values | Distinct | Least | Greatest | Commonest |
| --- | --- | --- | --- | --- | --- | --- |
| `mId` | 0x8 | 379 | 379 | `10100` | `100104` | `100104` (1), `10100` (1), `10101` (1) |
| `mJointNo` | 0xc | 379 | 14 | `0` | `210` | `4` (284), `145` (39), `0` (20) |

#### Decoded sample

The hand-written [Sample values](#sample-values) section shows `nativePC/rom/ui/gui_cmn/ui/01_hud/emTargetCursorOfs.tco`.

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
