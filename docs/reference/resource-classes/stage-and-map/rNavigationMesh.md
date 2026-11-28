---
status: reconstructed
---

# rNavigationMesh

A stage part's navigation mesh for the AI's path finding: vertices, polygon nodes with their attributes, and the links between nodes with costs, sizes and heights *(the framework's class; inferred from the members `mpPolygonVertex`, `nodeData`, `mLinkCost`, `mPortalNumber`)*.

## At a glance

| | |
| --- | --- |
| Extension | `.nav` |
| Version | `DATA_VERSION` 33 (`u32` at 0x4, after the magic `NAV\0`) |
| [DTI](../../glossary.md#dti) id | `0x4ef19843` |
| Base chain | `rNavigationMesh : rAIPathBase : cResource : MtObject` |
| Category | [Stage and map](index.md) |
| Header | `recompilation/src/XFramework/rNavigationMesh.h` |

## Status

| | |
| --- | --- |
| In scope | yes: no layout difference recorded |
| Files | 438 loose files; 438 archive entries |
| [Load and save](../../glossary.md#load-and-save) code | load: out of line; save: out of line |
| Load | 438 of 438 files |
| Save | 438 of 438 round-trip through its own save |
| [Status](../../glossary.md#whole) | whole |

## Inner workings

`rNavigationMesh::load` (0x11da680) reads through an `MtDataReader` sized by `sResource`'s `mRNavigationMeshDataReaderBufferSizeKB`:

1. `mCoreHeader`: `u32` `magic` (0x56414E, `NAV\0`), `version` (33), `type`, `attributeBuffer`. Anything but that magic and version fails the load.
2. `loadNavigation` (0x11da780, a [harness-verified body](../../glossary.md#body)): a `u32` length and the mesh's name, then `mNumberOfVertex`, `mNumberOfNode` and `mNumberOfNodeInfo`, then the vertices (three `f32` each, with a near-wall flag and a wall distance) and the nodes with their polygons, attributes and links.

`rAIPathBase::load` (0x11e9180) is the base's part. `rNavigationMesh::save` (0x11db790, a recorded body) writes the header, with `attributeBuffer` recomputed from the nodes' attribute, index and link counts, then calls `saveNavigation` (0x11db870).

## Sample values

`nativePC/rom/stage/pd000/pd000_00/scr/pd/pd000/etc/pd000_00_nav.nav` (159,152 bytes): 544 records in the extractor's `Node` list, the first 5 shown. Decoded by ddon-extractor's JSON export: the harness's field dump does not cover this file, so the columns are the extractor's names, not the layout's members.

| Field | Record 0 | Record 1 | Record 2 | Record 3 | Record 4 |
| --- | --- | --- | --- | --- | --- |
| `Attribute` | [0] | [0] | [0] | [0] | [0] |
| `Connect` | false | false | false | false | false |
| `Dir` | {X: 0, Y: 0, Z: 1} | {X: 0, Y: 0, Z: 1} | {X: 0, Y: 0, Z: 1} | {X: 0, Y: 0, Z: 1} | {X: 0, Y: 0, Z: 1} |
| `Index` | 0 | 1 | 2 | 3 | 4 |
| `Length` | 0 | 0 | 0 | 0 | 0 |
| `LinkInformation` | [2 entries] | [2 entries] | [3 entries] | [1 entries] | [2 entries] |
| `NumberOfAttribute` | 1 | 1 | 1 | 1 | 1 |
| `NumberOfCAttribute` | 0 | 0 | 0 | 0 | 0 |

The first 8 of 10 members.

## Data model

<!-- data-model:generated begin -->
The classes `rNavigationMesh` holds its data in, from the DWARF layout records: 18 types with 72 fields, 7 of them created by its own code. This block is generated (`cargo xtask data-model`); the *Meaning* and *Places* cells and the text outside it are written by hand.

```mermaid
--8<-- "diagrams/data-model-rNavigationMesh.mmd"
```

Green: game classes, the resource class and the classes its data is held in; blue: the MT framework; amber: the other resources a member names. A hollow arrow points from a class to its base; a filled diamond marks a member the class holds by value, a plain arrow a pointer member (the members' names on the arrow); a dashed arrow a kind the class's own code creates.

### The kinds of data

| Kind | Places | Bases | Fields |
| --- | --- | --- | --- |
| [`cAIQuadTree`](../../data-classes/stage-and-map/cAIQuadTree.md) |  | `cAITreeBase` | 4 |
| [`cAITreeBase::Node`](../../data-classes/stage-and-map/cAITreeBase.Node.md) |  | `MtObject` | 2 |
| `rNavigationMesh::MyDTI` |  | `MtDTI` | 0 |
| `rNavigationMesh::nodeData` |  | `MtObject` | 12 |
| `rNavigationMesh::nodeData::MyDTI` |  | `MtDTI` | 0 |
| `rNavigationMesh::nodeInfo` |  | `MtObject` | 2 |
| `rNavigationMesh::nodeInfo::MyDTI` |  | `MtDTI` | 0 |

### Fields of `rNavigationMesh`

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x80 | `mCoreHeader` | `rNavigationMesh::HEADER` | 16 |  |
| 0x90 | `mpQuadTree` | `cAIQuadTree*` |  |  |
| 0x98 | `mName` | `MtString` | 8 |  |
| 0xa0 | `mpPolygonVertex` | `MtVector3*` |  |  |
| 0xa8 | `mpNearWall` | `bool*` |  |  |
| 0xb0 | `mpWallDistance` | `u16*` |  |  |
| 0xb8 | `mNumberOfVertex` | `u32` |  |  |
| 0xc0 | `mpNode` | `rNavigationMesh::nodeData*` |  |  |
| 0xc8 | `mNumberOfNode` | `u32` |  |  |
| 0xd0 | `mpNodeInfo` | `rNavigationMesh::nodeInfo*` |  |  |
| 0xd8 | `mNumberOfNodeInfo` | `u32` |  |  |
| 0xdc | `mNumberOfTotalAttribute` | `u32` |  |  |
| 0xe0 | `mNumberOfTotalLink` | `u32` |  |  |
| 0xe4 | `mNumberOfTotalIndex` | `u32` |  |  |
| 0xe8 | `mpNodeBuffer` | `u32*` |  |  |

### Nested types

#### `rNavigationMesh::HEADER`

A struct of 16 bytes (0x10); no base.

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x0 | `magic` | `u32` |  |  |
| 0x4 | `version` | `u32` |  |  |
| 0x8 | `type` | `u32` |  |  |
| 0xc | `attributeBuffer` | `u32` |  |  |

#### `rNavigationMesh::MyDTI`

A class of 56 bytes (0x38); bases `MtDTI`.

No data members.

#### `rNavigationMesh::nodeData`

A class of 112 bytes (0x70); bases `MtObject`.

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x8 | `mIndex` | `s32` |  |  |
| 0x10 | `mpAttribute` | `u32*` |  |  |
| 0x18 | `mNumberOfAttribute` | `u32` |  |  |
| 0x20 | `mDir` | `MtVector3` | 16 |  |
| 0x30 | `mLength` | `f32` |  |  |
| 0x38 | `mpCAttribute` | `u32*` |  |  |
| 0x40 | `mNumberOfCAttribute` | `u32` |  |  |
| 0x48 | `mPolygonArea` | `rNavigationMesh::nodeData::PolygonArea` | 16 |  |
| 0x58 | `mpLinkInformation` | `rNavigationMesh::nodeData::LinkInfo*` |  |  |
| 0x60 | `mNumberOfLink` | `u32` |  |  |
| 0x64 | `mConnect` | `bool` |  |  |
| 0x65 | `mNoMemFree` | `bool` |  |  |

#### `rNavigationMesh::nodeData::LinkInfo`

A struct of 24 bytes (0x18); no base.

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x0 | `mLinkNodeIndex` | `s32` |  |  |
| 0x4 | `mAttribute` | `u32` |  |  |
| 0x8 | `mPortalNumber` | `u32` |  |  |
| 0xc | `mLinkCost` | `f32` |  |  |
| 0x10 | `mSize` | `f32` |  |  |
| 0x14 | `mHeight` | `f32` |  |  |

#### `rNavigationMesh::nodeData::MyDTI`

A class of 56 bytes (0x38); bases `MtDTI`.

No data members.

#### `rNavigationMesh::nodeData::PolygonArea`

A struct of 16 bytes (0x10); no base.

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x0 | `mpVertexIndex` | `s32*` |  |  |
| 0x8 | `mNumberOfIndex` | `u32` |  |  |

#### `rNavigationMesh::nodeInfo`

A class of 48 bytes (0x30); bases `MtObject`.

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x8 | `mNodeOffset` | `u32` |  |  |
| 0x10 | `mAABB` | `MtAABB` | 32 |  |

#### `rNavigationMesh::nodeInfo::MyDTI`

A class of 56 bytes (0x38); bases `MtDTI`.

No data members.

### Types reached

| Type | Fields | Size | Page |
| --- | --- | --- | --- |
| `cAIObject` | 0 | 8 | [`cAIObject`](../../data-classes/shared/cAIObject.md) |
| `cAIQuadTree` | 4 | 208 | [`cAIQuadTree`](../../data-classes/stage-and-map/cAIQuadTree.md) |
| `cAITask` | 17 | 136 | [`cAITask`](../../data-classes/stage-and-map/cAITask.md) |
| `cAITaskJobPrim` | 5 | 48 | [`cAITaskJobPrim`](../../data-classes/stage-and-map/cAITaskJobPrim.md) |
| `cAITaskJobPrimList` | 2 | 24 | [`cAITaskJobPrimList`](../../data-classes/stage-and-map/cAITaskJobPrimList.md) |
| `cAITreeBase` | 5 | 160 | [`cAITreeBase`](../../data-classes/stage-and-map/cAITreeBase.md) |
| `cAITreeBase::Node` | 2 | 24 | [`cAITreeBase::Node`](../../data-classes/stage-and-map/cAITreeBase.Node.md) |
| `cAITreeBase::Node::ObjectList` | 2 | 16 | [`cAITreeBase::Node::ObjectList`](../../data-classes/stage-and-map/cAITreeBase.Node.ObjectList.md) |
| `nAI::TaskPerformanceInfo` | 6 | 40 | [`nAI::TaskPerformanceInfo`](../../data-classes/stage-and-map/nAI.TaskPerformanceInfo.md) |
| `nAI::TaskPerformanceInfo::LOD` | 3 | 24 | [`nAI::TaskPerformanceInfo::LOD`](../../data-classes/stage-and-map/nAI.TaskPerformanceInfo.LOD.md) |

### Readers

- `cAIAStar::createJobList` (`shared/cAI.cpp`)
- `cAINavPathTrace::createJobList` (`rPawnAIAction/cAIPathTrace.cpp`)
- `cAIObject::MyDTI::newInstance` (`shared/cAIObject.cpp`)
- `cAISvNavPathFinding::setNavCell` (`shared/cAISvPathFinding.cpp`)
- `cAISvNavPathFinding::setNavigationMesh` (`shared/cAISvPathFinding.cpp`)
- `cAISvNavPathFinding::setTree` (`shared/cAISvPathFinding.cpp`)
- `cAITaskJobPrimList::MyDTI::newInstance` (`shared/cAITask.cpp`)
- `cAITreeBase::MyDTI::newInstance` (`shared/cAI.cpp`)
- `cAITreeBase::Node::MyDTI::newInstance` (`shared/cAI.cpp`)
- `nAI::TaskPerformanceInfo::MyDTI::newInstance` (`rNavigationMesh/nAITaskPerformance.cpp`)
- `rStageInfo::setNaviMesh` (`rStageInfo/rStageInfo.cpp`)
- `sAI::entryBackgroundTask` (`shared/sAI.cpp`)
- `sAI::getTaskPerformanceInfo` (`shared/sAI.cpp`)
- `sAI::removeBackgroundTask` (`shared/sAI.cpp`)
- `sAI::searchTaskPerformanceInfo` (`shared/sAI.cpp`)
- `sAI::setTaskPerformanceInfo` (`shared/sAI.cpp`)
- `sAIExt::setNavigationMesh` (`shared/sAIExt.cpp`)

<!-- data-model:generated end -->

### Statistics

<!-- data-model:statistics begin -->
<!-- data-model:statistics end -->

## References

```mermaid
--8<-- "diagrams/classes-navigationmesh.mmd"
```

Blue: framework classes (`XFramework` headers); green: game classes (`DD_ONLINE` headers); amber: the file. An arrow points from a holder to what it holds or reads, labelled with its edge kinds (member, inner, load-call, file path, DTI in files). The archive and index classes are left out.

| Direction | Class | Kind |
| --- | --- | --- |
| held by | [rStageInfo](rStageInfo.md) | member `rStageInfo::mprNaviMesh`; 11 paths in 11 of 24 sampled files; inner resource (126 on the harness) |
| named by | [rStageCustomPartsEx](rStageCustomPartsEx.md) | 616 paths in 24 of 24 sampled files |
| named by | [rStageJoint](rStageJoint.md) | 28 paths in 3 of 8 sampled files |
| named by | [rStageCustomParts](rStageCustomParts.md) | 20 paths in 5 of 5 files |
| held by | [rArchive](../archive-and-container/rArchive.md) | entries of the `stage/*.arc` archives |

## Sample files

| File | Bytes | Folder |
| --- | --- | --- |
| `nativePC/rom/stage/pd000/pd000_00/scr/pd/pd000/etc/pd000_00_nav.nav` | 159,152 | `stage/pd000/pd000_00/scr/pd/pd000/etc` |
| `nativePC/rom/stage/st0100/st0100_06/scr/fd/etc/ma006_nav.nav` | 1,627,633 | `stage/st0100/st0100_06/scr/fd/etc` |
| `stage/pd000/pd000_00.arc:scr\pd\pd000\etc\pd000_00_nav` | 23,104 packed, 159,152 unpacked | `nativePC/rom/stage/pd000` |
