# `cQuestSet`

<!-- data-model:generated begin -->
## At a glance

| | |
| --- | --- |
| Base chain | `cQuestSet : MtObject` |
| Size | 64 bytes (0x40), a class |
| Header | `recompilation/src/DD_ONLINE/prog/rQuestList.h` |
| Held by | `cQuestGroup::mQusetSet` |
| Reached from | [`rQuestList`](../../resource-classes/game-data-other/rQuestList.md) |

## Fields

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x8 | `mpUnit` | `cUnit*` |  | The unit created for the entry at run time. *(inferred: the name)* |
| 0x10 | `mpSetInfo` | `cSetInfo*` |  | The placement: a `cSetInfo` of any kind, as a layout's (the sample: an NPC, id 5, Leo, with its FSM `quest\00000001\npc\n0005`) *(names: ddon-extractor)*. |
| 0x18 | `mSetID` | `s32` |  | The entry's id in the group. *(inferred: the name)* |
| 0x1c | `mKind` | `u32` |  | The kind of set-info (5 for an NPC in the sample). *(values)* |
| 0x20 | `mUnitNo` | `u32` |  | The entry's unit number. *(inferred: the name)* |
| 0x24 | `mOmID` | `u32` |  | The object id, for an object. *(inferred: the name)* |
| 0x28 | `mComment` | `MtString` | 8 | A designer's comment ("Npc"). *(values)* |
| 0x30 | `mQuestId` | `u32` |  | The quest the entry belongs to. *(inferred: the name)* |
| 0x34 | `mLayoutId` | `nLayout::stLayoutID` | 4 | The layout id the unit is placed under. *(inferred: the name)* |
| 0x38 | `mIsDisp` | `bool` |  | Shown. *(inferred: the name)* |

## Values

The reconstruction's own `load` ran over 479 files of the resource classes that hold `cQuestSet`; no value of `cQuestSet` is recorded from them. Generated from the client's files; do not edit by hand.

## Where the code reads it

- `cQuestUnitGroup::createNpc` (`recompilation/src/DD_ONLINE/prog/cQuestUnitManager.cpp`)
- `cQuestUnitGroup::createOm` (`recompilation/src/DD_ONLINE/prog/cQuestUnitManager.cpp`)
- `cQuestUnitGroup::move` (`recompilation/src/DD_ONLINE/prog/cQuestUnitManager.cpp`)
- `cQuestUnitGroup::updateNpc` (`recompilation/src/DD_ONLINE/prog/cQuestUnitManager.cpp`)
- `cQuestUnitGroup::updateOm` (`recompilation/src/DD_ONLINE/prog/cQuestUnitManager.cpp`)

## Related

- Base: `MtObject`
- The resource class: [`rQuestList`](../../resource-classes/game-data-other/rQuestList.md)

<!-- data-model:generated end -->

**See also:** how the game uses this class in [Quests](../../../explanation/features/quests.md).

## Sample

A file of [`rQuestList`](../../resource-classes/game-data-other/rQuestList.md), the resource class that holds it, as a JSON document of the client's text dump, with the names the client's own tables give its ids and enum values beside them: [`client/02030004-v2/quest/q00000001/quest/00000001/q00000001_st0101.qst.json`](/client/02030004-v2/quest/q00000001/quest/00000001/q00000001_st0101.qst.json).
