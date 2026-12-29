# `cFurnitureData`

<!-- data-model:generated begin -->
## At a glance

| | |
| --- | --- |
| Base chain | `cFurnitureData : MtObject` |
| Size | 48 bytes (0x30), a class |
| Header | `recompilation/src/DD_ONLINE/prog/rFurnitureData.h` |
| Reached from | [`rFurnitureData`](../../resource-classes/game-data-tables/rFurnitureData.md) |

## Fields

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x8 | `mOmId` | `u32` |  | The object placed (an `Om` id, as [`cOmParam`](cOmParam.md)`::mOmID`), by which `cFurniture::setFurnitureLayout` finds the record; a different object in each of the 114 records of `st0211.fnd`. |
| 0x10 | `mPos` | `MtVector3` | 16 | Where the piece stands in the room stage `st0211`, in world units (`cFurniture::setFurnitureLayout`). |
| 0x20 | `mAngle` | `MtVector3` | 16 | Its rotation, in radians: the second component is 0 in 95 records and ±π/2 in 11, the first 0 in 112. *(inferred: the field name; radians from the ±1.570796 values)* |

## Values

Over every file in which the reconstruction's own `load`, run over the client's files, stored `cFurnitureData` records: 114 records in 1 file. Generated from the client's files; do not edit by hand.

### Field values

| Field | Offset | Values | Distinct | Least | Greatest | Commonest |
| --- | --- | --- | --- | --- | --- | --- |
| `mOmId` | 0x8 | 114 | 114 | `502930` | `525120` | `502930` (1), `502931` (1), `502932` (1) |

## Where the code reads it

- `cFurniture::setFurnitureLayout` (`recompilation/src/DD_ONLINE/prog/cFurniture.cpp`)
- `rFurnitureData::load` (`recompilation/src/DD_ONLINE/prog/rFurnitureData.cpp`)
- `rFurnitureData::loadData` (`recompilation/src/DD_ONLINE/prog/rFurnitureData.cpp`)
- `rFurnitureData::searchOmId` (`recompilation/src/DD_ONLINE/prog/rFurnitureData.cpp`)
- `rTbl2<cFurnitureData>::allocData` (`recompilation/src/DD_ONLINE/prog/rFurnitureData.cpp`)
- the reconstruction's [derived save](../../glossary.md#derived-save) of `rFurnitureData`, which the export leaves out

## Related

- Base: `MtObject`
- The resource class: [`rFurnitureData`](../../resource-classes/game-data-tables/rFurnitureData.md)

<!-- data-model:generated end -->

**See also:** how the game uses this class in [My Room](../../../explanation/features/my-room.md).

## Sample

A file of [`rFurnitureData`](../../resource-classes/game-data-tables/rFurnitureData.md), the resource class that holds it, as a JSON document of the client's text dump, with the names the client's own tables give its ids and enum values beside them: [`client/02030004-v2/MyRoom/scr/st0211/etc/st0211.fnd.json`](/client/02030004-v2/MyRoom/scr/st0211/etc/st0211.fnd.json).
