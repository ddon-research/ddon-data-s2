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

The reconstruction's own `load` ran over 2,054 files of the resource classes that hold `cGroupParam::cID`; no value of `cGroupParam::cID` is recorded from them. Generated from the client's files; do not edit by hand.

## Where the code reads it

- `rLayoutGroupParamList::load` (`recompilation/src/DD_ONLINE/prog/rLayoutGroupParam.cpp`)
- the reconstruction's [derived save](../../glossary.md#derived-save) of `rLayoutGroupParamList`, which the export leaves out

## Related

- Base: `MtObject`
- The resource class: [`rLayoutGroupParamList`](../../resource-classes/stage-and-map/rLayoutGroupParamList.md)

<!-- data-model:generated end -->

## Sample

A file of [`rLayoutGroupParamList`](../../resource-classes/stage-and-map/rLayoutGroupParamList.md), the resource class that holds it, as a JSON document of the client's text dump, with the names the client's own tables give its ids and enum values beside them: [`client/02030004-v2/stage/st0100/st0100/scr/st0100/etc/st0100_e.gpl.json`](/client/02030004-v2/stage/st0100/st0100/scr/st0100/etc/st0100_e.gpl.json).
