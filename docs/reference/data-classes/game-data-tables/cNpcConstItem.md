# `cNpcConstItem`

<!-- data-model:generated begin -->
## At a glance

| | |
| --- | --- |
| Base chain | `cNpcConstItem : MtObject` |
| Size | 16 bytes (0x10), a class |
| Header | `recompilation/src/DD_ONLINE/prog/rNpcConstItem.h` |
| Reached from | [`rNpcConstItem`](../../resource-classes/game-data-tables/rNpcConstItem.md) |

## Fields

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x8 | `mMTag` | `u32` |  | A weapon's model tag, the space of [`cWeaponResTable`](../shared/cWeaponResTable.md)`::mMTag` (594 to 1089 within its 0 to 1394). *(inferred: the shared name and range)* |
| 0xc | `mOffset` | `u32` |  | 0 to 11; 1 in 13 of 26. *(inferred: the field name; what it offsets is not traced)* |

## Enums

### `cNpcConstItem::ResStatus`

| Enumerator | Value | Meaning |
| --- | --- | --- |
| `DATA_VERSION` | 2 | The format version the load expects; the file carries it first. *(the enumerator; the r* page's At a glance)* |

## Where the code reads it

- `allocData` (`shared/rTbl2.cpp`)
- `cNpcConstItem::MyDTI::newInstance` (`rNpcConstItem/rNpcConstItem.cpp`)
- `deleteData` (`shared/rTbl2.cpp`)
- `getData` (`rNpcConstItem/rNpcConstItem.cpp`)
- `getDataNum` (`rNpcConstItem/rNpcConstItem.cpp`)
- `load` (`rNpcConstItem/rNpcConstItem.cpp`)
- `loadCore` (`rNpcConstItem/rNpcConstItem.cpp`)
- `rNpcConstItem::loadData` (`rNpcConstItem/rNpcConstItem.cpp`)
- `sNpcManager::getNpcConstItem` (`rLayout/sNpcManager.cpp`)
- `save` (`derived/rNpcConstItem.save.cpp`)
- `uWeapon::createWeaponModel` (`shared/uWeapon.cpp`)
- `uWeapon::getNpcItemArcTag` (`shared/uWeapon.cpp`)
- `~rTbl2` (`rNpcConstItem/rNpcConstItem.cpp`)

## Related

- Base: `MtObject`
- The resource: [`rNpcConstItem`](../../resource-classes/game-data-tables/rNpcConstItem.md)

<!-- data-model:generated end -->
