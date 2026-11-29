# `cAnimalData`

<!-- data-model:generated begin -->
## At a glance

| | |
| --- | --- |
| Base chain | `cAnimalData : MtObject` |
| Size | 48 bytes (0x30), a class |
| Header | `recompilation/src/DD_ONLINE/prog/rAnimalData.h` |
| Reached from | [`rAnimalData`](../../resource-classes/game-data-tables/rAnimalData.md) |

## Fields

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x10 | `mPos` | `MtVector3` | 16 | Where an ambient animal stands in the stage, world units *(inferred from the name; the one file, `st0211.aml`, is stage 211, "Arisen's Room" in `stage_list.slt`)*. |
| 0x20 | `mAngle` | `MtVector3` | 16 | The animal's rotation, Euler angles in radians *(inferred: the type and `cSetInfoCoord`'s `mAngle`)*. |

## Values

Over every file in which the reconstruction's own `load`, run over the client's files, stored `cAnimalData` records: 14 records in 1 file. Generated from the client's files; do not edit by hand.

### Field values

No field holds a printed value.

## Where the code reads it

- `allocData` (`rAnimalData/rAnimalData.cpp`)
- `allocData` (`shared/rTbl2.cpp`)
- `cAnimalData::MyDTI::newInstance` (`rAnimalData/rAnimalData.cpp`)
- `deleteData` (`shared/rTbl2.cpp`)
- `getData` (`rAnimalData/rAnimalData.cpp`)
- `getDataNum` (`rAnimalData/rAnimalData.cpp`)
- `load` (`rAnimalData/rAnimalData.cpp`)
- `loadCore` (`rAnimalData/rAnimalData.cpp`)
- `rAnimalData::loadData` (`rAnimalData/rAnimalData.cpp`)
- `save` (`derived/rAnimalData.save.cpp`)
- `~rTbl2` (`rAnimalData/rAnimalData.cpp`)

## Related

- Base: `MtObject`
- The resource: [`rAnimalData`](../../resource-classes/game-data-tables/rAnimalData.md)

<!-- data-model:generated end -->
