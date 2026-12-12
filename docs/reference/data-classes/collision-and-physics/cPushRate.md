# `cPushRate`

<!-- data-model:generated begin -->
## At a glance

| | |
| --- | --- |
| Base chain | `cPushRate : MtObject` |
| Size | 32 bytes (0x20), a class |
| Header | `recompilation/src/DD_ONLINE/prog/rPushRate.h` |
| Reached from | [`rPushRate`](../../resource-classes/collision-and-physics/rPushRate.md) |

## Fields

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x8 | `mRate` | `f32[6]` |  | Six rates, how strongly characters push each other *(inferred: the class's name; the six slots' meaning is not in DWARF)*. |

## Values

Over every file in which the reconstruction's own `load`, run over the client's files, stored `cPushRate` records: 18 records in 3 files. Generated from the client's files; do not edit by hand.

### Field values

No field holds a printed value.

## Where the code reads it

- `rPushRate::loadData` (`recompilation/src/DD_ONLINE/prog/rPushRate.cpp`)
- the reconstruction's [derived save](../../glossary.md#derived-save) of `rPushRate`, which the export leaves out

## Related

- Base: `MtObject`
- The resource class: [`rPushRate`](../../resource-classes/collision-and-physics/rPushRate.md)

<!-- data-model:generated end -->

## Sample

A file of [`rPushRate`](../../resource-classes/collision-and-physics/rPushRate.md), the resource class that holds it, as a JSON document of the client's text dump, with the names the client's own tables give its ids and enum values beside them: [`client/02030004-v2/collision_common/etc/collision/fix.push_rate.json`](/client/02030004-v2/collision_common/etc/collision/fix.push_rate.json).
