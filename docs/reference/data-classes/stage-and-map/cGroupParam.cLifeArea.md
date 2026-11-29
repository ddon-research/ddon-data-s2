# `cGroupParam::cLifeArea`

<!-- data-model:generated begin -->
## At a glance

| | |
| --- | --- |
| Base chain | `cGroupParam::cLifeArea : MtObject` |
| Size | 40 bytes (0x28), a class |
| Header | `recompilation/src/DD_ONLINE/prog/rLayoutGroupParam.h` |
| Held by | `cGroupParam::mLifeAreaArray`, `nLayoutGroupParam::NativeAllocInfo::pLifeAreaArray` |
| Reached from | [`rLayoutGroupParamList`](../../resource-classes/stage-and-map/rLayoutGroupParamList.md) |

## Fields

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x8 | `mShapeList` | `MtTypedArray<AreaHitShape>` | 32 | The life area's shapes: a `u32` count, then that many `AreaHitShape` records (`cLifeArea::load`). |

## Values

No `cGroupParam::cLifeArea` record is stored by the reconstruction's own `load`, run over the client's files. Generated from the client's files; do not edit by hand.

## Where the code reads it

- `cGroupParam::cLifeArea::MyDTI::newInstance` (`shared/rLayoutGroupParam.cpp`)
- `rLayoutGroupParamList::load` (`shared/rLayoutGroupParam.cpp`)
- `save` (`derived/rLayoutGroupParamList.save.cpp`)
- `~MtTypedArray` (`shared/rLayoutGroupParam.cpp`)

## Related

- Base: `MtObject`
- The resource: [`rLayoutGroupParamList`](../../resource-classes/stage-and-map/rLayoutGroupParamList.md)

<!-- data-model:generated end -->
