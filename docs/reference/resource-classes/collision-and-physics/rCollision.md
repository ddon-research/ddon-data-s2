---
status: reconstructed
---

# rCollision

Static collision geometry: triangles and vertices in parts, each part with its bounding box and its own space division (a bounding-volume hierarchy or a grid), plus a space division over the parts *([inferred](../../glossary.md#inferred) from the members of `rCollision::Header` and `PartsInfo`)*. Stages, stage parts and objects use it; with 3,350 files it is the largest class in this category.

## At a glance

| | |
| --- | --- |
| Extension | `.sbc` |
| Version | 2011120600 plus a sub-version below 100 (`u32` at 0x4, after the id `SBC`) |
| [DTI](../../glossary.md#dti) id | `0x51fc779f` |
| Base chain | `rCollision : cResource : MtObject` |
| Category | [Collision and physics](index.md) |
| Header | `recompilation/src/XFramework/rCollision.h` |

## Status

| | |
| --- | --- |
| In scope | yes: the host translates the PC layout at staging (32-bit collision parts, `pc32`) |
| Files | 3,350 loose files; 3,350 archive entries |
| [Load and save](../../glossary.md#load-and-save) code | load: out of line; save: absent |
| Load | 3,350 of 3,350 files, after translation |
| Save | 3,350 of 3,350 round-trip through a derived save |
| [Status](../../glossary.md#whole) | whole |

## Inner workings

`rCollision::load` (0x1207410, rendered) sizes an `MtDataReader` from `sResource`'s `mRCollisionDataReaderBufferSizeKB` and calls `loadCore` (0x1b95980, a [recorded body](../../glossary.md#body)):

1. The `Header` in one block: `Id` (`SBC`), `Version`, `SpaceDivisionTypeParts`, `SpaceDivisionTypeTriangle`, `PartsInfoNum`, `MaterialInfoNum`, the total leaf, triangle, vertex and modify counts, and `TotalAABB`. The version less its last two digits must be 2011120600.
2. A `u32` buffer size for the broad phase, then `bulkAllocateMemoryAll` takes one buffer for everything that follows.
3. `PartsInfoNum` `PartsInfo` records in one block (bounding box, leaf, triangle and vertex ranges, an id); their three pointers are cleared after the read.
4. Per part, by `SpaceDivisionTypeTriangle`: types 0 and 1 load a `cBVHCollision`, type 2 a `cGridCollision` with one register record per leaf.
5. The space division over the parts, by `SpaceDivisionTypeParts`, the same way, and then the material, leaf, triangle and vertex arrays.

The game cannot write these files; the derived save is written by hand.

## Data model

<!-- data-model:generated begin -->
The classes `rCollision` holds its data in, from the DWARF layout records: 21 types with 115 fields, 4 of them created by its own code. This block is generated (`cargo xtask data-model`); the *Meaning* and *Places* cells and the text outside it are written by hand.

```mermaid
--8<-- "diagrams/data-model-rCollision.mmd"
```

Green: game classes, the resource class and the classes its data is held in; blue: the MT framework; amber: the other resources a member names. A hollow arrow points from a class to its base; a filled diamond marks a member the class holds by value, a plain arrow a pointer member (the members' names on the arrow); a dashed arrow a kind the class's own code creates.

### The kinds of data

| Kind | Places | Bases | Fields |
| --- | --- | --- | --- |
| [`cBVHCollision`](../../data-classes/collision-and-physics/cBVHCollision.md) |  | `MtObject` | 6 |
| [`cGridCollision`](../../data-classes/shared/cGridCollision.md) |  | `MtObject` | 19 |
| `rCollision::Header` |  |  | 12 |
| `rCollision::MyDTI` |  | `MtDTI` | 0 |

### Fields of `rCollision`

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x70 | `mHeader` | `rCollision::Header` | 80 |  |
| 0xc0 | `mpBvh` | `cBVHCollision*` |  |  |
| 0xc8 | `mpGrid` | `cGridCollision*` |  |  |
| 0xd0 | `mpGridRegistInfo` | `cGridCollisionRegistInfo*` |  |  |
| 0xd8 | `mpPartsInfo` | `rCollision::PartsInfo*` |  |  |
| 0xe0 | `mpMaterialInfo` | `rCollision::MaterialInfo*` |  |  |
| 0xe8 | `mpLeaf` | `rCollision::Leaf*` |  |  |
| 0xf0 | `mpTriangle` | `rCollision::Triangle*` |  |  |
| 0xf8 | `mpVertex` | `rCollision::Vertex*` |  |  |
| 0x100 | `mpSbcModifyClassIDArray` | `u32*` |  |  |

### Nested types

#### `rCollision::Header`

A struct of 80 bytes (0x50); no base.

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x0 | `Id` | `u8[4]` |  |  |
| 0x4 | `Version` | `u32` |  |  |
| 0x8 | `SpaceDivisionTypeParts` | `u32` |  |  |
| 0xc | `SpaceDivisionTypeTriangle` | `u32` |  |  |
| 0x10 | `PartsInfoNum` | `u16` |  |  |
| 0x12 | `MaterialInfoNum` | `u16` |  |  |
| 0x14 | `TotalLeafNum` | `u32` |  |  |
| 0x18 | `TotalTriangleNum` | `u32` |  |  |
| 0x1c | `TotalVertexNum` | `u32` |  |  |
| 0x20 | `TotalModifyNum` | `u32` |  |  |
| 0x24 | `_padding` | `u32[3]` |  |  |
| 0x30 | `TotalAABB` | `MtAABB` | 32 |  |

#### `rCollision::Leaf`

A class of 10 bytes (0xa); no base.

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x0 | `TriangleIndex` | `u16[2]` |  |  |
| 0x4 | `CommonUseVertexIndex` | `u8[2]` |  |  |
| 0x6 | `NoCommonVertexIndex` | `u8[2]` |  |  |
| 0x8 | `MaterialIndex` | `u16` |  |  |

#### `rCollision::MaterialInfo`

A struct of 32 bytes (0x20); bases [`nCollision::ScrMaterialInfo`](../../data-classes/collision-and-physics/nCollision.ScrMaterialInfo.md).

No data members.

#### `rCollision::MyDTI`

A class of 56 bytes (0x38); bases `MtDTI`.

No data members.

#### `rCollision::PartsInfo`

A struct of 96 bytes (0x60); no base.

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x0 | `bv` | `MtAABB` | 32 |  |
| 0x20 | `pBvh` | `cBVHCollision*` |  |  |
| 0x28 | `pGrid` | `cGridCollision*` |  |  |
| 0x30 | `pGridRegistInfo` | `cGridCollisionRegistInfo*` |  |  |
| 0x38 | `LeafIndex` | `u32` |  |  |
| 0x3c | `LeafNum` | `u16` |  |  |
| 0x40 | `TriangleIndex` | `u32` |  |  |
| 0x44 | `TriangleNum` | `u16` |  |  |
| 0x48 | `VertexIndex` | `u32` |  |  |
| 0x4c | `VertexNum` | `u16` |  |  |
| 0x50 | `Id` | `u32` |  |  |

#### `rCollision::Triangle`

A struct of 32 bytes (0x20); no base.

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x0 | `normal` | `MtFloat3` | 12 |  |
| 0xc | `vert_index` | `u16[3]` |  |  |
| 0x12 | `material_index` | `u16` |  |  |
| 0x14 | `attribute` | `u32[1]` |  |  |
| 0x18 | `adjustParam` | `u8[3]` |  |  |
| 0x1b | `reserved` | `u8` |  |  |
| 0x1c | `PhysicsReserved` | `u32` |  |  |

#### `rCollision::Vertex`

A struct of 16 bytes (0x10); no base.

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x0 | `x` | `f32` |  |  |
| 0x4 | `y` | `f32` |  |  |
| 0x8 | `z` | `f32` |  |  |
| 0xc | `attribute` | `u32` |  |  |

### Types reached

| Type | Fields | Size | Page |
| --- | --- | --- | --- |
| `cBVHCollision` | 6 | 128 | [`cBVHCollision`](../../data-classes/collision-and-physics/cBVHCollision.md) |
| `cBVHCollision::Header` | 8 | 64 | [`cBVHCollision::Header`](../../data-classes/collision-and-physics/cBVHCollision.Header.md) |
| `cBVHCollision::JobParamOfLine` | 5 | 32 | [`cBVHCollision::JobParamOfLine`](../../data-classes/collision-and-physics/cBVHCollision.JobParamOfLine.md) |
| `cBVHCollision::NodeBinaryBasic` | 4 | 64 | [`cBVHCollision::NodeBinaryBasic`](../../data-classes/collision-and-physics/cBVHCollision.NodeBinaryBasic.md) |
| `cBVHCollision::NodeBinaryCommon` | 2 | 6 | [`cBVHCollision::NodeBinaryCommon`](../../data-classes/collision-and-physics/cBVHCollision.NodeBinaryCommon.md) |
| `cBVHCollision::NodeBinaryOptimize` | 2 | 80 | [`cBVHCollision::NodeBinaryOptimize`](../../data-classes/collision-and-physics/cBVHCollision.NodeBinaryOptimize.md) |
| `cBVHCollision::NodeQuad` | 1 | 112 | [`cBVHCollision::NodeQuad`](../../data-classes/collision-and-physics/cBVHCollision.NodeQuad.md) |
| `cBVHCollision::NodeQuadBase` | 9 | 16 | [`cBVHCollision::NodeQuadBase`](../../data-classes/collision-and-physics/cBVHCollision.NodeQuadBase.md) |
| `cBVHCollision::cWorkBuildOnlineFast` | 9 | 304 | [`cBVHCollision::cWorkBuildOnlineFast`](../../data-classes/collision-and-physics/cBVHCollision.cWorkBuildOnlineFast.md) |
| `cGridCollision` | 19 | 336 | [`cGridCollision`](../../data-classes/shared/cGridCollision.md) |
| `cGridCollision::StaticGridInfo` | 2 | 8 | [`cGridCollision::StaticGridInfo`](../../data-classes/shared/cGridCollision.StaticGridInfo.md) |
| `cGridCollision::cCellRegisterArrayBase` | 3 | 16 | [`cGridCollision::cCellRegisterArrayBase`](../../data-classes/shared/cGridCollision.cCellRegisterArrayBase.md) |
| `cGridCollisionRegistInfo` | 4 | 192 | [`cGridCollisionRegistInfo`](../../data-classes/shared/cGridCollisionRegistInfo.md) |
| `nCollision::ScrMaterialInfo` | 3 | 32 | [`nCollision::ScrMaterialInfo`](../../data-classes/collision-and-physics/nCollision.ScrMaterialInfo.md) |

### Enums

#### `rCollision::ADJACENT_TYPE`

| Enumerator | Value | Meaning |
| --- | --- | --- |
| `ADJACENT_TYPE_NONE` | 0 |  |
| `ADJACENT_TYPE_ENABLE_FLAT` | 1 |  |
| `ADJACENT_TYPE_ENABLE_CONVEX` | 2 |  |
| `ADJACENT_TYPE_ENABLE_CONCAVE` | 4 |  |

### Readers

- `cBVHCollision::cWorkBuildOnlineFast::MyDTI::newInstance` (`rCollision/cBVHCollision.cpp`)
- `cOmControl::hasSBC` (`shared/cOmControl.cpp`)
- `cpScrCollision::callbackAdjustPosition` (`shared/cpScrCollision.cpp`)
- `rCollisionHeightField::getGridMaterial` (`shared/rCollisionHeightField.cpp`)
- `rStageInfo::setEffSbc` (`rStageInfo/rStageInfo.cpp`)
- `rStageInfo::setScrSbc` (`rStageInfo/rStageInfo.cpp`)
- `rZone::bulkMemoryAllocate` (`shared/rZone.cpp`)
- `rZone::cGroupManager::deleteWorkMember` (`shared/rZone.cpp`)
- `rZone::cGroupManager::loadBeforeAllocateAlign16` (`shared/rZone.cpp`)
- `rZone::cMemoryHeader::importMemoryInfo` (`shared/rZone.cpp`)
- `rZone::clear` (`shared/rZone.cpp`)
- `rZone::divideMemory` (`shared/rZone.cpp`)
- `sCollision::Sbc::releaseAllDynamicData` (`shared/sCollision.cpp`)
- `sCollision::Sbc::setResource` (`shared/sCollision.cpp`)
- `sCollision::cSbcArrayBP::registResource` (`shared/sCollision.cpp`)
- `sCollision::cSbcArrayBP::runReserveInfoRegistRCollisionResource` (`shared/sCollision.cpp`)
- `sCollision::cSbcRegistReserveInfo::operator=` (`shared/sCollision.cpp`)
- `sCollision::cSbcRegistReserveInfo::registReserveInfo` (`shared/sCollision.cpp`)
- `sCollision::getDataFromHandle` (`shared/sCollision.cpp`)
- `sCollision::getDrawColorTriangleEdge` (`shared/sCollision.cpp`)
- `sCollision::getDrawColorTriangleFill` (`shared/sCollision.cpp`)
- `sCollision::getResource` (`shared/sCollision.cpp`)
- `sCollision::getResourceFromHandle` (`shared/sCollision.cpp`)
- `sCollision::isTargetPolygon` (`shared/sCollision.cpp`)
- `sCollision::registResource` (`shared/sCollision.cpp`)
- and 11 more

<!-- data-model:generated end -->

### Statistics

<!-- data-model:statistics begin -->
<!-- data-model:statistics end -->

## References

```mermaid
--8<-- "diagrams/classes-collision.mmd"
```

Blue: framework classes (`XFramework` headers); green: game classes (`DD_ONLINE` headers); amber: the file. An arrow points from a holder to what it holds or reads, labelled with its edge kinds (member, inner, load-call, file path, DTI in files). The archive and index classes are left out.

| Direction | Class | Kind |
| --- | --- | --- |
| loaded by | [rStageInfo](../stage-and-map/rStageInfo.md) | members `rStageInfo::mprScrSbc[3]` @0x88 and `mprEffSbc`; 23 paths in 10 of 24 sampled files; 262 on the harness |
| named by | [rStageCustomPartsEx](../stage-and-map/rStageCustomPartsEx.md) | 1,230 paths in 24 of 24 files |
| named by | [rStageJoint](../stage-and-map/rStageJoint.md) | 814 paths in 8 of 8 files |
| named by | [rStageCustomParts](../stage-and-map/rStageCustomParts.md) | 40 paths in 5 of 5 files |
| named by | [rOmParam](../game-data-tables/rOmParam.md) | 900 DTI ids in 2 of 2 files |
| held by | [rArchive](../archive-and-container/rArchive.md) | `game_common.arc`, the `om/*.arc` and `stage/*.arc` archives |

## Layout differences

The PC files store `PartsInfo` with 4-byte pointer slots, where the PS4 record has 8-byte ones (`pBvh`, `pGrid`, `pGridRegistInfo`). The host widens the records with `pc32` before the PS4 load reads them ([PS4 and PC layouts](../../../explanation/resources/ps4-and-pc.md)).

## Sample files

| File | Bytes | Folder |
| --- | --- | --- |
| `nativePC/rom/game_common/obj/om/om522540/collision/om522540_h00.sbc` | 686 | `game_common/obj/om/om522540/collision` |
| `nativePC/rom/stage/pd010/pd010_ver2_12/scr/pd/pd010/collision/pd010_12_e00.sbc` | 227,312 | `stage/pd010/pd010_ver2_12/scr/pd/pd010/collision` |
| `om/om500000.arc:obj\om\om500000\collision\om500000_h00` | 600 packed, 1,634 unpacked | `nativePC/rom/om` |
