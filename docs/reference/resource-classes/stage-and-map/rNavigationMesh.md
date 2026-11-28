---
status: reconstructed
---

# rNavigationMesh

A [stage](../../glossary.md#stage) part's navigation mesh for the AI's path finding: vertices, polygon nodes with their attributes, and the links between nodes with costs, sizes and heights *(the framework's class; [inferred](../../glossary.md#inferred) from the members `mpPolygonVertex`, `nodeData`, `mLinkCost`, `mPortalNumber`)*.

## At a glance

| | |
| --- | --- |
| Extension | `.nav` |
| Version | `DATA_VERSION` 33 (`u32` at 0x4, after the magic `NAV\0`) |
| [DTI](../../glossary.md#dti) id | `0x4ef19843` |
| [Base chain](../../glossary.md#base-chain) | `rNavigationMesh : rAIPathBase : cResource : MtObject` |
| Category | [Stage and map](index.md) |
| Header | `recompilation/src/XFramework/rNavigationMesh.h` |

## Status

| | |
| --- | --- |
| In scope | yes: no layout difference recorded |
| Files | 438 loose files; 438 archive entries |
| [Load and save](../../glossary.md#load-and-save) code | load: out of line; save: out of line |
| Load | 438 of 438 files |
| Save | 438 of 438 [round-trip](../../glossary.md#round-trip) through its own save |
| [Status](../../glossary.md#whole) | whole |

## Inner workings

`rNavigationMesh::load` (0x11da680) reads through an `MtDataReader` sized by `sResource`'s `mRNavigationMeshDataReaderBufferSizeKB`:

1. `mCoreHeader`: `u32` `magic` (0x56414E, `NAV\0`), `version` (33), `type`, `attributeBuffer`. Anything but that magic and version fails the load.
2. `loadNavigation` (0x11da780, a [harness-verified body](../../glossary.md#harness-verified)): a `u32` length and the mesh's name, then `mNumberOfVertex`, `mNumberOfNode` and `mNumberOfNodeInfo`, then the vertices (three `f32` each, with a near-wall flag and a wall distance) and the nodes with their polygons, attributes and links.

`rAIPathBase::load` (0x11e9180) is the base's part. `rNavigationMesh::save` (0x11db790, a recorded body) writes the header, with `attributeBuffer` recomputed from the nodes' attribute, index and link counts, then calls `saveNavigation` (0x11db870).

## Sample values

`nativePC/rom/stage/pd000/pd000_00/scr/pd/pd000/etc/pd000_00_nav.nav` (159,152 bytes): 544 records in the extractor's `Node` list, the first 5 shown. Decoded by [ddon-extractor](../../glossary.md#ddon-extractor)'s JSON export: the [harness](../../glossary.md#harness)'s field dump does not cover this file, so the columns are the extractor's names, not the layout's members.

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

A navigation mesh is the ground the AI can walk on, as a graph: convex polygons (nodes) over shared vertices, with attributes per node and links from each node to its neighbours carrying a cost, a width and a height for path finding. A stage names its mesh in [rStageInfo](rStageInfo.md) (`…\etc\rm004_01_nav`), and a stage part in its parts record. [Zones and navigation](../../../explanation/resources/stage-zones-and-navigation.md) explains how the mesh and the zones divide a stage.

<!-- data-model:generated begin -->
The classes `rNavigationMesh` holds its data in, from the DWARF layout records: 18 types with 72 fields, 7 of them created by its own code. This block is generated (`cargo xtask data-model`); the *Meaning* and *Places* cells and the text outside it are written by hand.

```mermaid
--8<-- "diagrams/data-model-rNavigationMesh.mmd"
```

Green: game classes, the resource class and the classes its data is held in; blue: the MT framework; amber: the other resources a member names. A hollow arrow points from a class to its base; a filled diamond marks a member the class holds by value, a plain arrow a pointer member (the members' names on the arrow); a dashed arrow a kind the class's own code creates.

### The kinds of data

| Kind | Places | Bases | Fields |
| --- | --- | --- | --- |
| [`cAIQuadTree`](../../data-classes/stage-and-map/cAIQuadTree.md) | The quad tree over the nodes' boxes that finds the node under a point *(inferred: the names)*. | `cAITreeBase` | 4 |
| [`cAITreeBase::Node`](../../data-classes/stage-and-map/cAITreeBase.Node.md) | A cell of that tree with the objects (nodes) in it. | `MtObject` | 2 |
| `rNavigationMesh::MyDTI` | No file data: the class's run-time type descriptor (`MtDTI`), which creates and names its instances. | `MtDTI` | 0 |
| `rNavigationMesh::nodeData` | One node of the mesh: a convex polygon the AI can stand on, its attributes and its links to the neighbouring nodes. | `MtObject` | 12 |
| `rNavigationMesh::nodeData::MyDTI` | No file data: the class's run-time type descriptor (`MtDTI`), which creates and names its instances. | `MtDTI` | 0 |
| `rNavigationMesh::nodeInfo` | A node's offset with its bounding box, for the quad tree *(inferred: the members)*. | `MtObject` | 2 |
| `rNavigationMesh::nodeInfo::MyDTI` | No file data: the class's run-time type descriptor (`MtDTI`), which creates and names its instances. | `MtDTI` | 0 |

### Fields of `rNavigationMesh`

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x80 | `mCoreHeader` | `rNavigationMesh::HEADER` | 16 | The file header: magic `NAV\0`, version 33, type, and the size of the node buffer. |
| 0x90 | `mpQuadTree` | `cAIQuadTree*` |  | The quad tree built over the nodes. |
| 0x98 | `mName` | `MtString` | 8 | The mesh's name: a `u32` length and that many characters, the first read of `loadNavigation`. |
| 0xa0 | `mpPolygonVertex` | `MtVector3*` |  | The mesh's vertices, three `f32` each, `mNumberOfVertex` of them. |
| 0xa8 | `mpNearWall` | `bool*` |  | Per vertex: the vertex lies near a wall. Read (a `u8`, 1 for true) only when the byte after the counts is 1. |
| 0xb0 | `mpWallDistance` | `u16*` |  | Per vertex: its distance to the wall, a `u16`, read with `mpNearWall`. |
| 0xb8 | `mNumberOfVertex` | `u32` |  | How many vertices. |
| 0xc0 | `mpNode` | `rNavigationMesh::nodeData*` |  | The nodes, `mNumberOfNode` of them. |
| 0xc8 | `mNumberOfNode` | `u32` |  | How many nodes. |
| 0xd0 | `mpNodeInfo` | `rNavigationMesh::nodeInfo*` |  | The node infos, `mNumberOfNodeInfo` of them. |
| 0xd8 | `mNumberOfNodeInfo` | `u32` |  | How many node infos. |
| 0xdc | `mNumberOfTotalAttribute` | `u32` |  | All nodes' attributes together *(inferred: the name; `save` sums them into `attributeBuffer`)*. |
| 0xe0 | `mNumberOfTotalLink` | `u32` |  | All nodes' links together *(inferred: the name)*. |
| 0xe4 | `mNumberOfTotalIndex` | `u32` |  | All nodes' polygon indices together *(inferred: the name)*. |
| 0xe8 | `mpNodeBuffer` | `u32*` |  | One `u32` buffer of `attributeBuffer` words that holds every node's attributes, polygon indices and links; the nodes point into it. |

### Nested types

#### `rNavigationMesh::HEADER`

A struct of 16 bytes (0x10); no base.

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x0 | `magic` | `u32` |  | `NAV\0` (0x56414E); any other fails the load. |
| 0x4 | `version` | `u32` |  | 33; any other fails the load. |
| 0x8 | `type` | `u32` |  | The mesh's type *(inferred: the name)*. |
| 0xc | `attributeBuffer` | `u32` |  | The words of `mpNodeBuffer`; `save` recomputes it from the nodes. |

#### `rNavigationMesh::MyDTI`

A class of 56 bytes (0x38); bases `MtDTI`.

No data members.

#### `rNavigationMesh::nodeData`

A class of 112 bytes (0x70); bases `MtObject`.

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x8 | `mIndex` | `s32` |  | The node's index, an `s32`, the node's first read. |
| 0x10 | `mpAttribute` | `u32*` |  | The node's attributes, words in `mpNodeBuffer` *(inferred: the kinds of ground, from the name)*. |
| 0x18 | `mNumberOfAttribute` | `u32` |  | How many, a `u32`. |
| 0x20 | `mDir` | `MtVector3` | 16 | A direction of the node *(inferred: the name)*. |
| 0x30 | `mLength` | `f32` |  | A length along `mDir` *(inferred: the name)*. |
| 0x38 | `mpCAttribute` | `u32*` |  | A second attribute list, in `mpNodeBuffer` *(inferred: the name)*. |
| 0x40 | `mNumberOfCAttribute` | `u32` |  | How many, a `u8`. |
| 0x48 | `mPolygonArea` | `rNavigationMesh::nodeData::PolygonArea` | 16 | The node's polygon: indices into `mpPolygonVertex`. |
| 0x58 | `mpLinkInformation` | `rNavigationMesh::nodeData::LinkInfo*` |  | The node's links, six words each in `mpNodeBuffer`. |
| 0x60 | `mNumberOfLink` | `u32` |  | How many links, a `u32`. |
| 0x64 | `mConnect` | `bool` |  | The node is connected, a `u8` (1 for true) after the attributes *(inferred: the name)*. |
| 0x65 | `mNoMemFree` | `bool` |  | Not in the file: `loadNavigation` sets it, since the node's arrays live in `mpNodeBuffer`. |

#### `rNavigationMesh::nodeData::LinkInfo`

A struct of 24 bytes (0x18); no base.

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x0 | `mLinkNodeIndex` | `s32` |  | The node the link leads to. |
| 0x4 | `mAttribute` | `u32` |  | The link's attribute *(inferred: what may cross it, from the name)*. |
| 0x8 | `mPortalNumber` | `u32` |  | The edge (portal) shared with that node *(inferred: the name)*. |
| 0xc | `mLinkCost` | `f32` |  | The cost of crossing, for path finding *(inferred: the name)*. |
| 0x10 | `mSize` | `f32` |  | The width of the passage *(inferred: the name)*. |
| 0x14 | `mHeight` | `f32` |  | The height of the passage *(inferred: the name)*. |

#### `rNavigationMesh::nodeData::MyDTI`

A class of 56 bytes (0x38); bases `MtDTI`.

No data members.

#### `rNavigationMesh::nodeData::PolygonArea`

A struct of 16 bytes (0x10); no base.

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x0 | `mpVertexIndex` | `s32*` |  | The polygon's vertices, indices into `mpPolygonVertex`. |
| 0x8 | `mNumberOfIndex` | `u32` |  | How many, a `u32`. |

#### `rNavigationMesh::nodeInfo`

A class of 48 bytes (0x30); bases `MtObject`.

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x8 | `mNodeOffset` | `u32` |  | The node's position in the node array *(inferred: the name)*. |
| 0x10 | `mAABB` | `MtAABB` | 32 | The node's bounding box. |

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
