# `cFatAdjust`

<!-- data-model:generated begin -->
## At a glance

| | |
| --- | --- |
| Base chain | `cFatAdjust : MtObject` |
| Size | 48 bytes (0x30), a class |
| Header | `recompilation/src/DD_ONLINE/prog/rFatAdjust.h` |
| Reached from | [`rFatAdjust`](../../resource-classes/game-data-tables/rFatAdjust.md) |

## Fields

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x8 | `mThreshold` | `f32` |  | The body-fat value from which the correction applies: 0.5 in 29 of 33 records, 0 in 4. *(inferred: the field name)* |
| 0x10 | `mRot` | `MtVector3` | 16 | The rotation applied from the threshold. *(inferred: the field name)* |
| 0x20 | `mTrans` | `MtVector3` | 16 | The translation applied from the threshold. *(inferred: the field name)* |

## Values

Over every file in which the reconstruction's own `load`, run over the client's files, stored `cFatAdjust` records: 33 records in 3 files. Generated from the client's files; do not edit by hand.

### Field values

| Field | Offset | Values | Distinct | Least | Greatest | Commonest |
| --- | --- | --- | --- | --- | --- | --- |
| `mThreshold` | 0x8 | 33 | 2 | `0` | `0.5` | `0.5` (29), `0` (4) |

## Where the code reads it

- `rFatAdjust::loadData` (`recompilation/src/DD_ONLINE/prog/rFatAdjust.cpp`)
- `rTbl2<cFatAdjust>::allocData` (`recompilation/src/DD_ONLINE/prog/rFatAdjust.cpp`)
- the reconstruction's [derived save](../../glossary.md#derived-save) of `rFatAdjust`, which the export leaves out

## Related

- Base: `MtObject`
- The resource class: [`rFatAdjust`](../../resource-classes/game-data-tables/rFatAdjust.md)

<!-- data-model:generated end -->

## Sample

A file of [`rFatAdjust`](../../resource-classes/game-data-tables/rFatAdjust.md), the resource class that holds it, as a JSON document of the client's text dump, with the names the client's own tables give its ids and enum values beside them: [`client/02030004-v2/character_edit_common/obj/pl/pl000000/edit/preset/body/custom.fat_adjust.json`](/client/02030004-v2/character_edit_common/obj/pl/pl000000/edit/preset/body/custom.fat_adjust.json).
