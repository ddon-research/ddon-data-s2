---
status: reconstructed
---

# rScenario

A [stage](../../glossary.md#stage)'s scripted scenario objects, such as its doors and its state machines, stored as an [XFS](../../glossary.md#xfs) object database *([inferred](../../glossary.md#inferred) from the file names `st0100_door_00.sce`, `st0210_fsm.sce` and their folder `scr/<stage>/etc`)*.

## At a glance

| | |
| --- | --- |
| Extension | `.sce` |
| Version | 6, the XFS minor version (`u16` at 0x6); the load passes 6 as a literal |
| [DTI](../../glossary.md#dti) id | `0x65b275e5` |
| [Base chain](../../glossary.md#base-chain) | `rScenario : cResource : MtObject` |
| Category | [Event and camera](index.md) |
| Header | `recompilation/src/DD_ONLINE/prog/rScenario.h` |

## Status

| | |
| --- | --- |
| In scope | yes: the host translates the PC layout at staging (32-bit XFS, `xfs::to_ps4`) |
| Files | 232 loose files; 232 archive entries, each with a loose twin |
| [Load and save](../../glossary.md#load-and-save) code | load: out of line; save: out of line |
| Load | 232 of 232 files |
| Save | own 5, derived 232 of 232 |
| [Status](../../glossary.md#whole) | whole |

## Inner workings

`rScenario::load` (0x6f7f40) deserializes the [XFS](../../formats/xfs.md) database into `this` with an `MtSerializer` (64 KiB), version 6, `MODE_STATE`. `rScenario::save` (0x6f7fd0) serializes `this` as version 6 with no DTI and returns true whatever the serializer returns. Both bodies are proven.

## Sample values

`nativePC/rom/stage/st0100/st0100_00/scr/st0100/etc/st0100_door_00.sce` (1,560 bytes): 1 record in the extractor's `Array` list. Decoded by [ddon-extractor](../../glossary.md#ddon-extractor)'s JSON export: the [harness](../../glossary.md#harness)'s field dump does not cover this file, so the columns are the extractor's names, not the layout's members.

| Field | Record 0 |
| --- | --- |
| `Arg` | {PosNo: 1, StageName: {…}, StageNo: 200} |
| `Index` | 0 |
| `Param` | {BootType: 4, BootTypeName: "SCENARIO_BOOT_TRIGGER", CheckType: 0, CheckTypeName: "SCENARIO_CHECK_OR", …} |
| `Shape` | {AngleFlag: false, CheckAngle: 0, CheckRange: 0, CheckToward: 0, …} |

## Data model

A scenario file holds a stage's trigger areas, as an XFS object database of `cScenarioData` records: each an area shape, its parameters and an argument, such as a door's jump to another stage and start position or the state machines a script area boots. The scenario system copies each record into a live area when the stage loads. [Events, cutscenes and the scenario](../../../explanation/features/events.md) explains how a scenario area starts an event.

<!-- data-model:generated begin -->
The classes `rScenario` holds its data in, from the DWARF layout records: 1 type with 0 fields, 1 of them created by its own code. This block is generated (`cargo xtask data-model`); the *Meaning* and *Places* cells and the text outside it are written by hand.

```mermaid
--8<-- "diagrams/data-model-rScenario.mmd"
```

Green: game classes, the resource class and the classes its data is held in; blue: the MT framework; amber: the other resources a member names. A hollow arrow points from a class to its base; a filled diamond marks a member the class holds by value, a plain arrow a pointer member (the members' names on the arrow); a dashed arrow a kind the class's own code creates.

### The kinds of data

| Kind | Places | Bases | Fields |
| --- | --- | --- | --- |
| `rScenario::MyDTI` | The class's run-time type record ([DTI](../../glossary.md#dti)); it holds no data. | `MtDTI` | 0 |

### Fields of `rScenario`

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x70 | `mArray` | `MtArray` | 32 | The stage's scenario records, an `MtArray` of `cScenarioData` objects (a parameter block, an area shape, an argument such as an area jump or a script to boot, and an index), deserialized from the XFS data; `sScenario::addData` copies each into a `cScenario`. |

### Nested types

#### `rScenario::MyDTI`

A class of 56 bytes (0x38); bases `MtDTI`.

No data members.

### Readers

- `sScenario::addResource` (`shared/sScenario.cpp`)
- `sScenario::addResourceField` (`shared/sScenario.cpp`)
- `save` (`derived/rScenario.save.cpp`)

<!-- data-model:generated end -->

### Statistics

<!-- data-model:statistics begin -->
<!-- data-model:statistics end -->

## References

| Direction | Class | Kind |
| --- | --- | --- |
| named by | [rArchiveListArray](../archive-and-container/rArchiveListArray.md) | 23 DTI ids in 12 of 24 sampled `.ala` |
| named by | [rLanguageResIDConverter](../archive-and-container/rLanguageResIDConverter.md) | 154 DTI ids in `lng_jpn.lrc` |
| held by | [rArchive](../../formats/archive.md) | entries of the stages' `.arc` |

## Layout differences

The PC files are 32-bit XFS databases; the host widens them with `xfs::to_ps4` at staging ([XFS, PS4 and PC](../../formats/xfs.md#ps4-and-pc)).

## Sample files

| File | Bytes | Folder |
| --- | --- | --- |
| `nativePC/rom/stage/st0100/st0100_00/scr/st0100/etc/st0100_door_00.sce` | 1,560 | `stage/st0100/st0100_00/scr/st0100/etc` |
| `nativePC/rom/stage/st0210/st0210/scr/st0210/etc/st0210_fsm.sce` | 1,579 | `stage/st0210/st0210/scr/st0210/etc` |
| `stage/st0100/st0100_00.arc:scr\st0100\etc\st0100_fsm_00` | 3,784 packed, 13,297 unpacked | `nativePC/rom/stage/st0100` |
