# `cCraftQualityData`

<!-- data-model:generated begin -->
## At a glance

| | |
| --- | --- |
| Base chain | `cCraftQualityData : MtObject` |
| Size | 24 bytes (0x18), a class |
| Header | `recompilation/src/DD_ONLINE/prog/rCraftQuality.h` |
| Reached from | [`rCraftQuality`](../../resource-classes/game-data-tables/rCraftQuality.md) |

## Fields

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x8 | `mItemNo` | `u32` |  | The upgrade item, an id of `itemlist.ipa`: 8035 "Attack Upgrade Rock", 8036 "Quality Attack Upgrade Rock", 8052 "White Dragon Attack Upgrade Rock", 8067, 8068 and 8084 the defence ones. `cCraftPlusItem::getQualityResource(itemID)` finds the row by it. |
| 0xc | `mBonus` | `u32` |  | The bonus the item adds; 0 in every row *(inferred from the name)*. |
| 0x10 | `mRankLimit` | `u16` |  | The highest rank it applies to (`sCraftManager::createPlusItemListSub`); 255 (no limit) in every row. |
| 0x12 | `mLv` | `u8` |  | The item's quality level, 1 or 2 (the "Quality" and White Dragon rocks are 2) *(inferred: the names beside the values)*. |

## Enums

### `cCraftQualityData::ResStatus`

| Enumerator | Value | Meaning |
| --- | --- | --- |
| `DATA_VERSION` | 1 | The file version: `load` fails unless the `u32` at offset 0 equals it (`getDataVersion()`, [rTbl2](../../formats/rtbl2.md)). |

## Values

Over every file in which the reconstruction's own `load`, run over the client's files, stored `cCraftQualityData` records: 6 records in 1 file. Generated from the client's files; do not edit by hand.

### Field values

| Field | Offset | Values | Distinct | Least | Greatest | Commonest |
| --- | --- | --- | --- | --- | --- | --- |
| `mItemNo` | 0x8 | 6 | 6 | `8035` | `8084` | `8035` (1), `8036` (1), `8052` (1) |
| `mBonus` | 0xc | 6 | 1 | `0` | `0` | `0` (6) |
| `mRankLimit` | 0x10 | 6 | 1 | `255` | `255` | `255` (6) |
| `mLv` | 0x12 | 6 | 2 | `1` | `2` | `2` (4), `1` (2) |

## Where the code reads it

- `cCraftPlusItem::getQualityResource` (`recompilation/src/DD_ONLINE/prog/cCraftPlusItem.cpp`)
- `rCraftQuality::loadData` (`recompilation/src/DD_ONLINE/prog/rCraftQuality.cpp`)
- `sCraftManager::createPlusItemListSub` (`recompilation/src/DD_ONLINE/prog/sCraftManager.cpp`)
- the reconstruction's [derived save](../../glossary.md#derived-save) of `rCraftQuality`, which the export leaves out

## Related

- Base: `MtObject`
- The resource class: [`rCraftQuality`](../../resource-classes/game-data-tables/rCraftQuality.md)

<!-- data-model:generated end -->

## Sample

A file of [`rCraftQuality`](../../resource-classes/game-data-tables/rCraftQuality.md), the resource class that holds it, as a JSON document of the client's text dump, with the names the client's own tables give its ids and enum values beside them: [`client/02030004-v2/game_common/craft/craft_quality.cqr.json`](/client/02030004-v2/game_common/craft/craft_quality.cqr.json).
