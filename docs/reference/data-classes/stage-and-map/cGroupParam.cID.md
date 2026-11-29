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
| 0x8 | `mLayoutID` | `nLayout::stLayoutID` | 4 | A layout's id: `mArea` (the stage number, `st0123` → 123) and `mGroup`, the first two `u32` of `cID::load`; the parts of a `.lot` file name (see rLayout). |
| 0xc | `mSplitID` | `nLayout::stSplitID` | 4 | The layout's split cell: `mSplitX` and `mSplitZ`, the last two `u32` of `cID::load`. |

## Values

No `cGroupParam::cID` record is stored by the reconstruction's own `load`, run over the client's files. Generated from the client's files; do not edit by hand.

## Where the code reads it

- `rLayoutGroupParamList::load` (`shared/rLayoutGroupParam.cpp`)
- `save` (`derived/rLayoutGroupParamList.save.cpp`)
- `~MtTypedArray` (`shared/rLayoutGroupParam.cpp`)

## Related

- Base: `MtObject`
- The resource: [`rLayoutGroupParamList`](../../resource-classes/stage-and-map/rLayoutGroupParamList.md)

<!-- data-model:generated end -->
