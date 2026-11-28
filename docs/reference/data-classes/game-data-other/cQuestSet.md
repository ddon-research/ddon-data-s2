# `cQuestSet`

<!-- data-model:generated begin -->
## At a glance

| | |
| --- | --- |
| Base chain | `cQuestSet : MtObject` |
| Size | 64 bytes (0x40), a class |
| Header | `recompilation/src/DD_ONLINE/prog/rQuestList.h` |
| Held by | `cQuestGroup::mQusetSet` |
| Reached from | [`rQuestList`](../../resource-classes/game-data-other/rQuestList.md) |

## Fields

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x8 | `mpUnit` | `cUnit*` |  |  |
| 0x10 | `mpSetInfo` | `cSetInfo*` |  |  |
| 0x18 | `mSetID` | `s32` |  |  |
| 0x1c | `mKind` | `u32` |  |  |
| 0x20 | `mUnitNo` | `u32` |  |  |
| 0x24 | `mOmID` | `u32` |  |  |
| 0x28 | `mComment` | `MtString` | 8 |  |
| 0x30 | `mQuestId` | `u32` |  |  |
| 0x34 | `mLayoutId` | `nLayout::stLayoutID` | 4 |  |
| 0x38 | `mIsDisp` | `bool` |  |  |

## Where the code reads it

- `cQuestSet::MyDTI::newInstance` (`rQuestList/rQuestList.cpp`)
- `cQuestUnitGroup::createNpc` (`shared/cQuestUnitManager.cpp`)
- `cQuestUnitGroup::createOm` (`shared/cQuestUnitManager.cpp`)
- `cQuestUnitGroup::updateNpc` (`shared/cQuestUnitManager.cpp`)
- `cQuestUnitGroup::updateOm` (`shared/cQuestUnitManager.cpp`)
- `~MtTypedArray` (`rQuestList/rQuestList.cpp`)

## Related

- Base: `MtObject`
- The resource: [`rQuestList`](../../resource-classes/game-data-other/rQuestList.md)

<!-- data-model:generated end -->
