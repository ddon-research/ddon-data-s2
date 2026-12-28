---
status: reconstructed
---

# rOccluderEx

The game's list of occluder areas for a [stage](../../glossary.md#stage): an [XFS](../../glossary.md#xfs) object graph whose entries name the [rOccluder](rOccluder.md) files to use per area *([inferred](../../glossary.md#inferred) from the member `mAreaList` and the 46 `.occ` paths in its files)*.

## At a glance

| | |
| --- | --- |
| Extension | `.oce` |
| Version | `DATA_VERSION` 1, as the [XFS](../../formats/xfs.md) minor version (`u16` at 0x6); the PC files are XFS 15.1 |
| [DTI](../../glossary.md#dti) id | `0x151b711a` |
| [Base chain](../../glossary.md#base-chain) | `rOccluderEx : cResource : MtObject` |
| Category | [Stage and map](index.md) |
| Header | [`recompilation/src/DD_ONLINE/prog/rOccluderExt.h`](/recompilation/src/DD_ONLINE/prog/rOccluderExt.h) |

## Status

| | |
| --- | --- |
| In scope | yes: the host translates the PC layout at staging (32-bit XFS, `xfs::to_ps4`) |
| Files | 17 loose files; 17 archive entries |
| [Load and save](../../glossary.md#load-and-save) code | load: out-of-line; save: out-of-line |
| Load | 17 of 17 files, after translation |
| Save | own 17 of 17 |
| [Status](../../glossary.md#whole) | whole |

## Inner workings

`rOccluderEx::load` (0x6b16b0) is one call: `MtSerializer::deserializeBinary` with version 1 and `MODE_STATE`, into the object itself, so the file sets `mAreaList` and the rest of the object's properties ([XFS](../../formats/xfs.md)). `rOccluderEx::save` (0x6b1740) is `serializeBinary` with the same version and mode.

## Data model

The extended occluder divides a stage into named areas, each entered through its zone shapes and each with its own [rOccluder](rOccluder.md), so the set of occluders changes with where the camera is *(inferred: the names)*. 17 stages have one.

<!-- data-model:generated begin -->
The classes `rOccluderEx` holds its data in: 4 types with 10 fields; of the types, its own code names 3 directly. Generated from the reconstruction's layout records; the *Meaning* and *Places* cells and the text outside this block are written by hand, the rest is not edited by hand.

```mermaid
--8<-- "diagrams/data-model-rOccluderEx.mmd"
```

Green: game classes, the resource class and the classes its data is held in; blue: the MT framework; amber: the other resources a member names. A hollow arrow points from a class to its base; a filled diamond marks a member the class holds by value, a plain arrow a pointer member (the members' names on the arrow); a dashed arrow a kind the class's own code creates.

### The kinds of data

| Kind | Places | Bases | Fields |
| --- | --- | --- | --- |
| `rOccluderEx::MyDTI` | No file data: the class's run-time type descriptor (`MtDTI`), which creates and names its instances. | `MtDTI` | 0 |
| [`sOccluderEx::Area`](../../data-classes/stage-and-map/sOccluderEx.Area.md) | An area with its own occluder set, entered through its shapes. | `MtObject` | 5 |
| [`sOccluderEx::Shape`](../../data-classes/stage-and-map/sOccluderEx.Shape.md) | A shape of such an area. | `MtObject` | 3 |

### Fields of `rOccluderEx`

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x70 | `mAreaList` | `MtArray` | 32 | The areas. |

### Nested types

#### `rOccluderEx::MyDTI`

A class of 56 bytes (0x38); bases `MtDTI`.

No data members.

### Types reached

| Type | Fields | Size | Page |
| --- | --- | --- | --- |
| `nZone::ShapeInfoBase` | 2 | 16 | [`nZone::ShapeInfoBase`](../../data-classes/stage-and-map/nZone.ShapeInfoBase.md) |
| `sOccluderEx::Area` | 5 | 72 | [`sOccluderEx::Area`](../../data-classes/stage-and-map/sOccluderEx.Area.md) |
| `sOccluderEx::Shape` | 3 | 24 | [`sOccluderEx::Shape`](../../data-classes/stage-and-map/sOccluderEx.Shape.md) |

### Other resources it names

- [`rOccluder`](rOccluder.md)

### Readers

- `AreaHitShape::createShape` (`recompilation/src/DD_ONLINE/prog/cAreaHit.cpp`)
- `AreaHitShape::getZone` (`recompilation/src/DD_ONLINE/prog/cAreaHit.cpp`)
- `AreaHitShape::operator=` (`recompilation/src/DD_ONLINE/prog/cAreaHit.cpp`)
- `AreaHitShape::setZone` (`recompilation/src/DD_ONLINE/prog/cAreaHit.cpp`)
- `cGroupParam::isLoadAreaInside` (`recompilation/src/DD_ONLINE/prog/rLayoutGroupParam.cpp`)
- `cSoundLayoutInfo::getOriginalShape` (`recompilation/src/DD_ONLINE/prog/uSoundZoneBase.cpp`)
- `cZoneLayout::cDynamicBVHMaster::update` (`recompilation/src/XFramework/cZoneLayout.cpp`)
- `cZoneMultiStack::isContactShape` (`recompilation/src/DD_ONLINE/prog/cZoneListenerMulti.cpp`)
- `nSoundZone::getShapeFromZoneLayout` (`recompilation/src/generated/shared/nSoundZone.cpp`)
- `nZone::ShapeInfoAABB::copy` (`recompilation/src/XFramework/nZone.cpp`)
- `nZone::ShapeInfoAABB::movePosition` (`recompilation/src/XFramework/nZone.cpp`)
- `nZone::ShapeInfoAABB::mulMatrix` (`recompilation/src/XFramework/nZone.cpp`)
- `nZone::ShapeInfoArea::copy` (`recompilation/src/XFramework/nZone.cpp`)
- `nZone::ShapeInfoArea::movePosition` (`recompilation/src/XFramework/nZone.cpp`)
- `nZone::ShapeInfoArea::mulMatrix` (`recompilation/src/XFramework/nZone.cpp`)
- `nZone::ShapeInfoArea::mulMatrixByRotTransXYZ` (`recompilation/src/XFramework/nZone.cpp`)
- `nZone::ShapeInfoArea::rotation` (`recompilation/src/XFramework/nZone.cpp`)
- `nZone::ShapeInfoArea::rotationAngle` (`recompilation/src/XFramework/nZone.cpp`)
- `nZone::ShapeInfoCapsule::copy` (`recompilation/src/XFramework/nZone.cpp`)
- `nZone::ShapeInfoCapsule::movePosition` (`recompilation/src/XFramework/nZone.cpp`)
- `nZone::ShapeInfoCapsule::mulMatrix` (`recompilation/src/XFramework/nZone.cpp`)
- `nZone::ShapeInfoCapsule::rotation` (`recompilation/src/XFramework/nZone.cpp`)
- `nZone::ShapeInfoCone::copy` (`recompilation/src/XFramework/nZone.cpp`)
- `nZone::ShapeInfoCone::movePosition` (`recompilation/src/XFramework/nZone.cpp`)
- `nZone::ShapeInfoCone::mulMatrix` (`recompilation/src/XFramework/nZone.cpp`)
- and 45 more

<!-- data-model:generated end -->

### Statistics

<!-- data-model:statistics begin -->
No value source: the reconstruction's own `load` ran over 17 files of this class, and no value of them is recorded; ddon-extractor's JSON has none of them. Generated from the client's files; do not edit by hand.

<!-- data-model:statistics end -->

## References

| Direction | Class | Kind |
| --- | --- | --- |
| names | [rOccluder](rOccluder.md) | 46 paths in 17 of 17 files; inner resource (46 on the [harness](../../glossary.md#harness)) |
| held by | [rStageInfo](rStageInfo.md) | member `rStageInfo::mprOCC`; inner resource (17 on the harness) |
| held by | [rArchive](../archive-and-container/rArchive.md) | entries of the `stage/*.arc` archives |

## Layout differences

The PC files are 32-bit XFS: 4-byte offsets and smaller property records. The host converts them to the PS4 layout with `xfs::to_ps4` before the PS4 load reads them ([PS4 and PC layouts](../../../explanation/resources/ps4-and-pc.md)).

## Sample files

| File | Bytes | Folder |
| --- | --- | --- |
| `nativePC/rom/stage/st0200/st0200/scr/lb/lb000/etc/lb000_occ00.oce` | 2,934 | `stage/st0200/st0200/scr/lb/lb000/etc` |
| `nativePC/rom/stage/st0213/st0213/scr/lb/lb011/etc/st0213.oce` | 495 | `stage/st0213/st0213/scr/lb/lb011/etc` |
| `stage/st0200/st0200.arc:scr\lb\lb000\etc\lb000_occ00` | 1,024 packed, 2,934 unpacked | `nativePC/rom/stage/st0200` |

One file as a JSON document of the client's text dump, with the names the client's own tables give its ids and enum values beside them: [`client/02030004-v2/stage/st0200/st0200/scr/lb/lb000/etc/lb000_occ00.oce.json`](/client/02030004-v2/stage/st0200/st0200/scr/lb/lb000/etc/lb000_occ00.oce.json).
