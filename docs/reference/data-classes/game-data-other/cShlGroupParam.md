# `cShlGroupParam`

<!-- data-model:generated begin -->
## At a glance

| | |
| --- | --- |
| Base chain | `cShlGroupParam : MtObject` |
| Size | 104 bytes (0x68), a class |
| Header | `recompilation/src/DD_ONLINE/prog/rShlParamList.h` |
| Held by | `cShlParamBase::pGroupParam` |
| Reached from | [`rShlParamList`](../../resource-classes/game-data-other/rShlParamList.md) |

## Fields

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x8 | `mShlList` | `MtArray` | 32 |  |
| 0x28 | `name` | `MtString` | 8 |  |
| 0x30 | `epvPath` | `MtString[2]` | 16 |  |
| 0x40 | `sePath` | `MtString[2]` | 16 |  |
| 0x50 | `colPath` | `MtString` | 8 |  |
| 0x58 | `ddoVersion` | `u32` |  |  |
| 0x5c | `seOption` | `u32` |  |  |
| 0x60 | `isNoArc` | `bool` |  |  |

## Where the code reads it

- `cShlGroupParam::MyDTI::newInstance` (`rShlParamList/rShlParamList.cpp`)

## Related

- Base: `MtObject`
- The resource: [`rShlParamList`](../../resource-classes/game-data-other/rShlParamList.md)

<!-- data-model:generated end -->
