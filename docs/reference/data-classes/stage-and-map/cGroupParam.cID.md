# `cGroupParam::cID`

<!-- data-model:generated begin -->
## At a glance

| | |
| --- | --- |
| Base chain | `cGroupParam::cID : MtObject` |
| Size | 16 bytes (0x10), a class |
| Header | `recompilation/src/DD_ONLINE/prog/rLayoutGroupParam.h` |
| Held by | `cGroupParam::mLayoutIDArray`, `nLayoutGroupParam::NativeAllocInfo::pIdArray` |
| Reached from | [`rLayoutGroupParamList`](../../resource-classes/stage-and-map/rLayoutGroupParamList.md) |

## Fields

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x8 | `mLayoutID` | `nLayout::stLayoutID` | 4 |  |
| 0xc | `mSplitID` | `nLayout::stSplitID` | 4 |  |

## Where the code reads it

- `rLayoutGroupParamList::load` (`shared/rLayoutGroupParam.cpp`)
- `save` (`derived/rLayoutGroupParamList.save.cpp`)
- `~MtTypedArray` (`shared/rLayoutGroupParam.cpp`)

## Related

- Base: `MtObject`
- The resource: [`rLayoutGroupParamList`](../../resource-classes/stage-and-map/rLayoutGroupParamList.md)

<!-- data-model:generated end -->
