# `cpEquip::stRequestArc`

<!-- data-model:generated begin -->
## At a glance

| | |
| --- | --- |
| Base chain | `cpEquip::stRequestArc` |
| Size | 40 bytes (0x28), a struct |
| Header | `recompilation/src/DD_ONLINE/prog/cpEquip.h` |
| Held by | `cpEquip::mReqestArc` |
| Reached from | [`rEquipPartsInfo`](../../resource-classes/game-data-other/rEquipPartsInfo.md), [`rPlPartsInfo`](../../resource-classes/game-data-other/rPlPartsInfo.md) |

## Fields

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x0 | `mTicket` | `TICKET` | 48 |  |
| 0x8 | `mNowItem` | `cpEquip::stItemData` | 8 |  |
| 0x10 | `mLoadingItem` | `cpEquip::stItemData` | 8 |  |
| 0x18 | `mNextItem` | `cpEquip::stItemData` | 8 |  |
| 0x20 | `mIsLoading` | `bool` |  |  |
| 0x21 | `mIsOff` | `bool` |  |  |

## Where the code reads it

No function outside these classes' own methods names them.

## Related

- The resource: [`rEquipPartsInfo`](../../resource-classes/game-data-other/rEquipPartsInfo.md)
- The resource: [`rPlPartsInfo`](../../resource-classes/game-data-other/rPlPartsInfo.md)

<!-- data-model:generated end -->
