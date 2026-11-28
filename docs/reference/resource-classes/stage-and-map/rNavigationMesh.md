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
| DTI id | `0x4ef19843` |
| Base chain | `rNavigationMesh : rAIPathBase : cResource : MtObject` |
| Category | [Stage and map](index.md) |
| Header | `recompilation/src/XFramework/rNavigationMesh.h` |

## Status

| | |
| --- | --- |
| In scope | yes: no layout difference recorded |
| Files | 438 loose files; 438 archive entries |
| Load and save code | load: out of line; save: out of line |
| Load | 438 of 438 files |
| Save | 438 of 438 round-trip through its own save |
| Status | whole |

## Inner workings

`rNavigationMesh::load` (0x11da680) reads through an `MtDataReader` sized by `sResource`'s `mRNavigationMeshDataReaderBufferSizeKB`:

1. `mCoreHeader`: `u32` `magic` (0x56414E, `NAV\0`), `version` (33), `type`, `attributeBuffer`. Anything but that magic and version fails the load.
2. `loadNavigation` (0x11da780, a harness-verified body): a `u32` length and the mesh's name, then `mNumberOfVertex`, `mNumberOfNode` and `mNumberOfNodeInfo`, then the vertices (three `f32` each, with a near-wall flag and a wall distance) and the nodes with their polygons, attributes and links.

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
