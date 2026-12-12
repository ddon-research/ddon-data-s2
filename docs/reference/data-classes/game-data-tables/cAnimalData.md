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

- `rAnimalData::loadData` (`recompilation/src/DD_ONLINE/prog/rAnimalData.cpp`)
- `rTbl2<cAnimalData>::allocData` (`recompilation/src/DD_ONLINE/prog/rAnimalData.cpp`)
- the reconstruction's [derived save](../../glossary.md#derived-save) of `rAnimalData`, which the export leaves out

## Related

- Base: `MtObject`
- The resource class: [`rAnimalData`](../../resource-classes/game-data-tables/rAnimalData.md)

<!-- data-model:generated end -->

## Sample

A file of [`rAnimalData`](../../resource-classes/game-data-tables/rAnimalData.md), the resource class that holds it, as a JSON document of the client's text dump, with the names the client's own tables give its ids and enum values beside them: [`client/02030004-v2/MyRoom/scr/st0211/etc/st0211.aml.json`](/client/02030004-v2/MyRoom/scr/st0211/etc/st0211.aml.json).
