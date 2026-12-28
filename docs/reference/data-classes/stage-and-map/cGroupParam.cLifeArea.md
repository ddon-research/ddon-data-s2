# `cGroupParam::cLifeArea`

<!-- data-model:generated begin -->
## At a glance

| | |
| --- | --- |
| Base chain | `cGroupParam::cLifeArea : MtObject` |
| Size | 40 bytes (0x28), a class |
| Header | `recompilation/src/DD_ONLINE/prog/rLayoutGroupParam.h` |
| Held by | `cGroupParam::mLifeAreaArray`, `nLayoutGroupParam::NativeAllocInfo::pLifeAreaArray` |
| Reached from | [`rLayoutGroupParamList`](../../resource-classes/stage-and-map/rLayoutGroupParamList.md) |

## Fields

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x8 | `mShapeList` | `MtTypedArray<AreaHitShape>` | 32 | The life area's shapes: a `u32` count, then that many `AreaHitShape` records (`cLifeArea::load`). |

## Values

The reconstruction's own `load` ran over 2,054 files of the resource classes that hold `cGroupParam::cLifeArea`; no value of `cGroupParam::cLifeArea` is recorded from them. Generated from the client's files; do not edit by hand.

## Where the code reads it

- `rLayoutGroupParamList::load` (`recompilation/src/DD_ONLINE/prog/rLayoutGroupParam.cpp`)
- `sSetManager::isEnemyLifeAreaInside` (`recompilation/src/DD_ONLINE/prog/sSetManager.cpp`)
- the reconstruction's [derived save](../../glossary.md#derived-save) of `rLayoutGroupParamList`, which the export leaves out

## Related

- Base: `MtObject`
- The resource class: [`rLayoutGroupParamList`](../../resource-classes/stage-and-map/rLayoutGroupParamList.md)

<!-- data-model:generated end -->

## Sample

A file of [`rLayoutGroupParamList`](../../resource-classes/stage-and-map/rLayoutGroupParamList.md), the resource class that holds it, as a JSON document of the client's text dump, with the names the client's own tables give its ids and enum values beside them: [`client/02030004-v2/stage/st0100/st0100/scr/st0100/etc/st0100_e.gpl.json`](/client/02030004-v2/stage/st0100/st0100/scr/st0100/etc/st0100_e.gpl.json).
