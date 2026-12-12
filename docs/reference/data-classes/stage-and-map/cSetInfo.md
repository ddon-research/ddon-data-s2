# cSetInfo

The abstract root of every set-info: what one record of a layout places in the world. It holds no data of its own; it declares the virtual `load` and `save` (pure), `applyInfo`, which hands the record's values to the unit it set up, and `copy`.

## At a glance

| | |
| --- | --- |
| [Base chain](../../glossary.md#base-chain) | `cSetInfo : MtObject` |
| Size | 8 bytes (0x8), the size its [DTI](../../glossary.md#dti) records |
| Header | [`recompilation/src/DD_ONLINE/prog/cSetInfo.h`](/recompilation/src/DD_ONLINE/prog/cSetInfo.h) |
| Held by | [rLayout](../../resource-classes/stage-and-map/rLayout.md), each record's `rLayout::SetInfo::mpInfo`; [rQuestList](../../resource-classes/game-data-other/rQuestList.md), `cQuestSet::mpSetInfo` (a `cSetInfo*` of any kind) |

## In the file

Nothing of its own: the record's bytes are its kind's reads.

## Related

- Derived: [cSetInfoCoord](cSetInfoCoord.md)
- The resource: [rLayout](../../resource-classes/stage-and-map/rLayout.md), and its [data model](../../resource-classes/stage-and-map/rLayout.md#data-model)
- How a [stage](../../glossary.md#stage) uses it: [Stage layouts](../../../explanation/resources/stage-layouts.md)
- All layout classes: [Layout data classes](layout.md)

## Sample

One [rLayout](../../resource-classes/stage-and-map/rLayout.md) file as a JSON document of the client's text dump, a stage layout file whose records include `cSetInfoOm`, which derives from it; each record's `info` names its kind (`Om`): [`client/02030004-v2/stage/st0435/lot/st0435_00m00n/scr/st0435/etc/st0435_00m00n_p01.lot.json`](/client/02030004-v2/stage/st0435/lot/st0435_00m00n/scr/st0435/etc/st0435_00m00n_p01.lot.json).
