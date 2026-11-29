# `cSoundOptData`

<!-- data-model:generated begin -->
## At a glance

| | |
| --- | --- |
| Base chain | `cSoundOptData : MtObject` |
| Size | 40 bytes (0x28), a class |
| Header | `recompilation/src/DD_ONLINE/prog/rSoundOptData.h` |
| Reached from | [`rSoundOptData`](../../resource-classes/sound/rSoundOptData.md) |

## Fields

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x8 | `mCategory` | `u32` |  | The option's category, 0 to 3. *(inferred: the name)* |
| 0xc | `mItem` | `u32` |  | The item in the category, 0 to 5. *(inferred: the name)* |
| 0x10 | `mChannel` | `s32[6]` |  | Up to six channel numbers the item sets, the unused ones -1: for example 80 and 81 for category 3, item 0, or 101, 102, 104, 105 and 106 for category 0, item 2. *(inferred: the name; what a channel number names is not in the evidence)* |

## Enums

### `cSoundOptData::ResStatus`

| Enumerator | Value | Meaning |
| --- | --- | --- |
| `DATA_VERSION` | 1 |  |

## Values

Over every file in which the reconstruction's own `load`, run over the client's files, stored `cSoundOptData` records: 15 records in 1 file. Generated from the client's files; do not edit by hand.

### Field values

| Field | Offset | Values | Distinct | Least | Greatest | Commonest |
| --- | --- | --- | --- | --- | --- | --- |
| `mCategory` | 0x8 | 15 | 4 | `0` | `3` | `1` (6), `3` (5), `0` (2) |
| `mItem` | 0xc | 15 | 6 | `0` | `5` | `0` (4), `1` (3), `2` (3) |

## Where the code reads it

- `allocData` (`shared/rTbl2.cpp`)
- `cSoundOptData::MyDTI::newInstance` (`rSoundOptData/rSoundOptData.cpp`)
- `deleteData` (`shared/rTbl2.cpp`)
- `getData` (`rSoundOptData/rSoundOptData.cpp`)
- `getDataNum` (`rSoundOptData/rSoundOptData.cpp`)
- `load` (`rSoundOptData/rSoundOptData.cpp`)
- `loadCore` (`rSoundOptData/rSoundOptData.cpp`)
- `rSoundOptData::loadData` (`rSoundOptData/rSoundOptData.cpp`)
- `save` (`derived/rSoundOptData.save.cpp`)
- `~rTbl2` (`rSoundOptData/rSoundOptData.cpp`)

## Related

- Base: `MtObject`
- The resource: [`rSoundOptData`](../../resource-classes/sound/rSoundOptData.md)

<!-- data-model:generated end -->
