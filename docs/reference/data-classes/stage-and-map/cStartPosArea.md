# `cStartPosArea`

<!-- data-model:generated begin -->
## At a glance

| | |
| --- | --- |
| Base chain | `cStartPosArea : MtObject` |
| Size | 16 bytes (0x10), a class |
| Header | `recompilation/src/DD_ONLINE/prog/rStartPosArea.h` |
| Reached from | [`rStartPosArea`](../../resource-classes/stage-and-map/rStartPosArea.md) |

## Fields

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x8 | `mStartPosNo` | `u16` |  | A start position number, 0 to 197, each once. |
| 0xa | `mAreaId` | `u16` |  | Its area, 1 to 11: an `rLandInfo` area id, which `field_area_name`'s table names (1 Hidell Plains, 5 Dowe Valley). |

## Values

Over every file in which the reconstruction's own `load`, run over the client's files, stored `cStartPosArea` records: 198 records in 1 file. Generated from the client's files; do not edit by hand.

### Field values

| Field | Offset | Values | Distinct | Least | Greatest | Commonest |
| --- | --- | --- | --- | --- | --- | --- |
| `mStartPosNo` | 0x8 | 198 | 198 | `0` | `197` | `0` (1), `1` (1), `10` (1) |
| `mAreaId` | 0xa | 198 | 11 | `1` (Hidell Plains) | `11` (Eastern Zandora) | `5` (Dowe Valley) (29), `1` (Hidell Plains) (27), `4` (Volden Mines) (21) |

Names from [`names.tsv`](../../names/names.tsv), the game's message files: `ui/gui_cmn/ui/00_message/common/area_list.gmd` (`AREA_NAME_1`, `AREA_NAME_11`, `AREA_NAME_4`, `AREA_NAME_5`).

## Where the code reads it

- `allocData` (`shared/rTbl2.cpp`)
- `cStartPosArea::MyDTI::newInstance` (`rStartPosArea/rStartPosArea.cpp`)
- `deleteData` (`shared/rTbl2.cpp`)
- `getData` (`rStartPosArea/rStartPosArea.cpp`)
- `getDataNum` (`rStartPosArea/rStartPosArea.cpp`)
- `load` (`rStartPosArea/rStartPosArea.cpp`)
- `loadCore` (`rStartPosArea/rStartPosArea.cpp`)
- `rStartPosArea::loadData` (`rStartPosArea/rStartPosArea.cpp`)
- `save` (`derived/rStartPosArea.save.cpp`)
- `~rTbl2` (`rStartPosArea/rStartPosArea.cpp`)

## Related

- Base: `MtObject`
- The resource: [`rStartPosArea`](../../resource-classes/stage-and-map/rStartPosArea.md)

<!-- data-model:generated end -->
