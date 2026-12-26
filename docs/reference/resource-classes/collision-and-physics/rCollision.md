---
status: reconstructed
---

# rCollision

Static collision geometry: triangles and vertices in parts, each part with its bounding box and its own space division (a bounding-volume hierarchy or a grid), plus a space division over the parts *([inferred](../../glossary.md#inferred) from the members of `rCollision::Header` and `PartsInfo`)*. Stages, [stage](../../glossary.md#stage) parts and objects use it; with 3,350 files it is the largest class in this category.

## At a glance

| | |
| --- | --- |
| Extension | `.sbc` |
| Version | 2011120600 plus a sub-version below 100 (`u32` at 0x4, after the id `SBC`) |
| [DTI](../../glossary.md#dti) id | `0x51fc779f` |
| [Base chain](../../glossary.md#base-chain) | `rCollision : cResource : MtObject` |
| Category | [Collision and physics](index.md) |
| Header | [`recompilation/src/XFramework/rCollision.h`](/recompilation/src/XFramework/rCollision.h) |

## Status

| | |
| --- | --- |
| In scope | yes: the host translates the PC layout at staging (32-bit collision parts, `pc32`) |
| Files | 3,350 loose files; 3,350 archive entries |
| [Load and save](../../glossary.md#load-and-save) code | load: out-of-line; save: absent |
| Load | 3,350 of 3,350 files, after translation |
| Save | derived 3,350 of 3,350 |
| [Status](../../glossary.md#whole) | whole |

## Inner workings

`rCollision::load` (0x1207410, rendered) sizes an `MtDataReader` from `sResource`'s `mRCollisionDataReaderBufferSizeKB` and calls `loadCore` (0x1b95980, a [recorded body](../../glossary.md#recorded-body)):

1. The `Header` in one block: `Id` (`SBC`), `Version`, `SpaceDivisionTypeParts`, `SpaceDivisionTypeTriangle`, `PartsInfoNum`, `MaterialInfoNum`, the total leaf, triangle, vertex and modify counts, and `TotalAABB`. The version less its last two digits must be 2011120600.
2. A `u32` buffer size for the broad phase, then `bulkAllocateMemoryAll` takes one buffer for everything that follows.
3. `PartsInfoNum` `PartsInfo` records in one block (bounding box, leaf, triangle and vertex ranges, an id); their three pointers are cleared after the read.
4. Per part, by `SpaceDivisionTypeTriangle`: types 0 and 1 load a `cBVHCollision`, type 2 a `cGridCollision` with one register record per leaf.
5. The space division over the parts, by `SpaceDivisionTypeParts`, the same way, and then the material, leaf, triangle and vertex arrays.

The game cannot write these files; the derived save is written by hand.

## Data model

A collision mesh is what characters stand on and bump into: triangles over shared vertices, grouped into parts, each part with its box and a space division (a bounding-volume hierarchy or a grid) so a test only reaches the triangles near it. Pairs of triangles that share an edge form leaves, each edge carries an adjacency code (flat, ridge or valley), and each triangle a material and an attribute word. A stage names up to three scenery meshes (the `_h` files) and three effect meshes (`_e`) in [rStageInfo](../stage-and-map/rStageInfo.md); objects have their own. [Zones and navigation](../../../explanation/resources/stage-zones-and-navigation.md) sets it beside the other ways a stage is divided.

<!-- data-model:generated begin -->
The classes `rCollision` holds its data in: 21 types with 115 fields; of the types, its own code names 4 directly. Generated from the reconstruction's layout records; the *Meaning* and *Places* cells and the text outside this block are written by hand, the rest is not edited by hand.

```mermaid
--8<-- "diagrams/data-model-rCollision.mmd"
```

Green: game classes, the resource class and the classes its data is held in; blue: the MT framework; amber: the other resources a member names. A hollow arrow points from a class to its base; a filled diamond marks a member the class holds by value, a plain arrow a pointer member (the members' names on the arrow); a dashed arrow a kind the class's own code creates.

### The kinds of data

| Kind | Places | Bases | Fields |
| --- | --- | --- | --- |
| [`cBVHCollision`](../../data-classes/collision-and-physics/cBVHCollision.md) | A bounding-volume hierarchy over a part's triangles, or over the parts. | `MtObject` | 6 |
| [`cGridCollision`](../../data-classes/shared/cGridCollision.md) | A grid over a part's triangles, or over the parts (space division type 2). | `MtObject` | 19 |
| `rCollision::Header` | The counts and the overall box at the head of the file. |  | 12 |
| `rCollision::MyDTI` | No file data: the class's run-time type descriptor (`MtDTI`), which creates and names its instances. | `MtDTI` | 0 |

### Fields of `rCollision`

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x70 | `mHeader` | `rCollision::Header` | 80 | The header, read in one block. |
| 0xc0 | `mpBvh` | `cBVHCollision*` |  | The BVH over the parts, when `SpaceDivisionTypeParts` is 0 or 1. |
| 0xc8 | `mpGrid` | `cGridCollision*` |  | The grid over the parts, when it is 2. |
| 0xd0 | `mpGridRegistInfo` | `cGridCollisionRegistInfo*` |  | One register record per part for that grid. |
| 0xd8 | `mpPartsInfo` | `rCollision::PartsInfo*` |  | The parts, `PartsInfoNum` of them in one block. |
| 0xe0 | `mpMaterialInfo` | `rCollision::MaterialInfo*` |  | The materials, `MaterialInfoNum` of them; a triangle's and a leaf's material index points here. |
| 0xe8 | `mpLeaf` | `rCollision::Leaf*` |  | The leaves, `TotalLeafNum`: pairs of triangles that share an edge. |
| 0xf0 | `mpTriangle` | `rCollision::Triangle*` |  | The triangles, `TotalTriangleNum`. |
| 0xf8 | `mpVertex` | `rCollision::Vertex*` |  | The vertices, `TotalVertexNum`. |
| 0x100 | `mpSbcModifyClassIDArray` | `u32*` |  | `TotalModifyNum` class ids *(inferred: the classes that may change the mesh, from the name)*. |

### Nested types

#### `rCollision::Header`

A struct of 80 bytes (0x50); no base.

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x0 | `Id` | `u8[4]` |  | `SBC` and a zero byte: the file's magic. |
| 0x4 | `Version` | `u32` |  | The format's version; less its last two digits it must be 2011120600 (a date, 6 December 2011). |
| 0x8 | `SpaceDivisionTypeParts` | `u32` |  | How the parts are divided: 0 or 1 a `cBVHCollision`, 2 a `cGridCollision`. |
| 0xc | `SpaceDivisionTypeTriangle` | `u32` |  | How each part's triangles are divided, the same codes. |
| 0x10 | `PartsInfoNum` | `u16` |  | How many parts. |
| 0x12 | `MaterialInfoNum` | `u16` |  | How many materials. |
| 0x14 | `TotalLeafNum` | `u32` |  | How many leaves. |
| 0x18 | `TotalTriangleNum` | `u32` |  | How many triangles. |
| 0x1c | `TotalVertexNum` | `u32` |  | How many vertices. |
| 0x20 | `TotalModifyNum` | `u32` |  | How many modify class ids. |
| 0x24 | `_padding` | `u32[3]` |  | Padding to 16 bytes. |
| 0x30 | `TotalAABB` | `MtAABB` | 32 | The box around everything. |

#### `rCollision::Leaf`

A class of 10 bytes (0xa); no base.

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x0 | `TriangleIndex` | `u16[2]` |  | `Leaf`: its two triangles; `PartsInfo`: the part's first triangle. |
| 0x4 | `CommonUseVertexIndex` | `u8[2]` |  | The two vertices the leaf's triangles share, as corners of each *(inferred: the name)*. |
| 0x6 | `NoCommonVertexIndex` | `u8[2]` |  | The vertex of each triangle that is not shared *(inferred: the name)*. |
| 0x8 | `MaterialIndex` | `u16` |  | The leaf's material. |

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
| 0x0 | `bv` | `MtAABB` | 32 | The part's bounding box. |
| 0x20 | `pBvh` | `cBVHCollision*` |  | The part's BVH; a 4-byte slot in the PC file, cleared after the read. |
| 0x28 | `pGrid` | `cGridCollision*` |  | The part's grid; cleared after the read. |
| 0x30 | `pGridRegistInfo` | `cGridCollisionRegistInfo*` |  | The part's grid records; cleared after the read. |
| 0x38 | `LeafIndex` | `u32` |  | The part's first leaf. |
| 0x3c | `LeafNum` | `u16` |  | How many leaves. |
| 0x40 | `TriangleIndex` | `u32` |  | `Leaf`: its two triangles; `PartsInfo`: the part's first triangle. |
| 0x44 | `TriangleNum` | `u16` |  | How many triangles. |
| 0x48 | `VertexIndex` | `u32` |  | The part's first vertex. |
| 0x4c | `VertexNum` | `u16` |  | How many vertices. |
| 0x50 | `Id` | `u32` |  | The part's id *(inferred: the name)*. |

#### `rCollision::Triangle`

A struct of 32 bytes (0x20); no base.

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x0 | `normal` | `MtFloat3` | 12 | The triangle's face normal. |
| 0xc | `vert_index` | `u16[3]` |  | Its three vertices. |
| 0x12 | `material_index` | `u16` |  | Its material. |
| 0x14 | `attribute` | `u32[1]` |  | The triangle's attribute word *(inferred: what the surface is, for footsteps and climbing)*. |
| 0x18 | `adjustParam` | `u8[3]` |  | Three adjacency codes, one per edge, of `ADJACENT_TYPE` *(inferred: the enum and the count)*. |
| 0x1b | `reserved` | `u8` |  | Unused. |
| 0x1c | `PhysicsReserved` | `u32` |  | Reserved for the physics engine *(inferred: the name)*. |

#### `rCollision::Vertex`

A struct of 16 bytes (0x10); no base.

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x0 | `x` | `f32` |  | The vertex's X. |
| 0x4 | `y` | `f32` |  | The vertex's Y. |
| 0x8 | `z` | `f32` |  | The vertex's Z. |
| 0xc | `attribute` | `u32` |  | The vertex's attribute word *(inferred: the name)*. |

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
| `ADJACENT_TYPE_NONE` | 0 | The edge has no neighbour. |
| `ADJACENT_TYPE_ENABLE_FLAT` | 1 | The neighbour across the edge lies flat with it. |
| `ADJACENT_TYPE_ENABLE_CONVEX` | 2 | The edge is convex (a ridge). |
| `ADJACENT_TYPE_ENABLE_CONCAVE` | 4 | The edge is concave (a valley). |

### Readers

- `cOmControl::eraseSbc` (`recompilation/src/DD_ONLINE/prog/cOmControl.cpp`)
- `cOmControl::hasSBC` (`recompilation/src/DD_ONLINE/prog/cOmControl.cpp`)
- `cOmTreeControl::eraseSbc` (`recompilation/src/DD_ONLINE/prog/cOmControl.cpp`)
- `cOmTreeControl::initSbc` (`recompilation/src/DD_ONLINE/prog/cOmControl.cpp`)
- `cpOmWall::move` (`recompilation/src/DD_ONLINE/prog/cpOmComponent.cpp`)
- `cpScrCollision::callbackAdjustPosition` (`recompilation/src/DD_ONLINE/prog/cpScrCollision.cpp`)
- `rCollisionHeightField::allocateNativeMemoryMaterial` (`recompilation/src/XFramework/rCollisionHeightField.cpp`)
- `rCollisionHeightField::getCellGroupMaterial` (`recompilation/src/XFramework/rCollisionHeightField.cpp`)
- `rCollisionHeightField::getGridInCellGroupIndex` (`recompilation/src/XFramework/rCollisionHeightField.cpp`)
- `rCollisionHeightField::getGridMaterial` (`recompilation/src/XFramework/rCollisionHeightField.cpp`)
- `rCollisionHeightField::load` (`recompilation/src/XFramework/rCollisionHeightField.cpp`)
- `rDynamicSbc::load` (`recompilation/src/XFramework/rDynamicSbc.cpp`)
- `rStageInfo::setEffSbc` (`recompilation/src/DD_ONLINE/prog/rStageInfo.cpp`)
- `rStageInfo::setScrSbc` (`recompilation/src/DD_ONLINE/prog/rStageInfo.cpp`)
- `rZone::bulkMemoryAllocate` (`recompilation/src/XFramework/rZone.cpp`)
- `rZone::cGroupManager::deleteWorkMember` (`recompilation/src/XFramework/rZone.cpp`)
- `rZone::cGroupManager::loadBeforeAllocateAlign16` (`recompilation/src/XFramework/rZone.cpp`)
- `rZone::cMemoryHeader::importMemoryInfo` (`recompilation/src/XFramework/rZone.cpp`)
- `rZone::clear` (`recompilation/src/XFramework/rZone.cpp`)
- `rZone::divideMemory` (`recompilation/src/XFramework/rZone.cpp`)
- `sCollision::Sbc::releaseAllDynamicData` (`recompilation/src/XFramework/sCollisionSbc.cpp`)
- `sCollision::Sbc::setResource` (`recompilation/src/XFramework/sCollisionSbc.cpp`)
- `sCollision::Sbc::~Sbc` (`recompilation/src/XFramework/sCollisionSbc.cpp`)
- `sCollision::SbcInfo::getDynamicSbcUserAttribute` (`recompilation/src/XFramework/sCollisionSbcInfo.cpp`)
- `sCollision::SbcInfo::getTriangleW` (`recompilation/src/XFramework/sCollisionFuncGetAreaPolygons.cpp`)
- and 45 more

<!-- data-model:generated end -->

### Statistics

<!-- data-model:statistics begin -->
No value source: the reconstruction's own `load` ran over 3,350 files of this class, and no value of them is recorded; ddon-extractor's JSON has none of them. Generated from the client's files; do not edit by hand.

<!-- data-model:statistics end -->

## References

```mermaid
--8<-- "diagrams/classes-collision.mmd"
```

Blue: framework classes (`XFramework` headers); green: game classes (`DD_ONLINE` headers); amber: the file. An arrow points from a holder to what it holds or reads, labelled with its edge kinds (member, inner, load-call, file path, DTI in files). The archive and index classes are left out.

| Direction | Class | Kind |
| --- | --- | --- |
| loaded by | [rStageInfo](../stage-and-map/rStageInfo.md) | members `rStageInfo::mprScrSbc[3]` @0x88 and `mprEffSbc`; 23 paths in 10 of 24 sampled files; 262 on the [harness](../../glossary.md#harness) |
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

One file as a JSON document of the client's text dump, with the names the client's own tables give its ids and enum values beside them: [`client/02030004-v2/game_common/obj/om/om522540/collision/om522540_h00.sbc.json`](/client/02030004-v2/game_common/obj/om/om522540/collision/om522540_h00.sbc.json).
