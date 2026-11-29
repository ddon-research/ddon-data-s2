# `cpEquip::stItemData`

<!-- data-model:generated begin -->
## At a glance

| | |
| --- | --- |
| Base chain | `cpEquip::stItemData` |
| Size | 8 bytes (0x8), a struct |
| Header | `recompilation/src/DD_ONLINE/prog/cpEquip.h` |
| Held by | `cpEquip::stRequestArc::mLoadingItem`, `cpEquip::stRequestArc::mNextItem`, `cpEquip::stRequestArc::mNowItem` |
| Reached from | [`rEquipPartsInfo`](../../resource-classes/game-data-other/rEquipPartsInfo.md), [`rPlPartsInfo`](../../resource-classes/game-data-other/rPlPartsInfo.md) |

## Fields

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x0 | `mId` | `u32` |  | The item id. *(inferred: the name)* |
| 0x4 | `mColor` | `s32` |  | The item's colour. *(inferred: the name)* |

## Values

No `cpEquip::stItemData` record is stored by the reconstruction's own `load`, run over the client's files. Generated from the client's files; do not edit by hand.

## Where the code reads it

No function outside these classes' own methods names them.

## Related

- The resource: [`rEquipPartsInfo`](../../resource-classes/game-data-other/rEquipPartsInfo.md)
- The resource: [`rPlPartsInfo`](../../resource-classes/game-data-other/rPlPartsInfo.md)

<!-- data-model:generated end -->
