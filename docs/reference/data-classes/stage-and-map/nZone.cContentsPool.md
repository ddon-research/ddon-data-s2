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

The reconstruction's own `load` ran over 3,141 files of the resource classes that hold `nZone::cContentsPool`; no value of `nZone::cContentsPool` is recorded from them. Generated from the client's files; do not edit by hand.

## Where the code reads it

- `cZoneLayout::repairValueFromResource` (`recompilation/src/XFramework/cZoneLayout.cpp`)
- `nZone::cLayoutElement::copyFromSystem` (`recompilation/src/XFramework/nZone.cpp`)

## Related

- Base: `MtObject`
- The resource class: [`rZone`](../../resource-classes/stage-and-map/rZone.md)

<!-- data-model:generated end -->

## Sample

A file of [`rZone`](../../resource-classes/stage-and-map/rZone.md), the resource class that holds it, as a JSON document of the client's text dump, with the names the client's own tables give its ids and enum values beside them: [`client/02030004-v2/om/om502530/obj/om/om502530/etc/tri_om502530.zon.json`](/client/02030004-v2/om/om502530/obj/om/om502530/etc/tri_om502530.zon.json).
