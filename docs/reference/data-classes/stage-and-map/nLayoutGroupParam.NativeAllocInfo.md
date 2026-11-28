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
| 0x0 | `pIdArray` | `cGroupParam::cID*` |  |  |
| 0x8 | `IdUseNum` | `u32` |  |  |
| 0xc | `IdMaxNum` | `u32` |  |  |
| 0x10 | `pLifeAreaArray` | `cGroupParam::cLifeArea*` |  |  |
| 0x18 | `LifeAreaUseNum` | `u32` |  |  |
| 0x1c | `LifeAreaMaxNum` | `u32` |  |  |
| 0x20 | `pAreaHitShapeArray` | `AreaHitShape*` |  |  |
| 0x28 | `AreaHitShapeUseNum` | `u32` |  |  |
| 0x2c | `AreaHitShapeMaxNum` | `u32` |  |  |
| 0x30 | `ShapeAllocInfo` | `AreaHitShape::NativeAllocInfo` | 96 |  |

## Where the code reads it

- `cGroupParam::cLifeArea::load` (`shared/rLayoutGroupParam.cpp`)
- `cGroupParam::load` (`shared/rLayoutGroupParam.cpp`)
- `save` (`derived/rLayoutGroupParamList.save.cpp`)

## Related

- The resource: [`rLayoutGroupParamList`](../../resource-classes/stage-and-map/rLayoutGroupParamList.md)

<!-- data-model:generated end -->
