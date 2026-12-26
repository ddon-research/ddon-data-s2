---
status: reconstructed
---

# rPlantTree

Where a field [stage](../../glossary.md#stage) places its trees: per tree object id, a list of points with position, angle and scale *([inferred](../../glossary.md#inferred) from the members `mOmId` and `Tree::Point`)*.

## At a glance

| | |
| --- | --- |
| Extension | `.plt` |
| Version | `DATA_VERSION` 2 (`u32` at 0x4, after the magic `plt\0`) |
| [DTI](../../glossary.md#dti) id | `0x3efa7724` |
| [Base chain](../../glossary.md#base-chain) | `rPlantTree : cResource : MtObject` |
| Category | [Stage and map](index.md) |
| Header | [`recompilation/src/DD_ONLINE/prog/rPlantTree.h`](/recompilation/src/DD_ONLINE/prog/rPlantTree.h) |

## Status

| | |
| --- | --- |
| In scope | yes: the host translates the PC layout at staging (32-bit declared sizes, `pc32`) |
| Files | 34 loose files; 34 archive entries |
| [Load and save](../../glossary.md#load-and-save) code | load: out-of-line; save: out-of-line |
| Load | 34 of 34 files, after translation |
| Save | own 34 of 34 |
| [Status](../../glossary.md#whole) | whole |

## Inner workings

`rPlantTree::load` (0x6cb910, a [harness-verified body](../../glossary.md#harness-verified)) reads through an `MtDataReader`:

1. `u32` magic, 0x746c70 (`plt\0`).
2. `u32` version, 2.
3. `u32` tree count and `u32` size: the bytes of one buffer that holds every `Tree` and every `Tree::Point`.
4. Per tree: `mOmId`, a `u32` point count, then per point `mPosition`, `mAngle` and `mScale` (three floats each).

`rPlantTree::save` (0x6cbc80, a recorded body) writes the same, computing the size as trees × `sizeof(Tree)` plus points × `sizeof(Tree::Point)`.

## Data model

Plant tree places a stage's trees: per tree kind (an object model), the positions, angles and scales of every tree of that kind. The names show this much; no reader of the class's fields is in the export.

<!-- data-model:generated begin -->
The classes `rPlantTree` holds its data in: 5 types with 6 fields; of the types, its own code names 5 directly. Generated from the reconstruction's layout records; the *Meaning* and *Places* cells and the text outside this block are written by hand, the rest is not edited by hand.

```mermaid
--8<-- "diagrams/data-model-rPlantTree.mmd"
```

Green: game classes, the resource class and the classes its data is held in; blue: the MT framework; amber: the other resources a member names. A hollow arrow points from a class to its base; a filled diamond marks a member the class holds by value, a plain arrow a pointer member (the members' names on the arrow); a dashed arrow a kind the class's own code creates.

### The kinds of data

| Kind | Places | Bases | Fields |
| --- | --- | --- | --- |
| `rPlantTree::MyDTI` | No file data: the class's run-time type descriptor (`MtDTI`), which creates and names its instances. | `MtDTI` | 0 |
| `rPlantTree::Tree` | One tree kind, an object model, with the points it stands at. | `MtObject` | 3 |
| `rPlantTree::Tree::MyDTI` | No file data: the class's run-time type descriptor (`MtDTI`), which creates and names its instances. | `MtDTI` | 0 |
| `rPlantTree::Tree::Point` | One placed tree: position, angle and scale. | `MtObject` | 3 |
| `rPlantTree::Tree::Point::MyDTI` | No file data: the class's run-time type descriptor (`MtDTI`), which creates and names its instances. | `MtDTI` | 0 |

### Fields of `rPlantTree`

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x70 | `mpArray` | `rPlantTree::Tree*` |  | The tree kinds. |
| 0x78 | `mArrayNum` | `u32` |  | Their count. |

### Nested types

#### `rPlantTree::MyDTI`

A class of 56 bytes (0x38); bases `MtDTI`.

No data members.

#### `rPlantTree::Tree`

A class of 32 bytes (0x20); bases `MtObject`.

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x8 | `mOmId` | `u32` |  | The tree's object model, an `om` number *(inferred: the name)*. |
| 0x10 | `mpPointList` | `rPlantTree::Tree::Point*` |  | The places it stands. |
| 0x18 | `mPointListNum` | `u32` |  | Their count. |

#### `rPlantTree::Tree::MyDTI`

A class of 56 bytes (0x38); bases `MtDTI`.

No data members.

#### `rPlantTree::Tree::Point`

A class of 64 bytes (0x40); bases `MtObject`.

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x10 | `mPosition` | `MtVector3` | 16 | The tree's position. |
| 0x20 | `mAngle` | `MtVector3` | 16 | Its rotation. |
| 0x30 | `mScale` | `MtVector3` | 16 | Its scale. |

#### `rPlantTree::Tree::Point::MyDTI`

A class of 56 bytes (0x38); bases `MtDTI`.

No data members.

### Readers

- `aStage::initPlantTree` (`recompilation/src/DD_ONLINE/prog/aStage.cpp`)
- `uStageJointMdl::initPlantTree` (`recompilation/src/DD_ONLINE/prog/uStageJoint.cpp`)
- `uStageJointMdl::loadResource` (`recompilation/src/DD_ONLINE/prog/uStageJoint.cpp`)

<!-- data-model:generated end -->

### Statistics

<!-- data-model:statistics begin -->
No value source: the reconstruction's own `load` ran over 34 files of this class, and no value of them is recorded; ddon-extractor's JSON has none of them. Generated from the client's files; do not edit by hand.

<!-- data-model:statistics end -->

## References

| Direction | Class | Kind |
| --- | --- | --- |
| named by | [rStageJoint](rStageJoint.md) | 28 paths in 3 of 8 sampled files |
| held by | [rArchive](../archive-and-container/rArchive.md) | entries of the `stage/st0100/*.arc` archives |

## Layout differences

The size at 0x0c is the PS4's buffer size, built from the PS4 sizes of `Tree` and `Tree::Point`; the PC files hold the PC's 32-bit sizes. The host recomputes it for the PS4 (`pc32`) when it stages the files ([PS4 and PC layouts](../../../explanation/resources/ps4-and-pc.md)).

## Sample files

| File | Bytes | Folder |
| --- | --- | --- |
| `nativePC/rom/stage/st0100/st0100_00/scr/st0100/etc/st0100_ma000.plt` | 120,580 | `stage/st0100/st0100_00/scr/st0100/etc` |
| `nativePC/rom/stage/st0100/st0100_22/scr/st0100/etc/st0100_ja011.plt` | 5,172 | `stage/st0100/st0100_22/scr/st0100/etc` |
| `stage/st0100/st0100_00.arc:scr\st0100\etc\st0100_ma000` | 55,736 packed, 120,580 unpacked | `nativePC/rom/stage/st0100` |

One file as a JSON document of the client's text dump, with the names the client's own tables give its ids and enum values beside them: [`client/02030004-v2/stage/st0100/st0100_00/scr/st0100/etc/st0100_ma000.plt.json`](/client/02030004-v2/stage/st0100/st0100_00/scr/st0100/etc/st0100_ma000.plt.json).
