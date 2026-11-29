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
| 0x8 | `mContentsListArray` | `MtTypedArray<nZone::cContentsPool::cContentsList>` | 32 | The contents lists: per list, the objects (sound, light or effect settings) the elements of one id carry *(inferred: the names and the zone users)*. |
| 0x28 | `mFlgNativeData` | `bool` |  | The lists live in the resource's buffer. |

## Values

No `nZone::cContentsPool` record is stored by the reconstruction's own `load`, run over the client's files. Generated from the client's files; do not edit by hand.

## Where the code reads it

- `nZone::cLayoutElement::copyFromSystem` (`shared/nZone.cpp`)

## Related

- Base: `MtObject`
- The resource: [`rZone`](../../resource-classes/stage-and-map/rZone.md)

<!-- data-model:generated end -->
