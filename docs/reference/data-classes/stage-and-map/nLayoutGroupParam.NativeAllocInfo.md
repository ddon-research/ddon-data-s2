# `nLayoutGroupParam::NativeAllocInfo`

<!-- data-model:generated begin -->
## At a glance

| | |
| --- | --- |
| Base chain | `nLayoutGroupParam::NativeAllocInfo` |
| Size | 144 bytes (0x90), a struct |
| Header | `recompilation/src/DD_ONLINE/prog/rLayoutGroupParam.h` |
| Held by | `rLayoutGroupParamList::mAllocInfo` |
| Reached from | [`rLayoutGroupParamList`](../../resource-classes/stage-and-map/rLayoutGroupParamList.md) |

## Fields

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x0 | `pIdArray` | `cGroupParam::cID*` |  | Not in the file: the part of the load's one buffer that holds every group's `cGroupParam::cID` records. |
| 0x8 | `IdUseNum` | `u32` |  | `cID` records taken so far; `cGroupParam::load` fails when a group would pass `IdMaxNum`. |
| 0xc | `IdMaxNum` | `u32` |  | `cID` records in the buffer: the file's `IdTotalNum`. |
| 0x10 | `pLifeAreaArray` | `cGroupParam::cLifeArea*` |  | The buffer part for the `cGroupParam::cLifeArea` records. |
| 0x18 | `LifeAreaUseNum` | `u32` |  | Life areas taken so far. |
| 0x1c | `LifeAreaMaxNum` | `u32` |  | Life areas in the buffer: the file's `LifeAreaTotalNum`. |
| 0x20 | `pAreaHitShapeArray` | `AreaHitShape*` |  | The buffer part for every `AreaHitShape`: area-hit, life-area and kill-area shapes alike. |
| 0x28 | `AreaHitShapeUseNum` | `u32` |  | Shapes taken so far. |
| 0x2c | `AreaHitShapeMaxNum` | `u32` |  | Shapes in the buffer: the file's `AreaHitShapeTotalNum`. |
| 0x30 | `ShapeAllocInfo` | `AreaHitShape::NativeAllocInfo` | 96 | The buffer parts for the zone shapes themselves, one per kind, handed to each `AreaHitShape::load`. |

## Values

The reconstruction's own `load` ran over 2,054 files of the resource classes that hold `nLayoutGroupParam::NativeAllocInfo`; no value of `nLayoutGroupParam::NativeAllocInfo` is recorded from them. Generated from the client's files; do not edit by hand.

## Where the code reads it

- `cGroupParam::cLifeArea::load` (`recompilation/src/DD_ONLINE/prog/rLayoutGroupParam.cpp`)
- `cGroupParam::load` (`recompilation/src/DD_ONLINE/prog/rLayoutGroupParam.cpp`)
- the reconstruction's [derived save](../../glossary.md#derived-save) of `rLayoutGroupParamList`, which the export leaves out

## Related

- The resource class: [`rLayoutGroupParamList`](../../resource-classes/stage-and-map/rLayoutGroupParamList.md)

<!-- data-model:generated end -->

## Sample

A file of [`rLayoutGroupParamList`](../../resource-classes/stage-and-map/rLayoutGroupParamList.md), the resource class that holds it, as a JSON document of the client's text dump, with the names the client's own tables give its ids and enum values beside them: [`client/02030004-v2/stage/st0100/st0100/scr/st0100/etc/st0100_e.gpl.json`](/client/02030004-v2/stage/st0100/st0100/scr/st0100/etc/st0100_e.gpl.json).
