---
status: reconstructed
---

# rLayoutGroupParamList

Parameters per layout group of a [stage](../../glossary.md#stage): up to 512 groups, each with its area-hit shapes and zone shapes, so that a group of placed objects can be switched or tested by region *([inferred](../../glossary.md#inferred) from the members `mGroupList`, `cGroupParam`, `AreaHitShape` and `nZone::ShapeInfo*`)*.

## At a glance

| | |
| --- | --- |
| Extension | `.gpl` |
| Version | 64 (`u32` at 0x4, after the magic `gpl\0`); the [census](../../glossary.md#census) did not find it, because the comparison is in `rLayoutGroupParam.cpp` |
| [DTI](../../glossary.md#dti) id | `0x2a37242d` |
| [Base chain](../../glossary.md#base-chain) | `rLayoutGroupParamList : cResource : MtObject` |
| Category | [Stage and map](index.md) |
| Header | [`recompilation/src/DD_ONLINE/prog/rLayoutGroupParam.h`](/recompilation/src/DD_ONLINE/prog/rLayoutGroupParam.h) |

## Status

| | |
| --- | --- |
| In scope | yes: no layout difference recorded |
| Files | 2,054 loose files; 2,054 archive entries |
| [Load and save](../../glossary.md#load-and-save) code | load: out of line; save: out of line |
| Load | 2,054 of 2,054 files |
| Save | 2,054 of 2,054 [round-trip](../../glossary.md#round-trip) through a derived save; its own save round-trips none |
| [Status](../../glossary.md#whole) | whole |

## Inner workings

`rLayoutGroupParamList::load` (0x69bd00, a [recorded body](../../glossary.md#recorded-body)) reads through an `MtDataReader`:

1. `u32` magic, 0x6c7067 (`gpl\0`).
2. `u32` version, 64.
3. A `u32` count and that many `u32` into `mGroupList` (up to `GROUP_NUM`, 512).
4. A `u32` group count; when it is zero the load ends there.
5. `nLayoutGroupParam::NeedAllocCountInfo`: the total numbers of area-hit shapes and of each zone shape kind, from which the load allocates one buffer for the `cGroupParam` records and all their shapes (`mAllocInfo`).
6. The groups and their shapes, into that buffer.

`rLayoutGroupParamList::save` (0x69c3e0) exists, but on the [harness](../../glossary.md#harness) its output does not round-trip; the derived save does.

## Sample values

`nativePC/rom/stage/st0100/st0100/scr/st0100/etc/st0100_e.gpl` (177,648 bytes): 488 records in the extractor's `GroupParamBuff` list, the first 5 shown. Decoded by [ddon-extractor](../../glossary.md#ddon-extractor)'s JSON export: the harness's field dump does not cover this file, so the columns are the extractor's names, not the layout's members.

| Field | Record 0 | Record 1 | Record 2 | Record 3 | Record 4 |
| --- | --- | --- | --- | --- | --- |
| `AreaHitShapeList` | [] | [] | [] | [] | [] |
| `DataCommon` | {Group: 0, HasMarkerPos: false, IsDisableSplit: true, IsParts: false, …} | {Group: 1, HasMarkerPos: false, IsDisableSplit: true, IsParts: false, …} | {Group: 2, HasMarkerPos: false, IsDisableSplit: true, IsParts: false, …} | {Group: 3, HasMarkerPos: false, IsDisableSplit: true, IsParts: false, …} | {Group: 4, HasMarkerPos: false, IsDisableSplit: true, IsParts: false, …} |
| `DataLotFlag` | {DataLotFlag: 3452764160, LotFlagNo: 0} | {DataLotFlag: 3452764160, LotFlagNo: 0} | {DataLotFlag: 3452764160, LotFlagNo: 0} | {DataLotFlag: 3452764160, LotFlagNo: 0} | {DataLotFlag: 3452764160, LotFlagNo: 0} |
| `DeleteCondition1` | {DeleteCondition: 0, LayoutFlag: false, LotFlag: false} | {DeleteCondition: 0, LayoutFlag: false, LotFlag: false} | {DeleteCondition: 0, LayoutFlag: false, LotFlag: false} | {DeleteCondition: 0, LayoutFlag: false, LotFlag: false} | {DeleteCondition: 0, LayoutFlag: false, LotFlag: false} |
| `DeleteCondition2` | {DeleteCondition: 0, LayoutFlag: false, LotFlag: false} | {DeleteCondition: 0, LayoutFlag: false, LotFlag: false} | {DeleteCondition: 0, LayoutFlag: false, LotFlag: false} | {DeleteCondition: 0, LayoutFlag: false, LotFlag: false} | {DeleteCondition: 0, LayoutFlag: false, LotFlag: false} |
| `GuardData` | {LayoutFlagNo: 0, QuestNo: 0} | {LayoutFlagNo: 0, QuestNo: 0} | {LayoutFlagNo: 0, QuestNo: 0} | {LayoutFlagNo: 0, QuestNo: 0} | {LayoutFlagNo: 0, QuestNo: 0} |
| `KillAreaList` | [2 entries] | [2 entries] | [1 entries] | [1 entries] | [1 entries] |
| `KillAreaType` | 1 | 1 | 1 | 1 | 1 |

The first 8 of 19 members.

## Data model

Where [rLayout](rLayout.md) places a stage's enemies, NPCs and objects, the group parameter list says when each group of them appears. A file holds one `cGroupParam` per layout group of a stage (`st0100_e.gpl` holds [Lestania](../../glossary.md#lestania)'s enemy groups): the layouts it covers, by stage, group and split; when it loads (gated by a lot flag, a [quest](../../glossary.md#quest)'s layout flag, a random choice or a stage); when its units are set (when a player enters one of its area-hit shapes, or by a simple event, up to a maximum); and when it is removed. The shapes are the zone shapes of [Zones and navigation](../../../explanation/resources/stage-zones-and-navigation.md): boxes over four ground points, spheres, cylinders, cones and boxes, all loaded into one buffer the file's counts size. Most of `cGroupParam`'s 56 members are not in the file at all: they are the group's state at run time, its live units, the drops and named-enemy parameters the server sends.

<!-- data-model:generated begin -->
The classes `rLayoutGroupParamList` holds its data in, from the DWARF layout records: 23 types with 192 fields, 11 of them created by its own code. Generated from the client's files; the *Meaning* and *Places* cells and the text outside this block are written by hand, the rest is not edited by hand.

```mermaid
--8<-- "diagrams/data-model-rLayoutGroupParamList.mmd"
```

Green: game classes, the resource class and the classes its data is held in; blue: the MT framework; amber: the other resources a member names. A hollow arrow points from a class to its base; a filled diamond marks a member the class holds by value, a plain arrow a pointer member (the members' names on the arrow); a dashed arrow a kind the class's own code creates.

### The kinds of data

| Kind | Places | Bases | Fields |
| --- | --- | --- | --- |
| [`AreaHitShape`](../../data-classes/stage-and-map/AreaHitShape.md) | A trigger shape: a name, angle and direction tests, and one zone shape. Area hits, life areas and kill areas are all lists of these. | `MtObject` | 9 |
| [`cGroupParam`](../../data-classes/stage-and-map/cGroupParam.md) | One layout group: which layouts it covers, when it loads, sets and is removed, and the shapes that trigger it. | `MtObject` | 56 |
| [`cGroupParam::cID`](../../data-classes/stage-and-map/cGroupParam.cID.md) | A layout a group covers: stage, group and split cell. | `MtObject` | 2 |
| [`cGroupParam::cLifeArea`](../../data-classes/stage-and-map/cGroupParam.cLifeArea.md) | An area the group's units may live in, as a list of shapes. | `MtObject` | 1 |
| [`nZone::ShapeInfoAABB`](../../data-classes/stage-and-map/nZone.ShapeInfoAABB.md) | An axis-aligned box shape. | `nZone::ShapeInfoBase` | 4 |
| [`nZone::ShapeInfoArea`](../../data-classes/stage-and-map/nZone.ShapeInfoArea.md) | The box kind of shape: a prism over four ground points. | `nZone::ShapeInfoBase` | 6 |
| [`nZone::ShapeInfoCone`](../../data-classes/stage-and-map/nZone.ShapeInfoCone.md) | A cone shape. | `nZone::ShapeInfoBase` | 4 |
| [`nZone::ShapeInfoCylinder`](../../data-classes/stage-and-map/nZone.ShapeInfoCylinder.md) | A cylinder shape. | `nZone::ShapeInfoBase` | 1 |
| [`nZone::ShapeInfoOBB`](../../data-classes/stage-and-map/nZone.ShapeInfoOBB.md) | An oriented box shape. | `nZone::ShapeInfoBase` | 4 |
| [`nZone::ShapeInfoSphere`](../../data-classes/stage-and-map/nZone.ShapeInfoSphere.md) | A sphere shape. | `nZone::ShapeInfoBase` | 1 |
| `rLayoutGroupParamList::MyDTI` | No file data: the class's run-time type descriptor (`MtDTI`), which creates and names its instances. | `MtDTI` | 0 |

### Fields of `rLayoutGroupParamList`

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x70 | `mGroupList` | `u32[512]` |  | The group numbers the file describes: a `u32` count and that many `u32` (at most `GROUP_NUM`, 512). |
| 0x870 | `mGroupNum` | `u32` |  | How many `cGroupParam` records follow; 0 ends the load. |
| 0x878 | `mpGroupParamBuff` | `cGroupParam*` |  | The one buffer the load allocates, sized from `NeedAllocCountInfo`: the groups first, then every shape kind. |
| 0x880 | `mAllocInfo` | `nLayoutGroupParam::NativeAllocInfo` | 144 | Where each kind starts in that buffer and how many are used, handed to each `cGroupParam::load`. |

### Nested types

#### `rLayoutGroupParamList::MyDTI`

A class of 56 bytes (0x38); bases `MtDTI`.

No data members.

### Types reached

| Type | Fields | Size | Page |
| --- | --- | --- | --- |
| `AreaHitShape` | 9 | 80 | [`AreaHitShape`](../../data-classes/stage-and-map/AreaHitShape.md) |
| `AreaHitShape::NativeAllocInfo` | 18 | 96 | [`AreaHitShape::NativeAllocInfo`](../../data-classes/stage-and-map/AreaHitShape.NativeAllocInfo.md) |
| `CDataNamedEnemyParamClient` | 24 | 64 | [`CDataNamedEnemyParamClient`](../../data-classes/stage-and-map/CDataNamedEnemyParamClient.md) |
| `CPacketDataBase` | 0 | 8 | [`CPacketDataBase`](../../data-classes/stage-and-map/CPacketDataBase.md) |
| `cAreaHit` | 18 | 160 | [`cAreaHit`](../../data-classes/stage-and-map/cAreaHit.md) |
| `cGroupParam` | 56 | 800 | [`cGroupParam`](../../data-classes/stage-and-map/cGroupParam.md) |
| `cGroupParam::GuardData` | 2 | 8 | [`cGroupParam::GuardData`](../../data-classes/stage-and-map/cGroupParam.GuardData.md) |
| `cGroupParam::cID` | 2 | 16 | [`cGroupParam::cID`](../../data-classes/stage-and-map/cGroupParam.cID.md) |
| `cGroupParam::cLifeArea` | 1 | 40 | [`cGroupParam::cLifeArea`](../../data-classes/stage-and-map/cGroupParam.cLifeArea.md) |
| `cGroupParam::stDeleteCondition` | 5 | 4 | [`cGroupParam::stDeleteCondition`](../../data-classes/stage-and-map/cGroupParam.stDeleteCondition.md) |
| `cGroupParam::stLoadCondition` | 9 | 4 | [`cGroupParam::stLoadCondition`](../../data-classes/stage-and-map/cGroupParam.stLoadCondition.md) |
| `cGroupParam::stSetCondition` | 6 | 4 | [`cGroupParam::stSetCondition`](../../data-classes/stage-and-map/cGroupParam.stSetCondition.md) |
| `nLayout::stLayoutID` | 5 | 4 | [`nLayout::stLayoutID`](../../data-classes/shared/nLayout.stLayoutID.md) |
| `nLayout::stSplitID` | 5 | 4 | [`nLayout::stSplitID`](../../data-classes/stage-and-map/nLayout.stSplitID.md) |
| `nLayoutGroupParam::NativeAllocInfo` | 10 | 144 | [`nLayoutGroupParam::NativeAllocInfo`](../../data-classes/stage-and-map/nLayoutGroupParam.NativeAllocInfo.md) |
| `nZone::ShapeInfoAABB` | 4 | 64 | [`nZone::ShapeInfoAABB`](../../data-classes/stage-and-map/nZone.ShapeInfoAABB.md) |
| `nZone::ShapeInfoArea` | 6 | 112 | [`nZone::ShapeInfoArea`](../../data-classes/stage-and-map/nZone.ShapeInfoArea.md) |
| `nZone::ShapeInfoBase` | 2 | 16 | [`nZone::ShapeInfoBase`](../../data-classes/stage-and-map/nZone.ShapeInfoBase.md) |
| `nZone::ShapeInfoCone` | 4 | 64 | [`nZone::ShapeInfoCone`](../../data-classes/stage-and-map/nZone.ShapeInfoCone.md) |
| `nZone::ShapeInfoCylinder` | 1 | 64 | [`nZone::ShapeInfoCylinder`](../../data-classes/stage-and-map/nZone.ShapeInfoCylinder.md) |
| `nZone::ShapeInfoOBB` | 4 | 112 | [`nZone::ShapeInfoOBB`](../../data-classes/stage-and-map/nZone.ShapeInfoOBB.md) |
| `nZone::ShapeInfoSphere` | 1 | 32 | [`nZone::ShapeInfoSphere`](../../data-classes/stage-and-map/nZone.ShapeInfoSphere.md) |

### Readers

- `AHShapeBox::calcIntersectionLine` (`rGUIMapSetting/cAreaHitElement.cpp`)
- `AHShapeBox::operator=` (`rGUIMapSetting/cAreaHitElement.cpp`)
- `AHShapeBoxRotate::operator=` (`rGUIMapSetting/cAreaHitElement.cpp`)
- `AHShapeCone::operator=` (`rGUIMapSetting/cAreaHitElement.cpp`)
- `AHShapeCylinder::operator=` (`rGUIMapSetting/cAreaHitElement.cpp`)
- `AHShapePolygon::operator=` (`rGUIMapSetting/cAreaHitElement.cpp`)
- `AHShapeSphere::operator=` (`rGUIMapSetting/cAreaHitElement.cpp`)
- `AHShapeTriangle::operator=` (`rGUIMapSetting/cAreaHitElement.cpp`)
- `AreaHitShape::MyDTI::newInstance` (`shared/cAreaHit.cpp`)
- `CDataItemSort::MyDTI::newInstance` (`shared/ItemSort.cpp`)
- `CDataNamedEnemyParamClient::MyDTI::newInstance` (`shared/Enemy.cpp`)
- `CPacketDataBase::MyDTI::newInstance` (`shared/cPacket.cpp`)
- `cAreaHit::MyDTI::newInstance` (`shared/cAreaHit.cpp`)
- `cGroupParam::cLifeArea::MyDTI::newInstance` (`shared/rLayoutGroupParam.cpp`)
- `cLayoutSetEnemy::addOmControlToDrop` (`shared/cLayoutSetEnemy.cpp`)
- `cLayoutSetEnemy::moveSetUnitSubGroupSever` (`shared/cLayoutSetEnemy.cpp`)
- `cScenario::copyData` (`shared/cScenario.cpp`)
- `cScenario::createArea` (`shared/cScenario.cpp`)
- `cScenario::getAreaShape` (`shared/cScenario.cpp`)
- `cScenario::setAreaShape` (`shared/cScenario.cpp`)
- `cSoundLayoutInfo::getOriginalShape` (`shared/uSoundZoneBase.cpp`)
- `cZoneMultiStack::isContactShape` (`shared/cZoneListenerMulti.cpp`)
- `cpOmGather::setGatherStatus` (`rLayoutGroupParamList/cpOmGather.cpp`)
- `nDDOIO::readMtArray` (`shared/rStageCustomPartsEx.cpp`)
- `nSoundZone::getShapeFromZoneLayout` (`shared/nSoundZone.cpp`)
- and 61 more

<!-- data-model:generated end -->

### Statistics

<!-- data-model:statistics begin -->
From ddon-extractor's JSON, which only corroborates: its own key names, not DWARF's, and its own decoders (the reconstruction's own `load`, run over the client's files, stored no record of these files): 17384 records in 2054 files. Generated from the client's files; do not edit by hand.

#### Records per file

| Files | Records | Fewest | Median | Most |
| --- | --- | --- | --- | --- |
| 2054 | 17384 | 1 | 1 | 512 |

#### Records by path

Each run of digits is `#`.

| Path | Files | Records |
| --- | --- | --- |
| `nativePC/rom/stage/st#/st#/scr/st#/etc/*.gpl` | 1132 | 16462 |
| `nativePC/rom/stage/st#/st#/scr/pd/pd#/etc/*.gpl` | 922 | 922 |

#### Field values

| Field | Offset | Values | Distinct | Least | Greatest | Commonest |
| --- | --- | --- | --- | --- | --- | --- |
| `AllocInfo.AreaHitShapeArrayNum` |  | 2024 | 68 | `0` | `1100` | `0` (1602), `2` (65), `4` (44) |
| `AllocInfo.IdArrayNum` |  | 2024 | 66 | `0` | `840` | `1` (685), `2` (354), `3` (174) |
| `AllocInfo.LifeAreaArrayNum` |  | 2024 | 29 | `0` | `488` | `0` (1803), `1` (33), `9` (22) |
| `AllocInfo.ShapeAllocInfo.ShapeAABBArrayNum` |  | 2024 | 1 | `0` | `0` | `0` (2024) |
| `AllocInfo.ShapeAllocInfo.ShapeBoxArrayNum` |  | 2024 | 67 | `0` | `1100` | `0` (1604), `2` (65), `4` (44) |
| `AllocInfo.ShapeAllocInfo.ShapeConeArrayNum` |  | 2024 | 1 | `0` | `0` | `0` (2024) |
| `AllocInfo.ShapeAllocInfo.ShapeCylinderArrayNum` |  | 2024 | 7 | `0` | `16` | `0` (2013), `2` (3), `1` (2) |
| `AllocInfo.ShapeAllocInfo.ShapeOBBArrayNum` |  | 2024 | 1 | `0` | `0` | `0` (2024) |
| `AllocInfo.ShapeAllocInfo.ShapeSphereArrayNum` |  | 2024 | 1 | `0` | `0` | `0` (2024) |
| `AreaId` |  | 2024 | 18 | `-1` | `17` | `1` (246), `15` (223), `5` (197) |
| `AreaName.En` |  | 1996 | 17 |  |  | `"Hidell Plains"` (246), `"Farana Plains"` (223), `"Dowe Valley"` (197) |
| `AreaName.Jp` |  | 1996 | 17 |  |  | `"Hidell Plains"` (246), `"Farana Plains"` (223), `"Dowe Valley"` (197) |
| `GroupList` |  | 2024 | 61 |  |  | `[0, 1, 2, 3, 2147483652, 5, …]` (386), `[2147483648, 1, 2, 3, 4, 5, …]` (263), `[0, 1, 2, 3, 4, 5, …]` (162) |
| `GroupParamBuff[].AreaHitShapeList` |  | 10388 | 1 |  |  | `[]` (10388) |
| `GroupParamBuff[].DataCommon.Group` |  | 10412 | 507 | `0` | `511` | `4` (1121), `0` (783), `2` (768) |
| `GroupParamBuff[].DataCommon.HasMarkerPos` |  | 10412 | 2 |  |  | `false` (10243), `true` (169) |
| `GroupParamBuff[].DataCommon.IsDisableSplit` |  | 10412 | 2 |  |  | `false` (8565), `true` (1847) |
| `GroupParamBuff[].DataCommon.IsParts` |  | 10412 | 1 |  |  | `false` (10412) |
| `GroupParamBuff[].DataCommon.Priority` |  | 10412 | 1 | `0` | `0` | `0` (10412) |
| `GroupParamBuff[].DataLotFlag.DataLotFlag` |  | 10412 | 72 | `3452764160` | `3452764290` | `3452764160` (10214), `3452764161` (30), `3452764162` (19) |
| `GroupParamBuff[].DataLotFlag.LotFlagNo` |  | 10412 | 72 | `0` | `130` | `0` (10214), `1` (30), `2` (19) |
| `GroupParamBuff[].DeleteCondition1.DeleteCondition` |  | 10412 | 2 | `0` | `1` | `0` (10225), `1` (187) |
| `GroupParamBuff[].DeleteCondition1.LayoutFlag` |  | 10412 | 1 |  |  | `false` (10412) |
| `GroupParamBuff[].DeleteCondition1.LotFlag` |  | 10412 | 2 |  |  | `false` (10225), `true` (187) |
| `GroupParamBuff[].DeleteCondition2.DeleteCondition` |  | 10412 | 2 | `0` | `1` | `0` (10256), `1` (156) |
| `GroupParamBuff[].DeleteCondition2.LayoutFlag` |  | 10412 | 1 |  |  | `false` (10412) |
| `GroupParamBuff[].DeleteCondition2.LotFlag` |  | 10412 | 2 |  |  | `false` (10256), `true` (156) |
| `GroupParamBuff[].GuardData.LayoutFlagNo` |  | 10412 | 324 | `0` | `5339` | `0` (9975), `5094` (8), `5095` (8) |
| `GroupParamBuff[].GuardData.QuestNo` |  | 10412 | 100 | `0` | `90020403` | `0` (9998), `50204000` (70), `70022001` (18) |
| `GroupParamBuff[].KillAreaList[].AngleFlag` |  | 4552 | 1 |  |  | `false` (4552) |
| `GroupParamBuff[].KillAreaList[].CheckAngle` |  | 4552 | 1 | `0.0` | `0.0` | `0.0` (4552) |
| `GroupParamBuff[].KillAreaList[].CheckRange` |  | 4552 | 1 | `0.0` | `0.0` | `0.0` (4552) |
| `GroupParamBuff[].KillAreaList[].CheckToward` |  | 4552 | 1 | `0.0` | `0.0` | `0.0` (4552) |
| `GroupParamBuff[].KillAreaList[].Name` |  | 4552 | 15 |  |  | `""` (4499), `"上空用１"` (4), `"上空用１０"` (4) |
| `GroupParamBuff[].KillAreaList[].ShapeType` |  | 4552 | 2 | `1` | `3` | `1` (4538), `3` (14) |
| `GroupParamBuff[].KillAreaList[].TowardFlag` |  | 4552 | 1 |  |  | `false` (4552) |
| `GroupParamBuff[].KillAreaList[].Zone.Bottom` |  | 4538 | 1 | `0.0` | `0.0` | `0.0` (4538) |
| `GroupParamBuff[].KillAreaList[].Zone.ConcaveCrossPos.X` |  | 4538 | 1 | `0.0` | `0.0` | `0.0` (4538) |
| `GroupParamBuff[].KillAreaList[].Zone.ConcaveCrossPos.Y` |  | 4538 | 3822 | `-293018.16` | `106977.734` | `-7000.0` (16), `-8000.0` (16), `-1502.1459` (15) |
| `GroupParamBuff[].KillAreaList[].Zone.ConcaveCrossPos.Z` |  | 4538 | 3505 | `-47533.516` | `40040.97` | `-1000.0` (104), `752.5747` (33), `-1508.9475` (24) |
| `GroupParamBuff[].KillAreaList[].Zone.ConcaveStatus` |  | 4538 | 3 | `0` | `256` | `1` (4531), `0` (4), `256` (3) |
| `GroupParamBuff[].KillAreaList[].Zone.Decay` |  | 4552 | 1 | `1.0` | `1.0` | `1.0` (4552) |
| `GroupParamBuff[].KillAreaList[].Zone.FlgConvex` |  | 4538 | 1 |  |  | `false` (4538) |
| `GroupParamBuff[].KillAreaList[].Zone.Height` |  | 4538 | 3435 | `479.6455` | `117397.41` | `2000.0` (363), `8000.0` (19), `7000.0` (16) |
| `GroupParamBuff[].KillAreaList[].Zone.IsNativeData` |  | 4552 | 1 |  |  | `false` (4552) |
| `GroupParamBuff[].KillAreaList[].Zone.Vertex[].X` |  | 18152 | over 10000 | `-344765.5` | `221256.7` | `-1000.0` (208), `752.5747` (66), `-1508.9475` (48) |
| `GroupParamBuff[].KillAreaList[].Zone.Vertex[].Y` |  | 18152 | over 10000 | `-366671.88` | `216097.02` | `0.0` (4575), `-1000.0` (113), `752.5747` (33) |
| `GroupParamBuff[].KillAreaList[].Zone.Vertex[].Z` |  | 18152 | over 10000 | `-373571.47` | `193173.72` | `0.0` (4548), `-1000.0` (106), `752.5747` (33) |
| `GroupParamBuff[].KillAreaList[].ZoneBoundingBox.Maxpos.X` |  | 4552 | 3699 | `-431602080.0` | `40040.97` | `-1000.0` (102), `752.5747` (33), `-4000.0` (19) |
| `GroupParamBuff[].KillAreaList[].ZoneBoundingBox.Maxpos.Y` |  | 4552 | 4084 | `-431602080.0` | `199976.27` | `50.00006` (43), `-431602080.0` (14), `-19786.463` (12) |
| `GroupParamBuff[].KillAreaList[].ZoneBoundingBox.Maxpos.Z` |  | 4552 | 2 | `-431602080.0` | `0.0` | `0.0` (4538), `-431602080.0` (14) |
| `GroupParamBuff[].KillAreaList[].ZoneBoundingBox.Minpos.X` |  | 4552 | 3990 | `-372951.25` | `213361.56` | `-21017.957` (15), `-26823.434` (14), `0.0` (14) |
| `GroupParamBuff[].KillAreaList[].ZoneBoundingBox.Minpos.Y` |  | 4552 | 1 | `0.0` | `0.0` | `0.0` (4552) |
| `GroupParamBuff[].KillAreaList[].ZoneBoundingBox.Minpos.Z` |  | 4552 | 3835 | `-282976.3` | `111364.51` | `0.0` (256), `-50.00006` (55), `-50.0` (44) |
| `GroupParamBuff[].KillAreaType` |  | 10412 | 2 | `0` | `1` | `0` (7297), `1` (3115) |
| `GroupParamBuff[].KillAreaTypeName` |  | 10412 | 2 |  |  | `"KILL_AREA_ALL"` (7297), `"KILL_AREA_SHAPE"` (3115) |
| `GroupParamBuff[].LayoutIdArray[].LayoutID.Area` |  | 14392 | 292 | `0` | `960` | `100` (2143), `12` (595), `121` (452) |
| `GroupParamBuff[].LayoutIdArray[].LayoutID.Group` |  | 14392 | 1 | `0` | `0` | `0` (14392) |
| `GroupParamBuff[].LayoutIdArray[].LayoutID.LayoutId` |  | 14392 | 5460 | `0` | `2194728288356` | `17179869184` (233), `17179869196` (200), `17179869195` (182) |
| `GroupParamBuff[].LayoutIdArray[].SplitID.SplitId` |  | 14392 | 733 | `0` | `176093659162` | `0` (4586), `1` (1455), `2` (1146) |

And 118 fields more.

#### Classes the extractor names

| Class | Objects |
| --- | --- |
| `AreaHitShape` | 7491 |
| `AreaHitShapeNativeAllocInfo` | 2024 |
| `GroupParam` | 10412 |
| `GroupParamDataCommon` | 10412 |
| `GroupParamDataLotFlag` | 10412 |
| `GroupParamDeleteCondition` | 20824 |
| `GroupParamGuardData` | 10412 |
| `GroupParamId` | 14392 |
| `GroupParamLifeArea` | 2208 |
| `GroupParamLoadCondition` | 41648 |
| `GroupParamSetCondition` | 31236 |
| `LayoutGroupParamList` | 2024 |
| `LayoutGroupParamNativeAllocInfo` | 2024 |
| `LayoutLayoutId` | 14392 |
| `LayoutSplitId` | 14392 |
| `ZoneShapeInfoArea` | 7444 |
| `ZoneShapeInfoCylinder` | 47 |

#### Decoded sample

The hand-written [Sample values](#sample-values) section shows `nativePC/rom/stage/st0100/st0100/scr/st0100/etc/st0100_e.gpl`.

<!-- data-model:statistics end -->

## References

| Direction | Class | Kind |
| --- | --- | --- |
| held by | [rArchive](../archive-and-container/rArchive.md) | entries of the `stage/*.arc` archives |

## Sample files

| File | Bytes | Folder |
| --- | --- | --- |
| `nativePC/rom/stage/st0100/st0100/scr/st0100/etc/st0100_e.gpl` | 177,648 | `stage/st0100/st0100/scr/st0100/etc` |
| `nativePC/rom/stage/st0809/st0809/scr/pd/pd001/etc/pd001_01_s.gpl` | 2,192 | `stage/st0809/st0809/scr/pd/pd001/etc` |
| `stage/st0100/st0100.arc:scr\st0100\etc\st0100_s` | 1,808 packed, 15,532 unpacked | `nativePC/rom/stage/st0100` |

**See also:** how the game uses this class in [Stages, travel and the area master](../../../explanation/features/world.md).
