# `nLayout::stLayoutID`

<!-- data-model:generated begin -->
## At a glance

| | |
| --- | --- |
| Base chain | `nLayout::stLayoutID` |
| Size | 4 bytes (0x4), a struct |
| Header | `recompilation/src/DD_ONLINE/prog/nLayout.h` |
| Held by | `cGroupParam::cID::mLayoutID`, `cQuestSet::mLayoutId`, `rLayout::mLayoutID`, `rLayout::SetInfo::mLayoutID` |
| Reached from | [`rLayout`](../../resource-classes/stage-and-map/rLayout.md), [`rLayoutGroupParamList`](../../resource-classes/stage-and-map/rLayoutGroupParamList.md), [`rQuestList`](../../resource-classes/game-data-other/rQuestList.md) |

## Fields

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x0 | `(anonymous)` | `nLayout::stLayoutID::anonymous_type` |  |  |
| 0x0 | `(anonymous)` | `anonymous_type` |  |  |
| 0x0 | `mArea` | `u32` |  |  |
| 0x0 | `mGroup` | `u32` |  |  |
| 0x0 | `mLayoutID` | `u32` |  |  |

## Values

No `nLayout::stLayoutID` record is stored by the reconstruction's own `load`, run over the client's files. Generated from the client's files; do not edit by hand.

## Where the code reads it

- `cGroupParam::searchLayoutID` (`shared/rLayoutGroupParam.cpp`)
- `cpOmGather::setGatherStatus` (`rLayoutGroupParamList/cpOmGather.cpp`)
- `rLayout::filePath2LayoutID` (`shared/rLayout.cpp`)
- `sContextManager::getContextEnemyAlive` (`shared/sContextManager.cpp`)
- `sQuestManagerExt::cTouchOmInfo::getLayoutId` (`shared/sQuestManagerExt.cpp`)
- `sSetManager::addEnemyDie` (`shared/sSetManager.cpp`)
- `sSetManager::cUnitData::reserveCancel` (`shared/sSetManager.cpp`)
- `sSetManager::notifyEmKilled` (`shared/sSetManager.cpp`)
- `sSetManager::notifyEmKilledRcv` (`shared/sSetManager.cpp`)
- `sSetManager::registerEmData` (`shared/sSetManager.cpp`)
- `sSetManager::setKilledMgrData` (`shared/sSetManager.cpp`)
- `sUnitManager::getLayoutUnit` (`shared/sUnitManager.cpp`)
- `uDDOModel::getLayoutId` (`shared/uDDOModel.cpp`)
- `uDDOModel::setLayoutId` (`shared/uDDOModel.cpp`)

## Related

- The resource: [`rLayout`](../../resource-classes/stage-and-map/rLayout.md)
- The resource: [`rLayoutGroupParamList`](../../resource-classes/stage-and-map/rLayoutGroupParamList.md)
- The resource: [`rQuestList`](../../resource-classes/game-data-other/rQuestList.md)

<!-- data-model:generated end -->

**See also:** how the game uses this class in [Quests](../../../explanation/features/quests.md) and [Stages, travel and the area master](../../../explanation/features/world.md).
