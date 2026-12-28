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

## Values

Over every file in which the reconstruction's own `load`, run over the client's files, stored `cNpcConstItem` records: 26 records in 1 file. Generated from the client's files; do not edit by hand.

### Field values

| Field | Offset | Values | Distinct | Least | Greatest | Commonest |
| --- | --- | --- | --- | --- | --- | --- |
| `mMTag` | 0x8 | 26 | 20 | `0` | `1089` | `1089` (3), `615` (3), `618` (3) |
| `mOffset` | 0xc | 26 | 12 | `0` | `11` | `1` (13), `2` (3), `0` (1) |

## Where the code reads it

- `rNpcConstItem::loadData` (`recompilation/src/DD_ONLINE/prog/rNpcConstItem.cpp`)
- `sEventManager::setTagIdHaveOM` (`recompilation/src/DD_ONLINE/prog/sEventManager.cpp`)
- `sNpcManager::getNpcConstItem` (`recompilation/src/DD_ONLINE/prog/sNpcManager.cpp`)
- the reconstruction's [derived save](../../glossary.md#derived-save) of `rNpcConstItem`, which the export leaves out
- `uWeapon::createWeaponModel` (`recompilation/src/DD_ONLINE/prog/uWeapon.cpp`)
- `uWeapon::getNpcItemArcTag` (`recompilation/src/DD_ONLINE/prog/uWeapon.cpp`)

## Related

- Base: `MtObject`
- The resource class: [`rNpcConstItem`](../../resource-classes/game-data-tables/rNpcConstItem.md)

<!-- data-model:generated end -->

## Sample

A file of [`rNpcConstItem`](../../resource-classes/game-data-tables/rNpcConstItem.md), the resource class that holds it, as a JSON document of the client's text dump, with the names the client's own tables give its ids and enum values beside them: [`client/02030004-v2/npc/npc_common/etc/npc/npcConstItem.nci.json`](/client/02030004-v2/npc/npc_common/etc/npc/npcConstItem.nci.json).
