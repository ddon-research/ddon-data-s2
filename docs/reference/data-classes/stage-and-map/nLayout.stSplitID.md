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
| 0x0 | `mSplitX` | `u32` |  | The split's column: the number after `m` in a `.lot` name (`st0123_16m19n` → 19), set by `rLayout::filePath2SplitID`. |
| 0x0 | `mSplitZ` | `u32` |  | The split's row: the number after the first `_` (16 in that name). |
| 0x0 | `mSplitID` | `u32` |  | Both as one word, for comparing splits. |

## Values

No `nLayout::stSplitID` record is stored by the reconstruction's own `load`, run over the client's files. Generated from the client's files; do not edit by hand.

## Where the code reads it

- `rLayout::filePath2SplitID` (`shared/rLayout.cpp`)
- `sSetManager::registerEmData` (`shared/sSetManager.cpp`)
- `sSetManager::releaseSplitPartsSet` (`shared/sSetManager.cpp`)
- `uDDOModel::setSplitId` (`shared/uDDOModel.cpp`)

## Related

- The resource: [`rLayout`](../../resource-classes/stage-and-map/rLayout.md)
- The resource: [`rLayoutGroupParamList`](../../resource-classes/stage-and-map/rLayoutGroupParamList.md)

<!-- data-model:generated end -->
