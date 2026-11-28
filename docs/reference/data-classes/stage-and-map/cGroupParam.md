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
| 0x8 | `mLayoutDataList` | `MtArray` | 32 |  |
| 0x28 | `mLotType` | `rLayout::TYPE` |  |  |
| 0x2c | `(anonymous)` | `cGroupParam::anonymous_type` |  |  |
| 0x2c | `(anonymous)` | `anonymous_type` |  |  |
| 0x2c | `mGroup` | `u32` |  |  |
| 0x2c | `mPriority` | `u32` |  |  |
| 0x2c | `mIsDisableSplit` | `u32` |  |  |
| 0x2c | `mIsParts` | `u32` |  |  |
| 0x2c | `mHasMarkerPos` | `u32` |  |  |
| 0x2c | `mDataCommon` | `u32` |  |  |
| 0x30 | `mLoadCondition` | `cGroupParam::stLoadCondition` | 4 |  |
| 0x34 | `(anonymous)` | `cGroupParam::anonymous_type` |  |  |
| 0x34 | `(anonymous)` | `anonymous_type` |  |  |
| 0x34 | `mLotFlagNo` | `u32` |  |  |
| 0x34 | `mDataLotFlag` | `u32` |  |  |
| 0x38 | `mGuardData` | `cGroupParam::GuardData` | 8 |  |
| 0x40 | `mLoadStageNo` | `u32` |  |  |
| 0x44 | `mLoadVersionNo` | `u32` |  |  |
| 0x48 | `mSetCondition` | `cGroupParam::stSetCondition` | 4 |  |
| 0x50 | `mAreaHitShapeList` | `MtTypedArray<AreaHitShape>` | 32 |  |
| 0x70 | `mMarkerPos` | `MtVector3` | 16 |  |
| 0x80 | `mPartsOffset` | `MtVector3` | 16 |  |
| 0x90 | `mLayer` | `u32` |  |  |
| 0xa0 | `mLoadArea` | `MtSphere` | 16 |  |
| 0xb0 | `mIsLoadLotRes` | `bool` |  |  |
| 0xb1 | `mIsKillAreaInside` | `bool` |  |  |
| 0xb4 | `mDeleteCondition` | `cGroupParam::stDeleteCondition` | 4 |  |
| 0xb8 | `mLifeAreaArray` | `MtTypedArray<cGroupParam::cLifeArea>` | 32 |  |
| 0xd8 | `mKillAreaType` | `cGroupParam::KILL_AREA_TYPE` |  |  |
| 0xe0 | `mKillAreaList` | `MtTypedArray<AreaHitShape>` | 32 |  |
| 0x100 | `mAreaHitList` | `MtTypedArray<cAreaHit>` | 32 |  |
| 0x120 | `(anonymous)` | `cGroupParam::anonymous_type` |  |  |
| 0x120 | `(anonymous)` | `anonymous_type` |  |  |
| 0x120 | `mInvalidFlag` | `u32` |  |  |
| 0x120 | `mAlivePriority` | `u32` |  |  |
| 0x120 | `mDataPriority` | `u32` |  |  |
| 0x124 | `mAlivePriorityCnt` | `u32` |  |  |
| 0x128 | `mAreaHitUseCount` | `u32` |  |  |
| 0x12c | `mIsDieStageBoss` | `bool` |  |  |
| 0x130 | `mLayoutIDArray` | `MtTypedArray<cGroupParam::cID>` | 32 |  |
| 0x150 | `mSetInfoList` | `MtArray` | 32 |  |
| 0x170 | `mRandomSeed` | `u32` |  |  |
| 0x174 | `mIsRequestList` | `bool` |  |  |
| 0x175 | `mIsSetupList` | `bool` |  |  |
| 0x176 | `mIsResetList` | `bool` |  |  |
| 0x178 | `mResetContextList` | `MtArray` | 32 |  |
| 0x198 | `mDriftType` | `u8` |  |  |
| 0x19c | `mSubGroupRequestBit` | `u32` |  |  |
| 0x1a0 | `mSubGroupSetupBit` | `u32` |  |  |
| 0x1a8 | `mDropItemList` | `MtArray` | 32 |  |
| 0x1c8 | `mIsRequestDrop` | `bool` |  |  |
| 0x1c9 | `mIsSetupDrop` | `bool` |  |  |
| 0x1d0 | `mNameEnemyParams` | `nDDOUtility::cArray<CDataNamedEnemyParamClient, 5>` |  |  |
| 0x310 | `mResetTimer` | `f32` |  |  |
| 0x314 | `mIsDestroy` | `bool` |  |  |
| 0x318 | `mGroupQuestId` | `u32` |  |  |

## Enums

### `cGroupParam::DROP_TYPE`

| Enumerator | Value | Meaning |
| --- | --- | --- |
| `SET_TYPE_DROP` | 0 |  |
| `SET_TYPE_AREA` | 1 |  |

### `cGroupParam::KILL_AREA_TYPE`

| Enumerator | Value | Meaning |
| --- | --- | --- |
| `KILL_AREA_ALL` | 0 |  |
| `KILL_AREA_SHAPE` | 1 |  |

## Where the code reads it

- `cLayoutSetEnemy::addOmControlToDrop` (`shared/cLayoutSetEnemy.cpp`)
- `cLayoutSetEnemy::moveSetUnitSubGroupSever` (`shared/cLayoutSetEnemy.cpp`)
- `rLayoutGroupParamList::destruct` (`shared/rLayoutGroupParam.cpp`)
- `rLayoutGroupParamList::load` (`shared/rLayoutGroupParam.cpp`)
- `sSetManager::addPartsGroup` (`shared/sSetManager.cpp`)
- `sSetManager::createLotPartsSub` (`shared/sSetManager.cpp`)
- `sSetManager::createLotSub` (`shared/sSetManager.cpp`)
- `sSetManager::registerEmData` (`shared/sSetManager.cpp`)
- `sSetManager::setKilledMgrData` (`shared/sSetManager.cpp`)
- `save` (`derived/rLayoutGroupParamList.save.cpp`)
- `uControlEnemy::move` (`rLayout/uControlEnemy.cpp`)
- `uDDOModel::getGroupParam` (`shared/uDDOModel.cpp`)
- `uDDOModel::setGroupParam` (`shared/uDDOModel.cpp`)
- `~MtTypedArray` (`rStageConnect/cPartsGroupList.cpp`)

## Related

- Base: `MtObject`
- The resource: [`rLayoutGroupParamList`](../../resource-classes/stage-and-map/rLayoutGroupParamList.md)

<!-- data-model:generated end -->
