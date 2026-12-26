# `cEmScaleTable`

<!-- data-model:generated begin -->
## At a glance

| | |
| --- | --- |
| Base chain | `cEmScaleTable : MtObject` |
| Size | 32 bytes (0x20), a class |
| Header | `recompilation/src/DD_ONLINE/prog/rEmScaleTable.h` |
| Reached from | [`rEmScaleTable`](../../resource-classes/game-data-tables/rEmScaleTable.md) |

## Fields

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x8 | `mBoneNo` | `u32` |  | The joint to scale *(inferred from the name)*. |
| 0xc | `mFrame` | `f32` |  | How long the scale change takes, in frames: 0, 15, 30, 60 *(inferred from the name)*. |
| 0x10 | `mScale` | `MtVector3` | 16 | The joint's target scale, x, y, z *(inferred from the name)*. |

## Values

Over every file in which the reconstruction's own `load`, run over the client's files, stored `cEmScaleTable` records: 82 records in 24 files. Generated from the client's files; do not edit by hand.

### Field values

| Field | Offset | Values | Distinct | Least | Greatest | Commonest |
| --- | --- | --- | --- | --- | --- | --- |
| `mBoneNo` | 0x8 | 82 | 8 | `4` | `237` | `7` (24), `100` (16), `105` (16) |
| `mFrame` | 0xc | 82 | 4 | `0` | `60` | `15` (38), `60` (20), `0` (12) |

## Where the code reads it

- `cpStatusChange::setChangeStatusBit` (`recompilation/src/DD_ONLINE/prog/cpStatusChange.cpp`)
- `cpStatusChange::setEnemyStatusChange` (`recompilation/src/DD_ONLINE/prog/cpStatusChange.cpp`)
- `rEmScaleTable::loadData` (`recompilation/src/DD_ONLINE/prog/rEmScaleTable.cpp`)
- the reconstruction's [derived save](../../glossary.md#derived-save) of `rEmScaleTable`, which the export leaves out

## Related

- Base: `MtObject`
- The resource class: [`rEmScaleTable`](../../resource-classes/game-data-tables/rEmScaleTable.md)

<!-- data-model:generated end -->

## Sample

A file of [`rEmScaleTable`](../../resource-classes/game-data-tables/rEmScaleTable.md), the resource class that holds it, as a JSON document of the client's text dump, with the names the client's own tables give its ids and enum values beside them: [`client/02030004-v2/EM/EM010300/obj/em/em010300/params/em010300.esl.json`](/client/02030004-v2/EM/EM010300/obj/em/em010300/params/em010300.esl.json).
