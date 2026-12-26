# `cJointOrder`

<!-- data-model:generated begin -->
## At a glance

| | |
| --- | --- |
| Base chain | `cJointOrder : MtObject` |
| Size | 24 bytes (0x18), a class |
| Header | `recompilation/src/DD_ONLINE/prog/rJointOrder.h` |
| Reached from | [`rJointOrder`](../../resource-classes/animation-and-motion/rJointOrder.md) |

## Fields

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x8 | `mNum` | `u32` |  | The number of joints in the list, 0 to 196; `loadData` allocates that many bytes. |
| 0x10 | `mpJointTable` | `u8*` |  | The list's joint numbers, one byte each. |

## Values

Over every file in which the reconstruction's own `load`, run over the client's files, stored `cJointOrder` records: 1,705 records in 243 files. Generated from the client's files; do not edit by hand.

### Field values

| Field | Offset | Values | Distinct | Least | Greatest | Commonest |
| --- | --- | --- | --- | --- | --- | --- |
| `mNum` | 0x8 | 1,705 | 34 | `0` | `196` | `1` (243), `11` (198), `10` (167) |

## Where the code reads it

- `rJointOrder::loadCore` (`recompilation/src/DD_ONLINE/prog/rJointOrder.cpp`)
- `rJointOrder::loadData` (`recompilation/src/DD_ONLINE/prog/rJointOrder.cpp`)
- `rTbl2<cJointOrder>::allocData` (`recompilation/src/DD_ONLINE/prog/rJointOrder.cpp`)
- the reconstruction's [derived save](../../glossary.md#derived-save) of `rJointOrder`, which the export leaves out
- `uDDOActorModelPl::updateWorldMatrix` (`recompilation/src/DD_ONLINE/prog/uDDOActorModelPl.cpp`)
- `uEnemy::calcWorldMatrix` (`recompilation/src/DD_ONLINE/prog/uEnemy.cpp`)
- `uHuman::calcWorldMatrix` (`recompilation/src/DD_ONLINE/prog/uHuman.cpp`)

## Related

- Base: `MtObject`
- The resource class: [`rJointOrder`](../../resource-classes/animation-and-motion/rJointOrder.md)

<!-- data-model:generated end -->

## Sample

A file of [`rJointOrder`](../../resource-classes/animation-and-motion/rJointOrder.md), the resource class that holds it, as a JSON document of the client's text dump, with the names the client's own tables give its ids and enum values beside them: [`client/02030004-v2/EM/EM010100/obj/em/em010100/params/em010100.jnt_order.json`](/client/02030004-v2/EM/EM010100/obj/em/em010100/params/em010100.jnt_order.json).
