# `cStageMap::cParam`

<!-- data-model:generated begin -->
## At a glance

| | |
| --- | --- |
| Base chain | `cStageMap::cParam : MtObject` |
| Size | 48 bytes (0x30), a class |
| Header | `recompilation/src/DD_ONLINE/prog/rStageMap.h` |
| Held by | `cStageMap::mParamList` |
| Reached from | [`rStageMap`](../../resource-classes/stage-and-map/rStageMap.md) |

## Fields

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x8 | `mAreaNo` | `u32` |  | The part's area number within the stage, 0 to 23. |
| 0xc | `mSize` | `f32` |  | The part's extent, 0 to -28,000 *(inferred: a length along Z, from the values beside `mConnectPos`)*. |
| 0x10 | `mModelName` | `MtString` | 8 | The map model of the part (`pd003_m01`, `rm000_m02`); empty for 19 parts. |
| 0x20 | `mConnectPos` | `MtVector3` | 16 | Where the part joins the previous one: X always 0, Y 0 to -4,500, Z 0 to -87,600 *(inferred: the name and values)*. |

## Values

The reconstruction's own `load` ran over 1 file of the resource classes that hold `cStageMap::cParam`; no value of `cStageMap::cParam` is recorded from them. Generated from the client's files; do not edit by hand.

## Where the code reads it

- `rStageMap::getPartsConnectPos` (`recompilation/src/DD_ONLINE/prog/rStageMap.cpp`)
- `rStageMap::getPartsFileName` (`recompilation/src/DD_ONLINE/prog/rStageMap.cpp`)
- `rStageMap::getPartsSizeZLength` (`recompilation/src/DD_ONLINE/prog/rStageMap.cpp`)
- `rStageMap::loadData` (`recompilation/src/DD_ONLINE/prog/rStageMap.cpp`)
- the reconstruction's [derived save](../../glossary.md#derived-save) of `rStageMap`, which the export leaves out

## Related

- Base: `MtObject`
- The resource class: [`rStageMap`](../../resource-classes/stage-and-map/rStageMap.md)

<!-- data-model:generated end -->

## Sample

A file of [`rStageMap`](../../resource-classes/stage-and-map/rStageMap.md), the resource class that holds it, as a JSON document of the client's text dump, with the names the client's own tables give its ids and enum values beside them: [`client/02030004-v2/ui/gui_cmn/param/stage_map.smp.json`](/client/02030004-v2/ui/gui_cmn/param/stage_map.smp.json).
