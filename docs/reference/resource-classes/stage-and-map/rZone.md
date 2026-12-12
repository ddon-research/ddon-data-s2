---
status: partial
---

# rZone

A set of shapes laid out in space, grouped and indexed for fast lookup, that the game uses to switch behaviour by place: sound zones, light and fog zones, effect zones, indoor zones *([inferred](../../glossary.md#inferred) from the members `mpLayoutElements`, `mpGroupManagerArray`, `mpGrid` and from the members that hold it, such as `rStageInfo::mprSoundZone` and `rSoundAreaInfo::mpSndZoneRes`)*. With 3,141 files it is the most common class in this category.

## At a glance

| | |
| --- | --- |
| Extension | `.zon` |
| Version | `DATA_VERSION` 2016020100 (`u32` at 0x4, after the magic `DATA_MAGIC`, 0x6e6f7a, `zon\0`) |
| [DTI](../../glossary.md#dti) id | `0x1b520b68` |
| [Base chain](../../glossary.md#base-chain) | `rZone : cResource : MtObject` |
| Category | [Stage and map](index.md) |
| Header | [`recompilation/src/XFramework/rZone.h`](/recompilation/src/XFramework/rZone.h) |

## Status

!!! warning "Partial"
    2,742 of 3,141 files load; for the other 399 the load, after the host's translation, reads past the end of the translated data. The files themselves are whole: a reader of the PC format reads and rewrites all 3,141 byte for byte. Every file [round-trips](../../glossary.md#round-trip) through the derived save.

| | |
| --- | --- |
| In scope | yes: the host translates the PC layout at staging (32-bit [XFS](../../glossary.md#xfs), `xfs::to_ps4`) |
| Files | 3,141 loose files; 3,141 archive entries |
| [Load and save](../../glossary.md#load-and-save) code | load: out-of-line; save: out-of-line |
| Load | 2,742 of 3,141 files, after translation; 399 end in an empty read |
| Save | 2,687 round-trip through its own save; 3,141 of 3,141 through the derived save |
| [Status](../../glossary.md#whole) | partial: 2,742 of 3,141 files load |

## Inner workings

`rZone::load` (0x1220020, an [approximate body](../../glossary.md#approximate-body) that the [harness](../../glossary.md#harness) verifies) reads through an `MtDataReader`:

1. `u32` magic and `u32` version, compared with `DATA_MAGIC` and `DATA_VERSION`.
2. `mBroadPhaseMode` (`u32`), then the category: a `u32` length and that many characters into `mCategoryName`, `mCategoryDtiID` and `mCategoryAttribute`.
3. A `cMemoryHeader` by its own `load`, from which `bulkMemoryAllocate` and `divideMemory` size every array that follows.
4. `mContentsPool`, then each of `mLayoutElementsNum` layout elements by `loadBinary`, then each of `mGroupManagerArrayNum` group managers by `loadBinary`.
5. When `mBroadPhaseMode` is 2: the grid (`mpGrid->load`) and one grid register record per layout element.
6. `mpGlobalLayoutIndexArray` and `mpUniqueIDTable`, each a block of `u32`.

`rZone::save` (0x1221000, a recorded body) writes the same, rebuilding the memory header from the object with `importMemoryInfo`.

## Data model

A zone file divides space into shapes that switch something by place: sound (the `occ_`, `seg_` and `tri_` files of a [stage](../../glossary.md#stage)'s sounds), light and fog, effects, indoor and outdoor, units. Each layout element is one shape (a box over four ground points, a sphere, a box and so on) with a priority and an id into the contents pool, which holds what the element carries; group managers let a set of elements be switched as one, and a grid makes finding them fast. The category name at the head of the file says what kind of contents it holds. [Zones and navigation](../../../explanation/resources/stage-zones-and-navigation.md) explains the shapes and their users.

<!-- data-model:generated begin -->
The classes `rZone` holds its data in: 22 types with 116 fields; of the types, its own code names 8 directly. Generated from the reconstruction's layout records; the *Meaning* and *Places* cells and the text outside this block are written by hand, the rest is not edited by hand.

```mermaid
--8<-- "diagrams/data-model-rZone.mmd"
```

Green: game classes, the resource class and the classes its data is held in; blue: the MT framework; amber: the other resources a member names. A hollow arrow points from a class to its base; a filled diamond marks a member the class holds by value, a plain arrow a pointer member (the members' names on the arrow); a dashed arrow a kind the class's own code creates.

### The kinds of data

| Kind | Places | Bases | Fields |
| --- | --- | --- | --- |
| [`cGridCollision`](../../data-classes/shared/cGridCollision.md) | The grid over the layout elements when `mBroadPhaseMode` is 2, with one register record per element. | `MtObject` | 19 |
| [`nZone::cLayoutElement`](../../data-classes/stage-and-map/nZone.cLayoutElement.md) | One zone shape placed in the space, with its priority, its group and the contents it carries. | `MtObject` | 16 |
| `rZone::MyDTI` | No file data: the class's run-time type descriptor (`MtDTI`), which creates and names its instances. | `MtDTI` | 0 |
| `rZone::cGroupManager` | A group of layout elements, which a user can switch on and off as one *(inferred: `cZoneLayout::cInGameGroupManager::mFlgEnable`)*. | `MtObject` | 10 |
| `rZone::cGroupManager::MyDTI` | No file data: the class's run-time type descriptor (`MtDTI`), which creates and names its instances. | `MtDTI` | 0 |
| `rZone::cMemoryHeader` | The counts at the head of the file that size every array. |  | 8 |
| `rZone::cMemoryHeader::cGroupInfo` | A group's counts. |  | 3 |
| `rZone::cMemoryHeader::cLayoutInfo` | A layout element's shape kind, so the load can allocate it. |  | 1 |

### Fields of `rZone`

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x70 | `mCategoryVersion` | `u32` |  | *Not in the file:* `rZone::load` does not read it. The version of the category's contents *(inferred: the name)*. |
| 0x74 | `mCategoryAttribute` | `u32` |  | The category's attribute word, read after `mCategoryDtiID`. |
| 0x78 | `mCategoryName` | `MtString` | 8 | The category of zone: a `u32` length and its characters, the class the zone's contents are for (sound, light and fog, effect, unit control) *(inferred: the zone users that read it)*. |
| 0x80 | `mCategoryDtiID` | `u32` |  | The DTI id of the contents' class; `rStageCustomPartsEx` files name 562 such ids. |
| 0x88 | `mpLayoutElements` | `nZone::cLayoutElement*` |  | The layout elements, each read by `loadBinary`. |
| 0x90 | `mLayoutElementsNum` | `u32` |  | How many, from the memory header. |
| 0x94 | `mGlobalLayoutIndexArrayNum` | `u32` |  | How many elements have a global shape, tested everywhere *(inferred: `SHAPE_TYPE_GLOBAL`)*. |
| 0x98 | `mpGlobalLayoutIndexArray` | `u32*` |  | Their indices, a block of `u32` near the end. |
| 0xa0 | `mContentsPool` | `nZone::cContentsPool` | 48 | The contents the elements carry, read before the elements. |
| 0xd0 | `mpUniqueIDTable` | `u32*` |  | One unique id per element, the last block of `u32` *(inferred: the name)*. |
| 0xd8 | `mUniqueIDTableNum` | `u32` |  | How many. |
| 0xe0 | `mpGroupManagerArray` | `rZone::cGroupManager*` |  | The groups, each read by `loadBinary` after the elements. |
| 0xe8 | `mGroupManagerArrayNum` | `u32` |  | How many. |
| 0xec | `mBroadPhaseMode` | `u32` |  | How the elements are found: 2 reads a grid (`mpGrid`); the first word after the version. |
| 0xf0 | `mpGrid` | `cGridCollision*` |  | The grid, with mode 2. |
| 0xf8 | `mpGridRegisterInfo` | `cGridCollisionRegistInfo*` |  | One grid register record per element, with mode 2. |

### Nested types

#### `rZone::MyDTI`

A class of 56 bytes (0x38); bases `MtDTI`.

No data members.

#### `rZone::cGroupManager`

A class of 80 bytes (0x50); bases `MtObject`.

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x8 | `mpOwner` | `rZone*` |  | The zone it belongs to. |
| 0x10 | `mIndex` | `u32` |  | Its index in the zone. |
| 0x14 | `mGroupID` | `s32` |  | The group's id, which `nZone::cLayoutElement::mGroupID` names. |
| 0x18 | `mLayoutIndexArrayNum` | `u32` |  | How many elements are in the group. |
| 0x20 | `mpLayoutIndexArray` | `u32*` |  | Their indices. |
| 0x28 | `mGlobalLayoutIndexArrayNum` | `u32` |  | How many of them are global. |
| 0x30 | `mpGlobalLayoutIndexArray` | `u32*` |  | Their indices. |
| 0x38 | `mBroadPhaseMode` | `u32` |  | How the group's elements are found, as the zone's. |
| 0x40 | `mpGrid` | `cGridCollision*` |  | The group's own grid. |
| 0x48 | `mpGridRegisterInfo` | `cGridCollisionRegistInfo*` |  | Its register records. |

#### `rZone::cGroupManager::MyDTI`

A class of 56 bytes (0x38); bases `MtDTI`.

No data members.

#### `rZone::cMemoryHeader`

A class of 48 bytes (0x30); no base.

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x0 | `mLayoutInfoNum` | `u32` |  | How many layout elements. |
| 0x8 | `mpLayoutInfoArray` | `rZone::cMemoryHeader::cLayoutInfo*` |  | Each element's shape kind. |
| 0x10 | `mGlobalLayoutIndexArrayNum` | `u32` |  | How many global elements. |
| 0x14 | `mGroupInfoNum` | `u32` |  | How many groups. |
| 0x18 | `mpGroupInfoArray` | `rZone::cMemoryHeader::cGroupInfo*` |  | Each group's counts. |
| 0x20 | `mContentsPoolInfo` | `rZone::cMemoryHeader::cContentsPoolInfo` | 4 | The contents pool's counts. |
| 0x24 | `mUniqueIDTableNum` | `u32` |  | How many unique ids. |
| 0x28 | `mAllGridInfo` | `rZone::cMemoryHeader::cGridInfo` | 8 | The zone grid's counts. |

#### `rZone::cMemoryHeader::cContentsPoolInfo`

A class of 4 bytes (0x4); no base.

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x0 | `mContentsListNum` | `u32` |  | How many contents lists. |

#### `rZone::cMemoryHeader::cGridInfo`

A class of 8 bytes (0x8); no base.

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x0 | `mGridRegisterNum` | `u32` |  | How many grid register records. |
| 0x4 | `mGridCellNum` | `u32` |  | How many grid cells. |

#### `rZone::cMemoryHeader::cGroupInfo`

A class of 16 bytes (0x10); no base.

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x0 | `mRegisterLayoutNum` | `u32` |  | How many elements the group registers. |
| 0x4 | `mGlobalShapeNum` | `u32` |  | How many of its shapes are global. |
| 0x8 | `mGroupGridInfo` | `rZone::cMemoryHeader::cGridInfo` | 8 | The group grid's counts. |

#### `rZone::cMemoryHeader::cLayoutInfo`

A class of 4 bytes (0x4); no base.

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x0 | `mShapeType` | `u32` |  | The element's `nZone::ShapeInfoBase::SHAPE_TYPE`. |

### Types reached

| Type | Fields | Size | Page |
| --- | --- | --- | --- |
| `cDynamicBVHCollision` | 9 | 112 | [`cDynamicBVHCollision`](../../data-classes/stage-and-map/cDynamicBVHCollision.md) |
| `cDynamicBVHCollision::Node` | 6 | 64 | [`cDynamicBVHCollision::Node`](../../data-classes/stage-and-map/cDynamicBVHCollision.Node.md) |
| `cGridCollision` | 19 | 336 | [`cGridCollision`](../../data-classes/shared/cGridCollision.md) |
| `cGridCollision::StaticGridInfo` | 2 | 8 | [`cGridCollision::StaticGridInfo`](../../data-classes/shared/cGridCollision.StaticGridInfo.md) |
| `cGridCollision::cCellRegisterArrayBase` | 3 | 16 | [`cGridCollision::cCellRegisterArrayBase`](../../data-classes/shared/cGridCollision.cCellRegisterArrayBase.md) |
| `cGridCollisionRegistInfo` | 4 | 192 | [`cGridCollisionRegistInfo`](../../data-classes/shared/cGridCollisionRegistInfo.md) |
| `cZoneLayout` | 15 | 272 | [`cZoneLayout`](../../data-classes/stage-and-map/cZoneLayout.md) |
| `cZoneLayout::cDynamicBVHMaster` | 3 | 320 | [`cZoneLayout::cDynamicBVHMaster`](../../data-classes/stage-and-map/cZoneLayout.cDynamicBVHMaster.md) |
| `cZoneLayout::cInGameGroupManager` | 6 | 56 | [`cZoneLayout::cInGameGroupManager`](../../data-classes/stage-and-map/cZoneLayout.cInGameGroupManager.md) |
| `nCollision::cAllocaterIntermediate` | 0 | 8 | [`nCollision::cAllocaterIntermediate`](../../data-classes/stage-and-map/nCollision.cAllocaterIntermediate.md) |
| `nZone::ShapeInfoBase` | 2 | 16 | [`nZone::ShapeInfoBase`](../../data-classes/stage-and-map/nZone.ShapeInfoBase.md) |
| `nZone::cContentsPool` | 2 | 48 | [`nZone::cContentsPool`](../../data-classes/stage-and-map/nZone.cContentsPool.md) |
| `nZone::cContentsPool::cContentsList` | 4 | 128 | [`nZone::cContentsPool::cContentsList`](../../data-classes/stage-and-map/nZone.cContentsPool.cContentsList.md) |
| `nZone::cLayoutElement` | 16 | 88 | [`nZone::cLayoutElement`](../../data-classes/stage-and-map/nZone.cLayoutElement.md) |

### Other resources it names

- `rZone`

### Readers

- `AreaHitShape::getZone` (`recompilation/src/DD_ONLINE/prog/cAreaHit.cpp`)
- `AreaHitShape::setZone` (`recompilation/src/DD_ONLINE/prog/cAreaHit.cpp`)
- `cSoundGeneratorLayoutInfo::setContentsIndex` (`recompilation/src/DD_ONLINE/prog/uSoundGenerator.cpp`)
- `cSoundGeneratorListener::notified` (`recompilation/src/DD_ONLINE/prog/uSoundGenerator.cpp`)
- `cSoundLayoutInfo::getOriginalShape` (`recompilation/src/DD_ONLINE/prog/uSoundZoneBase.cpp`)
- `cSoundOcclusionLayoutInfo::setContentsIndex` (`recompilation/src/DD_ONLINE/prog/uSoundOcclusion.cpp`)
- `cSoundOcclusionListener::notified` (`recompilation/src/DD_ONLINE/prog/uSoundOcclusion.cpp`)
- `cSoundTriggerLayoutInfo::checkSetPanelType` (`recompilation/src/DD_ONLINE/prog/uSoundTrigger.cpp`)
- `cSoundTriggerLayoutInfo::setContentsIndex` (`recompilation/src/DD_ONLINE/prog/uSoundTrigger.cpp`)
- `cSoundTriggerListener::notified` (`recompilation/src/DD_ONLINE/prog/uSoundTrigger.cpp`)
- `cZoneListener::registerTargetZoneLayout` (`recompilation/src/XFramework/cZoneListener.cpp`)
- `cZoneListenerEffectColor::notified` (`recompilation/src/DD_ONLINE/prog/cZoneListenerEffect.cpp`)
- `cZoneListenerEffectEFL::getLayoutElement` (`recompilation/src/DD_ONLINE/prog/cZoneListenerEffect.cpp`)
- `cZoneListenerEffectEFL::notified` (`recompilation/src/DD_ONLINE/prog/cZoneListenerEffect.cpp`)
- `cZoneListenerLight::notified` (`recompilation/src/DD_ONLINE/prog/cZoneListenerLight.cpp`)
- `cZoneMultiListener::notified` (`recompilation/src/DD_ONLINE/prog/cZoneListenerMulti.cpp`)
- `cZoneMultiStack::addZone` (`recompilation/src/DD_ONLINE/prog/cZoneListenerMulti.cpp`)
- `cZoneMultiStack::createZoneContactInfo` (`recompilation/src/DD_ONLINE/prog/cZoneListenerMulti.cpp`)
- `cZoneMultiStack::isContactShape` (`recompilation/src/DD_ONLINE/prog/cZoneListenerMulti.cpp`)
- `cZoneMultiStackNode::setZone` (`recompilation/src/DD_ONLINE/prog/cZoneListenerMulti.cpp`)
- `cZoneUnitCtrl::callbackNotified` (`recompilation/src/DD_ONLINE/prog/cZoneUnitCtrl.cpp`)
- `nCollision::cCollisionNodeGroup::registDynamicBVHNode` (`recompilation/src/XFramework/nCollisionNode.cpp`)
- `nSoundZone::getContentsFromLayout` (`recompilation/src/generated/shared/nSoundZone.cpp`)
- `nSoundZone::getContentsFromZoneLayout` (`recompilation/src/generated/shared/nSoundZone.cpp`)
- `nSoundZone::getLayoutInfoFromZoneLayout` (`recompilation/src/generated/shared/nSoundZone.cpp`)
- and 109 more

<!-- data-model:generated end -->

### Statistics

<!-- data-model:statistics begin -->
No value source: the reconstruction's own `load` ran over 3,141 files of this class, and no value of them is recorded; ddon-extractor's JSON has none of them. Generated from the client's files; do not edit by hand.

<!-- data-model:statistics end -->

## References

rZone has 12 resource neighbours, too many for one diagram; the category graph on [About how the resources connect](../../../explanation/resources/connectedness.md) shows the links between [the categories](../index.md#the-categories) instead.

| Direction | Class | Kind |
| --- | --- | --- |
| loads | [rSoundBank](../sound/rSoundBank.md), [rSoundRequest](../sound/rSoundRequest.md), [rSoundReverb](../sound/rSoundReverb.md) | 21, 21 and 15 paths in 7, 7 and 5 of 24 sampled files |
| loads | [rSoundStreamRequest](../sound/rSoundStreamRequest.md) | 20 paths in 1 of 24 files |
| loaded by | [rStageInfo](rStageInfo.md) | member `rStageInfo::mprSoundZone[3]` @0x120 and five more; 64 paths in 24 of 24 sampled files |
| loaded by | [rSoundAreaInfo](../sound/rSoundAreaInfo.md) | member `rSoundAreaInfo::mpSndZoneRes[3]` @0xb8, created in `rSoundAreaInfo::load`; 72 paths in 24 of 24 files |
| named by | [rStageCustomPartsEx](rStageCustomPartsEx.md) | 562 DTI ids in 24 of 24 files |
| named by | [rStageCustomParts](rStageCustomParts.md) | 30 DTI ids in 5 of 5 files |
| named by | [rOmParam](../game-data-tables/rOmParam.md) | 4 DTI ids in 2 of 2 files |
| held by | [rArchive](../archive-and-container/rArchive.md) | the `om/*.arc` and `stage/*.arc` archives |

## Layout differences

The [census](../../glossary.md#census) records the PC files as 32-bit XFS, which the host converts with `xfs::to_ps4` before the PS4 load reads them ([PS4 and PC layouts](../../../explanation/resources/ps4-and-pc.md)). For the 399 files that still fail, the load reads beyond the translated data's end after the last group; the census records no cause yet. The PC files are not short: a reader of the PC format reads all 3,141 of them and rewrites each byte for byte, so the fault lies in the translation or in the load.

## Sample files

| File | Bytes | Folder |
| --- | --- | --- |
| `nativePC/rom/om/om502530/obj/om/om502530/etc/tri_om502530.zon` | 2,843 | `om/om502530/obj/om/om502530/etc` |
| `nativePC/rom/stage/st0401/st0401/scr/rm/rm101/etc/rm101_light00.zon` | 4,009 | `stage/st0401/st0401/scr/rm/rm101/etc` |
| `stage/pd000/pd000_00.arc:scr\pd\pd000\etc\pd000_light00` | 440 packed, 1,049 unpacked | `nativePC/rom/stage/pd000` |

**See also:** how the game uses this class in [Stages, travel and the area master](../../../explanation/features/world.md) and [Weather and time](../../../explanation/features/weather.md).

One file as a JSON document of the client's text dump, with the names the client's own tables give its ids and enum values beside them: [`client/02030004-v2/om/om502530/obj/om/om502530/etc/tri_om502530.zon.json`](/client/02030004-v2/om/om502530/obj/om/om502530/etc/tri_om502530.zon.json).
