# `cGroupParam`

<!-- data-model:generated begin -->
## At a glance

| | |
| --- | --- |
| Base chain | `cGroupParam : MtObject` |
| Size | 800 bytes (0x320), a class |
| Header | `recompilation/src/DD_ONLINE/prog/rLayoutGroupParam.h` |
| Held by | `rLayoutGroupParamList::mpGroupParamBuff` |
| Reached from | [`rLayoutGroupParamList`](../../resource-classes/stage-and-map/rLayoutGroupParamList.md) |

## Fields

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x8 | `mLayoutDataList` | `MtArray` | 32 | Not read by `cGroupParam::load`: at run time, the layouts (`rLayout`) of this group *(inferred: the name)*. |
| 0x28 | `mLotType` | `rLayout::TYPE` |  | Not read by `load`: the layout type, an `rLayout::TYPE` (`TYPE_SCR`, `TYPE_PLAN`, `TYPE_ENEMY`, `TYPE_NPC`, `TYPE_TARGET`), the `_s`/`_p`/`_e`/`_n`/`_t` key of a `.lot` name; the `.gpl` files are split the same way (`st0100_e.gpl`) *(inferred: the type and the file names)*. |
| 0x2c | `(anonymous)` | `cGroupParam::anonymous_type` |  | The union that overlays the bit-fields on their whole word (`mDataCommon`, `mDataLotFlag`, `mInvalidFlag`); the load and save go through the word. |
| 0x2c | `(anonymous)` | `anonymous_type` |  | The union that overlays the bit-fields on their whole word (`mDataCommon`, `mDataLotFlag`, `mInvalidFlag`); the load and save go through the word. |
| 0x2c, bit 0 | `mGroup` | `u32 : 9` | 9 bits | Bit-field of `mDataCommon`: the layout group number, the `_p13` of a `.lot` name *(the word is read by `load`; the meaning inferred from `nLayout::stLayoutID::mGroup`)*. |
| 0x2c, bit 9 | `mPriority` | `u32 : 18` | 18 bits | Bit-field of `mDataCommon`: the group's priority *(inferred: the name)*. |
| 0x2c, bit 27 | `mIsDisableSplit` | `u32 : 1` | 1 bits | Bit-field of `mDataCommon`: the group is not cut into splits *(inferred: the name)*. |
| 0x2c, bit 28 | `mIsParts` | `u32 : 1` | 1 bits | Bit-field of `mDataCommon`: the group belongs to a stage part, placed at `mPartsOffset` *(inferred: the names)*. |
| 0x2c, bit 29 | `mHasMarkerPos` | `u32 : 1` | 1 bits | Bit-field of `mDataCommon`: `mMarkerPos` is set *(inferred: the name)*. |
| 0x2c | `mDataCommon` | `u32` |  | The word the bit-fields above share; the first `u32` `cGroupParam::load` reads. |
| 0x30 | `mLoadCondition` | `cGroupParam::stLoadCondition` | 4 | When the group is loaded: four flags, read as four `u32` booleans, bits 0 to 3 (see `stLoadCondition`). |
| 0x34 | `(anonymous)` | `cGroupParam::anonymous_type` |  | The union that overlays the bit-fields on their whole word (`mDataCommon`, `mDataLotFlag`, `mInvalidFlag`); the load and save go through the word. |
| 0x34 | `(anonymous)` | `anonymous_type` |  | The union that overlays the bit-fields on their whole word (`mDataCommon`, `mDataLotFlag`, `mInvalidFlag`); the load and save go through the word. |
| 0x34, bit 0 | `mLotFlagNo` | `u32 : 16` | 16 bits | Overlays `mDataLotFlag`: the flag number that gates the group *(inferred: the name)*. |
| 0x34 | `mDataLotFlag` | `u32` |  | The word of `mLotFlagNo`, read after the first load-condition flag. |
| 0x38 | `mGuardData` | `cGroupParam::GuardData` | 8 | A quest and a layout flag that guard the group, read as two `u32` (see `GuardData`). |
| 0x40 | `mLoadStageNo` | `u32` |  | The stage the group loads in, a stage number of the stage list *(read by `load`; inferred: the name)*. |
| 0x44 | `mLoadVersionNo` | `u32` |  | Not read by `load`: the content version that gates the group *(inferred: the name)*. |
| 0x48 | `mSetCondition` | `cGroupParam::stSetCondition` | 4 | When the group's units are set: an area-hit flag, a simple-event flag and a maximum (see `stSetCondition`). |
| 0x50 | `mAreaHitShapeList` | `MtTypedArray<AreaHitShape>` | 32 | The shapes whose entry sets the group (with `mSetCondition.mAreaHit`): a `u32` count, then that many `AreaHitShape` records from the shared buffer. |
| 0x70 | `mMarkerPos` | `MtVector3` | 16 | Not read by `load`: the group's marker position, valid with `mHasMarkerPos` *(inferred: the names)*. |
| 0x80 | `mPartsOffset` | `MtVector3` | 16 | Not read by `load`: the offset of the stage part the group belongs to *(inferred: the name)*. |
| 0x90 | `mLayer` | `u32` |  | Not read by `load` *(inferred: a layer number, from the name)*. |
| 0xa0 | `mLoadArea` | `MtSphere` | 16 | Not read by `load`: a sphere inside which the group's resources load *(inferred: the name and type)*. |
| 0xb0 | `mIsLoadLotRes` | `bool` |  | Run-time state: the group's layout resources are loaded *(inferred: the name)*. |
| 0xb1 | `mIsKillAreaInside` | `bool` |  | Run-time state: a target is inside a kill area *(inferred: the name)*. |
| 0xb4 | `mDeleteCondition` | `cGroupParam::stDeleteCondition` | 4 | When the group is removed: two flags, read as two `u32` booleans (see `stDeleteCondition`). |
| 0xb8 | `mLifeAreaArray` | `MtTypedArray<cGroupParam::cLifeArea>` | 32 | The areas the group's units live in: a `u32` count, then that many `cLifeArea` records, each a list of shapes *(inferred: that units leaving them are removed, from the name)*. |
| 0xd8 | `mKillAreaType` | `cGroupParam::KILL_AREA_TYPE` |  | A `KILL_AREA_TYPE`, read as `s32`: `KILL_AREA_ALL` or `KILL_AREA_SHAPE` (only inside `mKillAreaList`). |
| 0xe0 | `mKillAreaList` | `MtTypedArray<AreaHitShape>` | 32 | The last read of `load`: a `u32` count and that many `AreaHitShape` records, the kill areas for `KILL_AREA_SHAPE`. |
| 0x100 | `mAreaHitList` | `MtTypedArray<cAreaHit>` | 32 | Run-time: the `cAreaHit` objects made from `mAreaHitShapeList` *(inferred: the types)*. |
| 0x120 | `(anonymous)` | `cGroupParam::anonymous_type` |  | The union that overlays the bit-fields on their whole word (`mDataCommon`, `mDataLotFlag`, `mInvalidFlag`); the load and save go through the word. |
| 0x120 | `(anonymous)` | `anonymous_type` |  | The union that overlays the bit-fields on their whole word (`mDataCommon`, `mDataLotFlag`, `mInvalidFlag`); the load and save go through the word. |
| 0x120, bit 0 | `mInvalidFlag` | `u32 : 16` | 16 bits | Run-time state: the word of the group's invalid bits *(inferred: the name)*. |
| 0x120, bit 16 | `mAlivePriority` | `u32 : 8` | 8 bits | Run-time: the priority of the group's live units *(inferred: the name)*. |
| 0x120 | `mDataPriority` | `u32` |  | Run-time: the priority from the data *(inferred: the name)*. |
| 0x124 | `mAlivePriorityCnt` | `u32` |  | Run-time counter of `mAlivePriority` *(inferred: the name)*. |
| 0x128 | `mAreaHitUseCount` | `u32` |  | Run-time: how many of `mAreaHitList` are in use *(inferred: the name)*. |
| 0x12c | `mIsDieStageBoss` | `bool` |  | Run-time state: the stage boss of this group has died *(inferred: the name)*. |
| 0x130 | `mLayoutIDArray` | `MtTypedArray<cGroupParam::cID>` | 32 | The layouts the group covers: a `u32` count, then that many `cID` records (area, group, split x, split z), read second. |
| 0x150 | `mSetInfoList` | `MtArray` | 32 | Run-time: the set-infos (`cSetInfo`) of the group's layouts *(inferred: the name)*. |
| 0x170 | `mRandomSeed` | `u32` |  | Run-time: the seed for the group's random choices (see `stLoadCondition::mRandomOnly`) *(inferred: the name)*. |
| 0x174 | `mIsRequestList` | `bool` |  | Run-time state of the set-info list: requested *(inferred: the name)*. |
| 0x175 | `mIsSetupList` | `bool` |  | Run-time state of the set-info list: set up *(inferred: the name)*. |
| 0x176 | `mIsResetList` | `bool` |  | Run-time state of the set-info list: reset *(inferred: the name)*. |
| 0x178 | `mResetContextList` | `MtArray` | 32 | Run-time: what a reset restores *(inferred: the name)*. |
| 0x198 | `mDriftType` | `u8` |  | Run-time *(inferred: how the group's units drift, from the name)*. |
| 0x19c | `mSubGroupRequestBit` | `u32` |  | Run-time: one bit per sub-group requested *(inferred: the name)*. |
| 0x1a0 | `mSubGroupSetupBit` | `u32` |  | Run-time: one bit per sub-group set up *(inferred: the name)*. |
| 0x1a8 | `mDropItemList` | `MtArray` | 32 | Run-time: the items the group's enemies drop, set by the server *(inferred: the name and `DROP_TYPE`)*. |
| 0x1c8 | `mIsRequestDrop` | `bool` |  | Run-time state of the drop list: requested *(inferred: the name)*. |
| 0x1c9 | `mIsSetupDrop` | `bool` |  | Run-time state of the drop list: set up *(inferred: the name)*. |
| 0x1d0 | `mNameEnemyParams` | `nDDOUtility::cArray<CDataNamedEnemyParamClient, 5>` |  | Run-time: up to five named-enemy parameter sets, a packet type (`CDataNamedEnemyParamClient`) the server sends *(inferred: the type's `CData…` packet naming)*. |
| 0x310 | `mResetTimer` | `f32` |  | Run-time: the time until the group resets *(inferred: the name)*. |
| 0x314 | `mIsDestroy` | `bool` |  | Run-time state: the group is destroyed *(inferred: the name)*. |
| 0x318 | `mGroupQuestId` | `u32` |  | Run-time: the quest that owns the group *(inferred: the name)*. |

## Enums

### `cGroupParam::DROP_TYPE`

| Enumerator | Value | Meaning |
| --- | --- | --- |
| `SET_TYPE_DROP` | 0 | Items drop from the enemy *(inferred: the name)*. |
| `SET_TYPE_AREA` | 1 | Items are set in the area *(inferred: the name)*. |

### `cGroupParam::KILL_AREA_TYPE`

| Enumerator | Value | Meaning |
| --- | --- | --- |
| `KILL_AREA_ALL` | 0 | The whole stage is the kill area *(inferred: the name)*. |
| `KILL_AREA_SHAPE` | 1 | Only `mKillAreaList`'s shapes are *(inferred: the name)*. |

## Values

The reconstruction's own `load` ran over 2,054 files of the resource classes that hold `cGroupParam`; no value of `cGroupParam` is recorded from them. Generated from the client's files; do not edit by hand.

## Where the code reads it

- `cLayoutSetEnemy::addOmControlToDrop` (`recompilation/src/DD_ONLINE/prog/cLayoutSetEnemy.cpp`)
- `cLayoutSetEnemy::canSetUnit` (`recompilation/src/DD_ONLINE/prog/cLayoutSetEnemy.cpp`)
- `cLayoutSetEnemy::moveSetUnitSever` (`recompilation/src/DD_ONLINE/prog/cLayoutSetEnemy.cpp`)
- `cLayoutSetEnemy::moveSetUnitSubGroupSever` (`recompilation/src/DD_ONLINE/prog/cLayoutSetEnemy.cpp`)
- `cLayoutSetEnemy::setLayoutUnitSever` (`recompilation/src/DD_ONLINE/prog/cLayoutSetEnemy.cpp`)
- `cLayoutSetOm::canSetUnit` (`recompilation/src/DD_ONLINE/prog/cLayoutSetOm.cpp`)
- `cLayoutSetOm::moveSetUnitSever` (`recompilation/src/DD_ONLINE/prog/cLayoutSetOm.cpp`)
- `cLayoutSetOm::setLayoutUnitClient` (`recompilation/src/DD_ONLINE/prog/cLayoutSetOm.cpp`)
- `cLayoutSetOm::setLayoutUnitSever` (`recompilation/src/DD_ONLINE/prog/cLayoutSetOm.cpp`)
- `cPartsGroupList::init` (`recompilation/src/DD_ONLINE/prog/cPartsGroupList.cpp`)
- `rLayoutGroupParamList::destruct` (`recompilation/src/DD_ONLINE/prog/rLayoutGroupParam.cpp`)
- `rLayoutGroupParamList::load` (`recompilation/src/DD_ONLINE/prog/rLayoutGroupParam.cpp`)
- `sSetManager::addPartsGroup` (`recompilation/src/DD_ONLINE/prog/sSetManager.cpp`)
- `sSetManager::cLotMgr<Type>::kill` (`recompilation/src/DD_ONLINE/prog/sSetManager.cpp`)
- `sSetManager::cLotMgr<Type>::update` (`recompilation/src/DD_ONLINE/prog/sSetManager.cpp`)
- `sSetManager::cUnitData::createProperty` (`recompilation/src/DD_ONLINE/prog/sSetManager.cpp`)
- `sSetManager::checkDropItemPos` (`recompilation/src/DD_ONLINE/prog/sSetManager.cpp`)
- `sSetManager::createLotPartsSub` (`recompilation/src/DD_ONLINE/prog/sSetManager.cpp`)
- `sSetManager::createLotSub` (`recompilation/src/DD_ONLINE/prog/sSetManager.cpp`)
- `sSetManager::createPawnExpeditionRewardDrop` (`recompilation/src/DD_ONLINE/prog/sSetManager.cpp`)
- `sSetManager::createSplitPartsSet` (`recompilation/src/DD_ONLINE/prog/sSetManager.cpp`)
- `sSetManager::createSplitUnitSet` (`recompilation/src/DD_ONLINE/prog/sSetManager.cpp`)
- `sSetManager::destroyEnemySetList` (`recompilation/src/DD_ONLINE/prog/sSetManager.cpp`)
- `sSetManager::execParallelAreaHitSet` (`recompilation/src/DD_ONLINE/prog/sSetManager.cpp`)
- `sSetManager::getEncountAreaNo` (`recompilation/src/DD_ONLINE/prog/sSetManager.cpp`)
- and 24 more

## Related

- Base: `MtObject`
- The resource class: [`rLayoutGroupParamList`](../../resource-classes/stage-and-map/rLayoutGroupParamList.md)

<!-- data-model:generated end -->

**See also:** how the game uses this class in [Stages, travel and the area master](../../../explanation/features/world.md) and [Enemies and spawning](../../../explanation/features/enemies.md).

## Sample

A file of [`rLayoutGroupParamList`](../../resource-classes/stage-and-map/rLayoutGroupParamList.md), the resource class that holds it, as a JSON document of the client's text dump, with the names the client's own tables give its ids and enum values beside them: [`client/02030004-v2/stage/st0100/st0100/scr/st0100/etc/st0100_e.gpl.json`](/client/02030004-v2/stage/st0100/st0100/scr/st0100/etc/st0100_e.gpl.json).
