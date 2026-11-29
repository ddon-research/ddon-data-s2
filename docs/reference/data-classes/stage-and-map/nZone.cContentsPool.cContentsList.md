# `nZone::cContentsPool::cContentsList`

<!-- data-model:generated begin -->
## At a glance

| | |
| --- | --- |
| Base chain | `nZone::cContentsPool::cContentsList : MtObject` |
| Size | 128 bytes (0x80), a class |
| Header | `recompilation/src/XFramework/nZone.h` |
| Held by | `nZone::cContentsPool::mContentsListArray` |
| Reached from | [`rZone`](../../resource-classes/stage-and-map/rZone.md) |

## Fields

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x8 | `mZoneContentsArray` | `MtArray` | 32 | The list's contents objects. |
| 0x28 | `mGroupID` | `s32` |  | The group the list is for. |
| 0x2c | `mRunCounter` | `u32[19]` |  | Run-time counters, 19 *(inferred: the name)*. |
| 0x78 | `mFlgNativeData` | `bool` |  | The list lives in the resource's buffer. |

## Values

No `nZone::cContentsPool::cContentsList` record is stored by the reconstruction's own `load`, run over the client's files. Generated from the client's files; do not edit by hand.

## Where the code reads it

- `nZone::cContentsPool::cContentsList::MyDTI::newInstance` (`shared/nZone.cpp`)
- `nZone::cContentsPool::loadBeforeAllocateAlign4` (`shared/nZone.cpp`)
- `nZone::cLayoutElement::getContentsList` (`shared/nZone.cpp`)
- `~MtTypedArray` (`shared/nZone.cpp`)

## Related

- Base: `MtObject`
- The resource: [`rZone`](../../resource-classes/stage-and-map/rZone.md)

<!-- data-model:generated end -->
