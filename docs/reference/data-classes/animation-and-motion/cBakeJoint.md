# `cBakeJoint`

<!-- data-model:generated begin -->
## At a glance

| | |
| --- | --- |
| Base chain | `cBakeJoint : MtObject` |
| Size | 16 bytes (0x10), a class |
| Header | `recompilation/src/DD_ONLINE/prog/rBakeJoint.h` |
| Reached from | [`rBakeJoint`](../../resource-classes/animation-and-motion/rBakeJoint.md) |

## Fields

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x8 | `mBake` | `bool` |  | Whether the joint's pose is baked; true on 261 of the 1,024 joints of the four files. *(inferred: the name)* |
| 0x9 | `mRefJnt` | `u8` |  | The joint it is baked against, or 255 for none (763 records); 4, 8 and 12 are the commonest. *(inferred: the name)* |

## Values

Over every file in which the reconstruction's own `load`, run over the client's files, stored `cBakeJoint` records: 1,024 records in 4 files. Generated from the client's files; do not edit by hand.

### Field values

| Field | Offset | Values | Distinct | Least | Greatest | Commonest |
| --- | --- | --- | --- | --- | --- | --- |
| `mBake` | 0x8 | 1,024 | 2 |  |  | `false` (763), `true` (261) |
| `mRefJnt` | 0x9 | 1,024 | 17 | `4` | `255` | `255` (763), `4` (156), `12` (32) |

## Where the code reads it

- `rBakeJoint::loadCore` (`recompilation/src/DD_ONLINE/prog/rBakeJoint.cpp`)
- `rBakeJoint::loadData` (`recompilation/src/DD_ONLINE/prog/rBakeJoint.cpp`)
- `rTbl2<cBakeJoint>::allocData` (`recompilation/src/DD_ONLINE/prog/rBakeJoint.cpp`)
- the reconstruction's [derived save](../../glossary.md#derived-save) of `rBakeJoint`, which the export leaves out

## Related

- Base: `MtObject`
- The resource class: [`rBakeJoint`](../../resource-classes/animation-and-motion/rBakeJoint.md)

<!-- data-model:generated end -->

## Sample

A file of [`rBakeJoint`](../../resource-classes/animation-and-motion/rBakeJoint.md), the resource class that holds it, as a JSON document of the client's text dump, with the names the client's own tables give its ids and enum values beside them: [`client/02030004-v2/Human/obj/pl/pl000000/param/etc/bake_event_high.bjt.json`](/client/02030004-v2/Human/obj/pl/pl000000/param/etc/bake_event_high.bjt.json).
