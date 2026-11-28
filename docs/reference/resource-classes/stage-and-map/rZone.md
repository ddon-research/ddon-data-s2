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
| Base chain | `rZone : cResource : MtObject` |
| Category | [Stage and map](index.md) |
| Header | `recompilation/src/XFramework/rZone.h` |

## Status

!!! warning "Partial"
    2,742 of 3,141 files load; the other 399 read past their end. Every file round-trips through the derived save.

| | |
| --- | --- |
| In scope | yes: the host translates the PC layout at staging (32-bit XFS, `xfs::to_ps4`) |
| Files | 3,141 loose files; 3,141 archive entries |
| [Load and save](../../glossary.md#load-and-save) code | load: out of line; save: out of line |
| Load | 2,742 of 3,141 files, after translation; 399 end in an empty read |
| Save | 2,687 round-trip through its own save; 3,141 of 3,141 through the derived save |
| [Status](../../glossary.md#whole) | partial: 2,742 of 3,141 files load |

## Inner workings

`rZone::load` (0x1220020, an [approximate body](../../glossary.md#body) that the harness verifies) reads through an `MtDataReader`:

1. `u32` magic and `u32` version, compared with `DATA_MAGIC` and `DATA_VERSION`.
2. `mBroadPhaseMode` (`u32`), then the category: a `u32` length and that many characters into `mCategoryName`, `mCategoryDtiID` and `mCategoryAttribute`.
3. A `cMemoryHeader` by its own `load`, from which `bulkMemoryAllocate` and `divideMemory` size every array that follows.
4. `mContentsPool`, then each of `mLayoutElementsNum` layout elements by `loadBinary`, then each of `mGroupManagerArrayNum` group managers by `loadBinary`.
5. When `mBroadPhaseMode` is 2: the grid (`mpGrid->load`) and one grid register record per layout element.
6. `mpGlobalLayoutIndexArray` and `mpUniqueIDTable`, each a block of `u32`.

`rZone::save` (0x1221000, a recorded body) writes the same, rebuilding the memory header from the object with `importMemoryInfo`.

## Data model

<!-- data-model:generated begin -->
The classes `rZone` holds its data in, from the DWARF layout records: 22 types with 116 fields, 8 of them created by its own code. This block is generated (`cargo xtask data-model`); the *Meaning* and *Places* cells and the text outside it are written by hand.

```mermaid
--8<-- "diagrams/data-model-rZone.mmd"
```

Green: game classes, the resource class and the classes its data is held in; blue: the MT framework; amber: the other resources a member names. A hollow arrow points from a class to its base; a filled diamond marks a member the class holds by value, a plain arrow a pointer member (the members' names on the arrow); a dashed arrow a kind the class's own code creates.

### The kinds of data

| Kind | Places | Bases | Fields |
| --- | --- | --- | --- |
| [`cGridCollision`](../../data-classes/shared/cGridCollision.md) |  | `MtObject` | 19 |
| [`nZone::cLayoutElement`](../../data-classes/stage-and-map/nZone.cLayoutElement.md) |  | `MtObject` | 16 |
| `rZone::MyDTI` |  | `MtDTI` | 0 |
| `rZone::cGroupManager` |  | `MtObject` | 10 |
| `rZone::cGroupManager::MyDTI` |  | `MtDTI` | 0 |
| `rZone::cMemoryHeader` |  |  | 8 |
| `rZone::cMemoryHeader::cGroupInfo` |  |  | 3 |
| `rZone::cMemoryHeader::cLayoutInfo` |  |  | 1 |

### Fields of `rZone`

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x70 | `mCategoryVersion` | `u32` |  |  |
| 0x74 | `mCategoryAttribute` | `u32` |  |  |
| 0x78 | `mCategoryName` | `MtString` | 8 |  |
| 0x80 | `mCategoryDtiID` | `u32` |  |  |
| 0x88 | `mpLayoutElements` | `nZone::cLayoutElement*` |  |  |
| 0x90 | `mLayoutElementsNum` | `u32` |  |  |
| 0x94 | `mGlobalLayoutIndexArrayNum` | `u32` |  |  |
| 0x98 | `mpGlobalLayoutIndexArray` | `u32*` |  |  |
| 0xa0 | `mContentsPool` | `nZone::cContentsPool` | 48 |  |
| 0xd0 | `mpUniqueIDTable` | `u32*` |  |  |
| 0xd8 | `mUniqueIDTableNum` | `u32` |  |  |
| 0xe0 | `mpGroupManagerArray` | `rZone::cGroupManager*` |  |  |
| 0xe8 | `mGroupManagerArrayNum` | `u32` |  |  |
| 0xec | `mBroadPhaseMode` | `u32` |  |  |
| 0xf0 | `mpGrid` | `cGridCollision*` |  |  |
| 0xf8 | `mpGridRegisterInfo` | `cGridCollisionRegistInfo*` |  |  |

### Nested types

#### `rZone::MyDTI`

A class of 56 bytes (0x38); bases `MtDTI`.

No data members.

#### `rZone::cGroupManager`

A class of 80 bytes (0x50); bases `MtObject`.

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x8 | `mpOwner` | `rZone*` |  |  |
| 0x10 | `mIndex` | `u32` |  |  |
| 0x14 | `mGroupID` | `s32` |  |  |
| 0x18 | `mLayoutIndexArrayNum` | `u32` |  |  |
| 0x20 | `mpLayoutIndexArray` | `u32*` |  |  |
| 0x28 | `mGlobalLayoutIndexArrayNum` | `u32` |  |  |
| 0x30 | `mpGlobalLayoutIndexArray` | `u32*` |  |  |
| 0x38 | `mBroadPhaseMode` | `u32` |  |  |
| 0x40 | `mpGrid` | `cGridCollision*` |  |  |
| 0x48 | `mpGridRegisterInfo` | `cGridCollisionRegistInfo*` |  |  |

#### `rZone::cGroupManager::MyDTI`

A class of 56 bytes (0x38); bases `MtDTI`.

No data members.

#### `rZone::cMemoryHeader`

A class of 48 bytes (0x30); no base.

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x0 | `mLayoutInfoNum` | `u32` |  |  |
| 0x8 | `mpLayoutInfoArray` | `rZone::cMemoryHeader::cLayoutInfo*` |  |  |
| 0x10 | `mGlobalLayoutIndexArrayNum` | `u32` |  |  |
| 0x14 | `mGroupInfoNum` | `u32` |  |  |
| 0x18 | `mpGroupInfoArray` | `rZone::cMemoryHeader::cGroupInfo*` |  |  |
| 0x20 | `mContentsPoolInfo` | `rZone::cMemoryHeader::cContentsPoolInfo` | 4 |  |
| 0x24 | `mUniqueIDTableNum` | `u32` |  |  |
| 0x28 | `mAllGridInfo` | `rZone::cMemoryHeader::cGridInfo` | 8 |  |

#### `rZone::cMemoryHeader::cContentsPoolInfo`

A class of 4 bytes (0x4); no base.

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x0 | `mContentsListNum` | `u32` |  |  |

#### `rZone::cMemoryHeader::cGridInfo`

A class of 8 bytes (0x8); no base.

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x0 | `mGridRegisterNum` | `u32` |  |  |
| 0x4 | `mGridCellNum` | `u32` |  |  |

#### `rZone::cMemoryHeader::cGroupInfo`

A class of 16 bytes (0x10); no base.

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x0 | `mRegisterLayoutNum` | `u32` |  |  |
| 0x4 | `mGlobalShapeNum` | `u32` |  |  |
| 0x8 | `mGroupGridInfo` | `rZone::cMemoryHeader::cGridInfo` | 8 |  |

#### `rZone::cMemoryHeader::cLayoutInfo`

A class of 4 bytes (0x4); no base.

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x0 | `mShapeType` | `u32` |  |  |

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

- `cDynamicBVHCollision::Node::MyDTI::newInstance` (`shared/cDynamicBVHCollision.cpp`)
- `cSoundGeneratorLayoutInfo::setContentsIndex` (`shared/uSoundGenerator.cpp`)
- `cSoundGeneratorListener::notified` (`shared/uSoundGenerator.cpp`)
- `cSoundLayoutInfo::getOriginalShape` (`shared/uSoundZoneBase.cpp`)
- `cSoundOcclusionLayoutInfo::setContentsIndex` (`shared/uSoundOcclusion.cpp`)
- `cSoundOcclusionListener::notified` (`shared/uSoundOcclusion.cpp`)
- `cSoundTriggerLayoutInfo::checkSetPanelType` (`shared/uSoundTrigger.cpp`)
- `cSoundTriggerLayoutInfo::setContentsIndex` (`shared/uSoundTrigger.cpp`)
- `cSoundTriggerListener::notified` (`shared/uSoundTrigger.cpp`)
- `cZoneLayout::cInGameGroupManager::MyDTI::newInstance` (`shared/cZoneLayout.cpp`)
- `cZoneListener::registerTargetZoneLayout` (`shared/cZoneListener.cpp`)
- `cZoneListenerEffectColor::notified` (`shared/cZoneListenerEffect.cpp`)
- `cZoneListenerEffectEFL::getLayoutElement` (`shared/cZoneListenerEffect.cpp`)
- `cZoneListenerEffectEFL::notified` (`shared/cZoneListenerEffect.cpp`)
- `cZoneListenerLight::notified` (`rLayout/cZoneListenerLight.cpp`)
- `cZoneMultiListener::notified` (`shared/cZoneListenerMulti.cpp`)
- `cZoneMultiStack::addZone` (`shared/cZoneListenerMulti.cpp`)
- `cZoneMultiStack::createZoneContactInfo` (`shared/cZoneListenerMulti.cpp`)
- `cZoneMultiStack::isContactShape` (`shared/cZoneListenerMulti.cpp`)
- `cZoneMultiStackNode::setZone` (`shared/cZoneListenerMulti.cpp`)
- `cZoneUnitCtrl::callbackNotified` (`shared/cZoneUnitCtrl.cpp`)
- `nCollision::cCollisionNodeGroup::registDynamicBVHNode` (`shared/nCollisionNode.cpp`)
- `nSoundZone::getContentsFromLayout` (`shared/nSoundZone.cpp`)
- `nSoundZone::getContentsFromZoneLayout` (`shared/nSoundZone.cpp`)
- `nSoundZone::getLayoutInfoFromZoneLayout` (`shared/nSoundZone.cpp`)
- and 112 more

<!-- data-model:generated end -->

### Statistics

<!-- data-model:statistics begin -->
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

The census records the PC files as 32-bit XFS, which the host converts with `xfs::to_ps4` before the PS4 load reads them ([PS4 and PC layouts](../../../explanation/resources/ps4-and-pc.md)). The 399 files that still fail read beyond their end after the last group; the census records no cause yet.

## Sample files

| File | Bytes | Folder |
| --- | --- | --- |
| `nativePC/rom/om/om502530/obj/om/om502530/etc/tri_om502530.zon` | 2,843 | `om/om502530/obj/om/om502530/etc` |
| `nativePC/rom/stage/st0401/st0401/scr/rm/rm101/etc/rm101_light00.zon` | 4,009 | `stage/st0401/st0401/scr/rm/rm101/etc` |
| `stage/pd000/pd000_00.arc:scr\pd\pd000\etc\pd000_light00` | 440 packed, 1,049 unpacked | `nativePC/rom/stage/pd000` |
