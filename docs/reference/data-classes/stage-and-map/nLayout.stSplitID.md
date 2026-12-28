# `nLayout::stSplitID`

<!-- data-model:generated begin -->
## At a glance

| | |
| --- | --- |
| Base chain | `nLayout::stSplitID` |
| Size | 4 bytes (0x4), a struct |
| Header | `recompilation/src/DD_ONLINE/prog/nLayout.h` |
| Held by | `cGroupParam::cID::mSplitID`, `rLayout::mSplitID`, `rLayout::SetInfo::mSplitID` |
| Reached from | [`rLayout`](../../resource-classes/stage-and-map/rLayout.md), [`rLayoutGroupParamList`](../../resource-classes/stage-and-map/rLayoutGroupParamList.md) |

## Fields

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x0 | `(anonymous)` | `nLayout::stSplitID::anonymous_type` |  | The union of the split's two coordinates and their word `mSplitID`. |
| 0x0 | `(anonymous)` | `anonymous_type` |  | The union of the split's two coordinates and their word `mSplitID`. |
| 0x0, bit 0 | `mSplitX` | `u32 : 16` | 16 bits | The split's column: the number after `m` in a `.lot` name (`st0123_16m19n` → 19), set by `rLayout::filePath2SplitID`. |
| 0x0, bit 16 | `mSplitZ` | `u32 : 16` | 16 bits | The split's row: the number after the first `_` (16 in that name). |
| 0x0 | `mSplitID` | `u32` |  | Both as one word, for comparing splits. |

## Values

The reconstruction's own `load` ran over 15,702 files of the resource classes that hold `nLayout::stSplitID`; no value of `nLayout::stSplitID` is recorded from them. Generated from the client's files; do not edit by hand.

## Where the code reads it

- `cOmControl::InputLot::InputLot` (`recompilation/src/DD_ONLINE/prog/cOmControl.cpp`)
- `cQuestUnitGroup::createNpc` (`recompilation/src/DD_ONLINE/prog/cQuestUnitManager.cpp`)
- `cQuestUnitGroup::createOm` (`recompilation/src/DD_ONLINE/prog/cQuestUnitManager.cpp`)
- `cpLayout::cpLayout` (`recompilation/src/DD_ONLINE/prog/cpLayout.cpp`)
- `rLayout::filePath2SplitID` (`recompilation/src/DD_ONLINE/prog/rLayout.cpp`)
- `sControlManager::applyHumanEnemyInfo` (`recompilation/src/DD_ONLINE/prog/sControlManager.cpp`)
- `sSetManager::registerEmData` (`recompilation/src/DD_ONLINE/prog/sSetManager.cpp`)
- `sSetManager::releaseSplitPartsSet` (`recompilation/src/DD_ONLINE/prog/sSetManager.cpp`)
- `uDDOModel::setSplitId` (`recompilation/src/DD_ONLINE/prog/uDDOModel.cpp`)

## Related

- The resource classes: [`rLayout`](../../resource-classes/stage-and-map/rLayout.md), [`rLayoutGroupParamList`](../../resource-classes/stage-and-map/rLayoutGroupParamList.md)

<!-- data-model:generated end -->

## Sample

A file of [`rLayout`](../../resource-classes/stage-and-map/rLayout.md), the resource class that holds it, as a JSON document of the client's text dump, with the names the client's own tables give its ids and enum values beside them: [`client/02030004-v2/stage/pd000/pd000_00/scr/pd/pd000/etc/pd000_00m00n_s04.lot.json`](/client/02030004-v2/stage/pd000/pd000_00/scr/pd/pd000/etc/pd000_00m00n_s04.lot.json).
