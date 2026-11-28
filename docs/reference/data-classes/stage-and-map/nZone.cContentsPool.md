# `nZone::cContentsPool`

<!-- data-model:generated begin -->
## At a glance

| | |
| --- | --- |
| Base chain | `nZone::cContentsPool : MtObject` |
| Size | 48 bytes (0x30), a class |
| Header | `recompilation/src/XFramework/nZone.h` |
| Held by | `cZoneLayout::mpContentsPool`, `nZone::cLayoutElement::mpContentsPool`, `rZone::mContentsPool` |
| Reached from | [`rZone`](../../resource-classes/stage-and-map/rZone.md) |

## Fields

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x8 | `mContentsListArray` | `MtTypedArray<nZone::cContentsPool::cContentsList>` | 32 |  |
| 0x28 | `mFlgNativeData` | `bool` |  |  |

## Where the code reads it

- `nZone::cLayoutElement::copyFromSystem` (`shared/nZone.cpp`)

## Related

- Base: `MtObject`
- The resource: [`rZone`](../../resource-classes/stage-and-map/rZone.md)

<!-- data-model:generated end -->
