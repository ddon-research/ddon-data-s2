# `cEmDmgTimerTbl`

<!-- data-model:generated begin -->
## At a glance

| | |
| --- | --- |
| Base chain | `cEmDmgTimerTbl : MtObject` |
| Size | 16 bytes (0x10), a class |
| Header | `recompilation/src/DD_ONLINE/prog/rEmDmgTimerTbl.h` |
| Reached from | [`rEmDmgTimerTbl`](../../resource-classes/game-data-tables/rEmDmgTimerTbl.md) |

## Fields

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x8 | `mType` | `u32` |  | The kind of damage timer, 1 to 5 *(inferred from the name)*. |
| 0xc | `mTimer` | `f32` |  | Its duration in frames; 60, 150, 300 and 600 most often *(inferred from the name)*. |

## Values

Over every file in which the reconstruction's own `load`, run over the client's files, stored `cEmDmgTimerTbl` records: 868 records in 302 files. Generated from the client's files; do not edit by hand.

### Field values

| Field | Offset | Values | Distinct | Least | Greatest | Commonest |
| --- | --- | --- | --- | --- | --- | --- |
| `mType` | 0x8 | 868 | 5 | `1` | `5` | `1` (299), `2` (298), `3` (154) |
| `mTimer` | 0xc | 868 | 18 | `0` | `750` | `0` (262), `60` (261), `600` (107) |

## Where the code reads it

- `rEmDmgTimerTbl::loadData` (`recompilation/src/DD_ONLINE/prog/rEmDmgTimerTbl.cpp`)
- the reconstruction's [derived save](../../glossary.md#derived-save) of `rEmDmgTimerTbl`, which the export leaves out

## Related

- Base: `MtObject`
- The resource class: [`rEmDmgTimerTbl`](../../resource-classes/game-data-tables/rEmDmgTimerTbl.md)

<!-- data-model:generated end -->

## Sample

A file of [`rEmDmgTimerTbl`](../../resource-classes/game-data-tables/rEmDmgTimerTbl.md), the resource class that holds it, as a JSON document of the client's text dump, with the names the client's own tables give its ids and enum values beside them: [`client/02030004-v2/EM/EM010100/obj/em/em010100/params/em010100.dtt.json`](/client/02030004-v2/EM/EM010100/obj/em/em010100/params/em010100.dtt.json).
