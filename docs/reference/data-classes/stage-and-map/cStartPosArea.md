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

The names come from the game's message files (`area_list.gmd`), joined to the ids as the [name index](../../names/index.md) describes.

## Where the code reads it

- `rStartPosArea::loadData` (`recompilation/src/DD_ONLINE/prog/rStartPosArea.cpp`)
- `sGUIExt::setLoadingAreaNo` (`recompilation/src/DD_ONLINE/prog/sGUIExt.cpp`)
- the reconstruction's [derived save](../../glossary.md#derived-save) of `rStartPosArea`, which the export leaves out

## Related

- Base: `MtObject`
- The resource class: [`rStartPosArea`](../../resource-classes/stage-and-map/rStartPosArea.md)

<!-- data-model:generated end -->

## Sample

A file of [`rStartPosArea`](../../resource-classes/stage-and-map/rStartPosArea.md), the resource class that holds it, as a JSON document of the client's text dump, with the names the client's own tables give its ids and enum values beside them: [`client/02030004-v2/ui/gui_cmn/scr/st0100/etc/st0100.sta.json`](/client/02030004-v2/ui/gui_cmn/scr/st0100/etc/st0100.sta.json).
