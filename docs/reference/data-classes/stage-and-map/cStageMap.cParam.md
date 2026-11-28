# `cStageMap::cParam`

<!-- data-model:generated begin -->
## At a glance

| | |
| --- | --- |
| Base chain | `cStageMap::cParam : MtObject` |
| Size | 48 bytes (0x30), a class |
| Header | `recompilation/src/DD_ONLINE/prog/rStageMap.h` |
| Held by | `cStageMap::mParamList` |
| Reached from | [`rStageMap`](../../resource-classes/stage-and-map/rStageMap.md) |

## Fields

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x8 | `mAreaNo` | `u32` |  |  |
| 0xc | `mSize` | `f32` |  |  |
| 0x10 | `mModelName` | `MtString` | 8 |  |
| 0x20 | `mConnectPos` | `MtVector3` | 16 |  |

## Where the code reads it

- `cStageMap::cParam::MyDTI::newInstance` (`rStageMap/rStageMap.cpp`)
- `rStageMap::loadData` (`rStageMap/rStageMap.cpp`)
- `save` (`derived/rStageMap.save.cpp`)
- `~MtTypedArray` (`rStageMap/rStageMap.cpp`)

## Related

- Base: `MtObject`
- The resource: [`rStageMap`](../../resource-classes/stage-and-map/rStageMap.md)

<!-- data-model:generated end -->
