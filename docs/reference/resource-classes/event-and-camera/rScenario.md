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
| Header | [`recompilation/src/DD_ONLINE/prog/rScenario.h`](/recompilation/src/DD_ONLINE/prog/rScenario.h) |

## Status

| | |
| --- | --- |
| In scope | yes: the host translates the PC layout at staging (32-bit XFS, `xfs::to_ps4`) |
| Files | 232 loose files; 232 archive entries, each with a loose twin |
| [Load and save](../../glossary.md#load-and-save) code | load: out-of-line; save: out-of-line |
| Load | 232 of 232 files |
| Save | own 5,; derived 232 of 232 |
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
The classes `rScenario` holds its data in: 1 type with 0 fields; of the types, its own code names 1 directly. Generated from the reconstruction's layout records; the *Meaning* and *Places* cells and the text outside this block are written by hand, the rest is not edited by hand.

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

- `aStage::loadScenarioResource` (`recompilation/src/DD_ONLINE/prog/aStage.cpp`)
- `sScenario::addResource` (`recompilation/src/DD_ONLINE/prog/sScenario.cpp`)
- `sScenario::addResourceField` (`recompilation/src/DD_ONLINE/prog/sScenario.cpp`)
- the reconstruction's [derived save](../../glossary.md#derived-save) of `rScenario`, which the export leaves out
- `uStageJointMdl::loadResource` (`recompilation/src/DD_ONLINE/prog/uStageJoint.cpp`)

<!-- data-model:generated end -->

### Statistics

<!-- data-model:statistics begin -->
From ddon-extractor's JSON, which only corroborates: its own key names, not DWARF's, and its own decoders (no value of these files is recorded from the reconstruction's own `load`): 436 records in 232 files. The values below are the extractor's reading, which the reconstruction does not confirm: where its decoder slips, they are not the class's values. Generated from the client's files; do not edit by hand.

#### Records per file

| Files | Records | Fewest | Median | Most |
| --- | --- | --- | --- | --- |
| 232 | 436 | 0 | 1 | 34 |

#### Records by path

Each run of digits is `#`.

| Path | Files | Records |
| --- | --- | --- |
| `nativePC/rom/stage/st#/st#/scr/st#/etc/*.sce` | 164 | 284 |
| `nativePC/rom/stage/st#/st#_#/scr/st#/etc/*.sce` | 68 | 152 |

#### Field values

| Field | Offset | Values | Distinct | Least | Greatest | Commonest |
| --- | --- | --- | --- | --- | --- | --- |
| `Arg.PosNo` |  | 131 | 70 | `0` | `167` | `0` (24), `1` (13), `2` (4) |
| `Arg.StageName.En` |  | 129 | 21 |  |  | `"Lestania"` (83), `"The White Dragon Temple"` (13), `"Dreed Castle"` (8) |
| `Arg.StageName.Jp` |  | 129 | 21 |  |  | `"Lestania"` (83), `"The White Dragon Temple"` (13), `"Dreed Castle"` (8) |
| `Arg.StageNo` |  | 131 | 22 | `0` | `851` | `100` (83), `200` (13), `403` (8) |
| `Index` |  | 436 | 81 | `-1` | `79` | `-1` (284), `0` (11), `1` (9) |
| `Param.BootType` |  | 436 | 5 | `0` | `6` | `3` (280), `4` (151), `0` (3) |
| `Param.BootTypeName` |  | 436 | 5 |  |  | `"SCENARIO_BOOT_ONCE"` (280), `"SCENARIO_BOOT_TRIGGER"` (151), `"SCENARIO_BOOT_NO_AREA"` (3) |
| `Param.CheckType` |  | 436 | 1 | `0` | `0` | `0` (436) |
| `Param.CheckTypeName` |  | 436 | 1 |  |  | `"SCENARIO_CHECK_OR"` (436) |
| `Param.DetectAttr` |  | 436 | 2 | `1` | `16` | `1` (433), `16` (3) |
| `Param.Priority` |  | 436 | 1 | `4` | `4` | `4` (436) |
| `Param.Status` |  | 436 | 2 | `0` | `4` | `0` (429), `4` (7) |
| `Param.StatusType` |  | 436 | 2 |  |  | `["SCENARIO_STATUS_NONE"]` (429), `["SCENARIO_STATUS_SLEEP"]` (7) |
| `Param.TaskType` |  | 436 | 3 | `1` | `5` | `2` (302), `1` (131), `5` (3) |
| `Param.TaskTypeName` |  | 433 | 2 |  |  | `"SCENARIO_TASK_FSM"` (302), `"SCENARIO_TASK_DOOR"` (131) |
| `Shape.AngleFlag` |  | 383 | 2 |  |  | `false` (373), `true` (10) |
| `Shape.CheckAngle` |  | 383 | 13 | `-3.857178` | `6.265732` | `0.0` (366), `3.141593` (4), `-1.553343` (2) |
| `Shape.CheckRange` |  | 383 | 7 | `0.0` | `3.036872` | `0.0` (362), `2.094395` (14), `2.286381` (2) |
| `Shape.CheckToward` |  | 383 | 4 | `0.0` | `2.75762` | `0.0` (377), `2.094395` (3), `1.989675` (2) |
| `Shape.Name` |  | 383 | 211 |  |  | `""` (88), `"チュートリアルガイド用"` (15), `"8末メインクエ用"` (9) |
| `Shape.TowardFlag` |  | 383 | 1 |  |  | `false` (383) |
| `Shape.Zone.Bottom` |  | 342 | 294 | `-55235.387` | `38081.082` | `550.0` (23), `400.0` (5), `850.0` (5) |
| `Shape.Zone.ConcaveCrossPos.X` |  | 342 | 311 | `-223450.42` | `88158.91` | `96.098694` (12), `-62283.746` (4), `-0.00002` (2) |
| `Shape.Zone.ConcaveCrossPos.Y` |  | 342 | 294 | `-55235.387` | `38081.082` | `550.0` (23), `400.0` (5), `850.0` (5) |
| `Shape.Zone.ConcaveCrossPos.Z` |  | 342 | 320 | `-357100.88` | `178389.16` | `-367.018` (4), `131350.88` (4), `0.0` (3) |
| `Shape.Zone.ConcaveStatus` |  | 342 | 1 | `0` | `0` | `0` (342) |
| `Shape.Zone.Decay` |  | 383 | 1 | `1.0` | `1.0` | `1.0` (383) |
| `Shape.Zone.FlgConvex` |  | 342 | 1 |  |  | `true` (342) |
| `Shape.Zone.Height` |  | 342 | 286 | `100.0` | `129312.51` | `579.12573` (19), `463.81958` (11), `100.0` (9) |
| `Shape.Zone.IsNativeData` |  | 383 | 1 |  |  | `false` (383) |
| `Shape.Zone.Vertex[].X` |  | 1,368 | 1,207 | `-231440.28` | `92467.445` | `-11.703209` (5), `-46.592903` (5), `221.25186` (5) |
| `Shape.Zone.Vertex[].Y` |  | 1,368 | 294 | `-55235.387` | `38081.082` | `550.0` (92), `400.0` (20), `850.0` (20) |
| `Shape.Zone.Vertex[].Z` |  | 1,368 | 1,195 | `-367070.22` | `188855.27` | `-105.296265` (4), `-2675.648` (4), `-2775.648` (4) |
| `Shape.ZoneBoundingBox.Maxpos.X` |  | 383 | 364 | `-218719.53` | `92467.445` | `292.7557` (5), `-10765.327` (2), `-3330.944` (2) |
| `Shape.ZoneBoundingBox.Maxpos.Y` |  | 383 | 338 | `-4434.4536` | `74077.125` | `1129.1257` (19), `1313.8196` (5), `863.8196` (4) |
| `Shape.ZoneBoundingBox.Maxpos.Z` |  | 383 | 365 | `-345547.78` | `188855.27` | `-295.70407` (4), `-1989.5278` (2), `-2675.648` (2) |
| `Shape.ZoneBoundingBox.Minpos.X` |  | 383 | 364 | `-231440.28` | `87783.26` | `-46.592903` (5), `-10088.572` (2), `-10333.115` (2) |
| `Shape.ZoneBoundingBox.Minpos.Y` |  | 383 | 332 | `-55235.387` | `38081.082` | `550.0` (23), `400.0` (5), `850.0` (5) |
| `Shape.ZoneBoundingBox.Minpos.Z` |  | 383 | 366 | `-367070.22` | `176217.83` | `-105.296265` (2), `-1500.354` (2), `-235.75739` (2) |
| `Arg.Fsmlist` |  | 296 | 1 |  |  | `[]` (296) |
| `Arg.TouchType` |  | 302 | 1 | `0` | `0` | `0` (302) |
| `Shape.Zone.Sphere.Pos.X` |  | 3 | 3 | `-132138.9` | `-13374.125` | `-127696.9` (1), `-132138.9` (1), `-13374.125` (1) |
| `Shape.Zone.Sphere.Pos.Y` |  | 3 | 3 | `-624.05664` | `4644.3213` | `-624.05664` (1), `3269.0564` (1), `4644.3213` (1) |
| `Shape.Zone.Sphere.Pos.Z` |  | 3 | 3 | `-110769.4` | `4587.337` | `-110769.4` (1), `-84624.445` (1), `4587.337` (1) |
| `Shape.Zone.Sphere.R` |  | 3 | 3 | `3500.0` | `6682.6006` | `3500.0` (1), `5953.0547` (1), `6682.6006` (1) |
| `Shape.Zone.Aabb.Maxpos.X` |  | 35 | 32 | `-128687.67` | `5123.002` | `-3330.944` (2), `2664.4165` (2), `3345.245` (2) |
| `Shape.Zone.Aabb.Maxpos.Y` |  | 35 | 32 | `-3302.6724` | `5264.4575` | `-1968.1898` (2), `-1983.0637` (2), `-2562.28` (2) |
| `Shape.Zone.Aabb.Maxpos.Z` |  | 35 | 32 | `-103848.734` | `11672.626` | `-40.012894` (2), `11672.626` (2), `8408.398` (2) |
| `Shape.Zone.Aabb.Minpos.X` |  | 35 | 32 | `-131058.71` | `3488.22` | `-1397.7152` (2), `-4869.863` (2), `837.3618` (2) |
| `Shape.Zone.Aabb.Minpos.Y` |  | 35 | 32 | `-4074.7295` | `4546.376` | `-2268.3328` (2), `-2564.1848` (2), `-3273.0542` (2) |
| `Shape.Zone.Aabb.Minpos.Z` |  | 35 | 32 | `-105415.64` | `9705.285` | `-1500.354` (2), `4219.8677` (2), `9705.285` (2) |
| `Shape.Zone.DecayY` |  | 36 | 1 | `1.0` | `1.0` | `1.0` (36) |
| `Shape.Zone.DecayZ` |  | 36 | 1 | `1.0` | `1.0` | `1.0` (36) |
| `Shape.Zone.IsEnableExtendedDecay` |  | 36 | 1 |  |  | `false` (36) |
| `Shape.Zone.Obb.Coord.M1.W` |  | 1 | 1 | `0.0` | `0.0` | `0.0` (1) |
| `Shape.Zone.Obb.Coord.M1.X` |  | 1 | 1 | `0.978909` | `0.978909` | `0.978909` (1) |
| `Shape.Zone.Obb.Coord.M1.Y` |  | 1 | 1 | `-0.011746` | `-0.011746` | `-0.011746` (1) |
| `Shape.Zone.Obb.Coord.M1.Z` |  | 1 | 1 | `0.203958` | `0.203958` | `0.203958` (1) |
| `Shape.Zone.Obb.Coord.M2.W` |  | 1 | 1 | `0.0` | `0.0` | `0.0` (1) |
| `Shape.Zone.Obb.Coord.M2.X` |  | 1 | 1 | `0.0` | `0.0` | `0.0` (1) |

And 22 fields more.

#### Classes the extractor names

| Class | Objects |
| --- | --- |
| `FSMRelate` | 6 |
| `ScenarioAreaHitShape` | 383 |
| `ScenarioArgAreaJump` | 131 |
| `ScenarioArgBootFSM` | 302 |
| `ScenarioData` | 436 |
| `ScenarioParam` | 436 |
| `ScenarioZoneShapeInfoAABB` | 35 |
| `ScenarioZoneShapeInfoArea` | 342 |
| `ScenarioZoneShapeInfoCylinder` | 2 |
| `ScenarioZoneShapeInfoOBB` | 1 |
| `ScenarioZoneShapeInfoSphere` | 3 |

#### Decoded sample

The hand-written [Sample values](#sample-values) section shows `nativePC/rom/stage/st0100/st0100_00/scr/st0100/etc/st0100_door_00.sce`.

<!-- data-model:statistics end -->

## References

| Direction | Class | Kind |
| --- | --- | --- |
| named by | [rArchiveListArray](../archive-and-container/rArchiveListArray.md) | 23 DTI ids in 12 of 24 sampled `.ala` |
| named by | [rLanguageResIDConverter](../archive-and-container/rLanguageResIDConverter.md) | 154 DTI ids in `lng_jpn.lrc` |
| held by | [rArchive](../archive-and-container/rArchive.md) | entries of the stages' `.arc` |

## Layout differences

The PC files are 32-bit XFS databases; the host widens them with `xfs::to_ps4` at staging ([XFS, PS4 and PC](../../formats/xfs.md#ps4-and-pc)).

## Sample files

| File | Bytes | Folder |
| --- | --- | --- |
| `nativePC/rom/stage/st0100/st0100_00/scr/st0100/etc/st0100_door_00.sce` | 1,560 | `stage/st0100/st0100_00/scr/st0100/etc` |
| `nativePC/rom/stage/st0210/st0210/scr/st0210/etc/st0210_fsm.sce` | 1,579 | `stage/st0210/st0210/scr/st0210/etc` |
| `stage/st0100/st0100_00.arc:scr\st0100\etc\st0100_fsm_00` | 3,784 packed, 13,297 unpacked | `nativePC/rom/stage/st0100` |

**See also:** how the game uses this class in [Events, cutscenes and the scenario](../../../explanation/features/events.md).

One file as a JSON document of the client's text dump, with the names the client's own tables give its ids and enum values beside them: [`client/02030004-v2/stage/st0100/st0100_00/scr/st0100/etc/st0100_door_00.sce.json`](/client/02030004-v2/stage/st0100/st0100_00/scr/st0100/etc/st0100_door_00.sce.json).
