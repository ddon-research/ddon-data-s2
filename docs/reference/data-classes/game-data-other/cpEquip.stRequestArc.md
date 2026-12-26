# `cpEquip::stRequestArc`

<!-- data-model:generated begin -->
## At a glance

| | |
| --- | --- |
| Base chain | `cpEquip::stRequestArc` |
| Size | 40 bytes (0x28), a struct |
| Header | `recompilation/src/DD_ONLINE/prog/cpEquip.h` |
| Held by | `cpEquip::mReqestArc` |
| Reached from | [`rDDOModelMontage`](../../resource-classes/model-and-mesh/rDDOModelMontage.md), [`rEquipPartsInfo`](../../resource-classes/game-data-other/rEquipPartsInfo.md), [`rPlPartsInfo`](../../resource-classes/game-data-other/rPlPartsInfo.md) |

## Fields

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x0 | `mTicket` | `TICKET` | 48 | The archive loader's ticket. *(inferred: the name)* |
| 0x8 | `mNowItem` | `cpEquip::stItemData` | 8 | The item shown now. *(inferred: the name)* |
| 0x10 | `mLoadingItem` | `cpEquip::stItemData` | 8 | The item whose archive is loading. *(inferred: the name)* |
| 0x18 | `mNextItem` | `cpEquip::stItemData` | 8 | The item to load next. *(inferred: the name)* |
| 0x20 | `mIsLoading` | `bool` |  | A load is running. *(inferred: the name)* |
| 0x21 | `mIsOff` | `bool` |  | The slot is turned off. *(inferred: the name)* |

## Values

The reconstruction's own `load` ran over 2,041 files of the resource classes that hold `cpEquip::stRequestArc`; no value of `cpEquip::stRequestArc` is recorded from them. Generated from the client's files; do not edit by hand.

## Where the code reads it

No function outside the class's own methods names it.

## Related

- The resource classes: [`rDDOModelMontage`](../../resource-classes/model-and-mesh/rDDOModelMontage.md), [`rEquipPartsInfo`](../../resource-classes/game-data-other/rEquipPartsInfo.md), [`rPlPartsInfo`](../../resource-classes/game-data-other/rPlPartsInfo.md)

<!-- data-model:generated end -->

## Sample

A file of [`rEquipPartsInfo`](../../resource-classes/game-data-other/rEquipPartsInfo.md), the resource class that holds it, as a JSON document of the client's text dump, with the names the client's own tables give its ids and enum values beside them: [`client/02030004-v2/character_edit_common/obj/pl/pl000000/param/etc/equip_parts.epi.json`](/client/02030004-v2/character_edit_common/obj/pl/pl000000/param/etc/equip_parts.epi.json).
