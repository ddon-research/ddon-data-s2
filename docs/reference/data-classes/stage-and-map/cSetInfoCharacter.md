# cSetInfoCharacter

The layer between the placement and the two character kinds, enemies and NPCs. It adds no fields: its `load` is `cSetInfoCoord::load`.

## At a glance

| | |
| --- | --- |
| [Base chain](../../glossary.md#base-chain) | `cSetInfoCharacter : cSetInfoCoord : cSetInfo : MtObject` |
| Size | 72 bytes (0x48), the size its [DTI](../../glossary.md#dti) records |
| Header | [`recompilation/src/DD_ONLINE/prog/cSetInfoCharacter.h`](/recompilation/src/DD_ONLINE/prog/cSetInfoCharacter.h) |
| Held by | [rLayout](../../resource-classes/stage-and-map/rLayout.md), each record's `rLayout::SetInfo::mpInfo`; [rQuestList](../../resource-classes/game-data-other/rQuestList.md), `cQuestSet::mpSetInfo` (a `cSetInfo*` of any kind) |

## In the file

Nothing of its own: `cSetInfoCharacter::load` is `cSetInfoCoord::load`.

## Related

- Base: [cSetInfoCoord](cSetInfoCoord.md)
- Derived: [cSetInfoEnemy](cSetInfoEnemy.md), [cSetInfoNpc](cSetInfoNpc.md)
- The resource: [rLayout](../../resource-classes/stage-and-map/rLayout.md), and its [data model](../../resource-classes/stage-and-map/rLayout.md#data-model)
- How a [stage](../../glossary.md#stage) uses it: [Stage layouts](../../../explanation/resources/stage-layouts.md)
- All layout classes: [Layout data classes](layout.md)

## Sample

One [rLayout](../../resource-classes/stage-and-map/rLayout.md) file as a JSON document of the client's text dump, a stage layout file whose records include `cSetInfoNpc`, which derives from it; each record's `info` names its kind (`Npc`): [`client/02030004-v2/stage/st0100/lot/st0100_50m30n/scr/st0100/etc/st0100_50m30n_n107.lot.json`](/client/02030004-v2/stage/st0100/lot/st0100_50m30n/scr/st0100/etc/st0100_50m30n_n107.lot.json).
