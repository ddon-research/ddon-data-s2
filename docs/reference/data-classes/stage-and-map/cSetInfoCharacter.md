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
