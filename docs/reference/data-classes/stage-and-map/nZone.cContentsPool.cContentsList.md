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

The reconstruction's own `load` ran over 3,141 files of the resource classes that hold `nZone::cContentsPool::cContentsList`; no value of `nZone::cContentsPool::cContentsList` is recorded from them. Generated from the client's files; do not edit by hand.

## Where the code reads it

- `cZoneListenerEffectEFL::notified` (`recompilation/src/DD_ONLINE/prog/cZoneListenerEffect.cpp`)
- `nZone::cContentsPool::loadBeforeAllocateAlign4` (`recompilation/src/XFramework/nZone.cpp`)
- `nZone::cLayoutElement::copyContents` (`recompilation/src/XFramework/nZone.cpp`)
- `nZone::cLayoutElement::getContents` (`recompilation/src/XFramework/nZone.cpp`)
- `nZone::cLayoutElement::getContentsList` (`recompilation/src/XFramework/nZone.cpp`)
- `nZone::cLayoutElement::getContentsNum` (`recompilation/src/XFramework/nZone.cpp`)
- `nZone::cLayoutElement::setContentsPoolGroupIDForUI` (`recompilation/src/XFramework/nZone.cpp`)

## Related

- Base: `MtObject`
- The resource class: [`rZone`](../../resource-classes/stage-and-map/rZone.md)

<!-- data-model:generated end -->

## Sample

A file of [`rZone`](../../resource-classes/stage-and-map/rZone.md), the resource class that holds it, as a JSON document of the client's text dump, with the names the client's own tables give its ids and enum values beside them: [`client/02030004-v2/om/om502530/obj/om/om502530/etc/tri_om502530.zon.json`](/client/02030004-v2/om/om502530/obj/om/om502530/etc/tri_om502530.zon.json).
