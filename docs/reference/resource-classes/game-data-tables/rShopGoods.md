---
status: reconstructed
---

# rShopGoods

A shop's goods: each record gives a category, an item id, a price and its currency, a sale type, the favour needed, a sale window as start and end dates, the stock and how it is replenished, and an in-game and a real date *(the purpose is [inferred](../../glossary.md#inferred) from the member names and the file names, `goods_general`, `goods_dogma01`)*.

## At a glance

| | |
| --- | --- |
| Extension | `.spg_tbl` |
| Version | `u16` at 0x4 = 259 (`cShopGoods::DATA_VERSION`), after the `rTable` magic `TBL\0` |
| [DTI](../../glossary.md#dti) id | `0x52445468` |
| [Base chain](../../glossary.md#base-chain) | `rShopGoods : rTable : cResource : MtObject` |
| Category | [Game data tables](index.md) |
| Header | [`recompilation/src/DD_ONLINE/prog/rShopGoods.h`](/recompilation/src/DD_ONLINE/prog/rShopGoods.h) |

## Status

| | |
| --- | --- |
| In scope | yes: no whole-root line in the format [census](../../glossary.md#census) |
| Files | 7 loose files; 7 archive entries, each with a loose twin |
| [Load and save](../../glossary.md#load-and-save) code | load: out-of-line; save: out-of-line |
| Load | 7 of 7 files |
| Save | own 7 of 7 [round trips](../../glossary.md#round-trip); derived 0 |
| [Status](../../glossary.md#whole) | whole |

## Inner workings

An `rTable`, not an `rTbl2`: `rShopGoods::load` (0x1ab0f30) wraps the stream in a 4,096-byte `MtDataReader` and calls `loadData(MtDataReader&)` (0x1ab10c0, a [recorded body](../../glossary.md#recorded-body)):

| Offset | Type | Field |
| --- | --- | --- |
| 0x0 | `u32` | magic, compared with `rTable::mMagic` (`TBL\0`) |
| 0x4 | `u16` | version, compared with `cShopGoods::DATA_VERSION` (259) |
| 0x6 | `u16` | unused (`dmy`) |
| 0x8 | `u32` | record count |
| 0xc | records | each `new (16u) cShopGoods`, filled by `loadData(in, pObj)` and added to `rTable::mArray` |

`rShopGoods::loadData(MtDataReader&, cShopGoods*)` (0x6e6b80, a recorded body) reads a record with `nDDOIO::readData` at each field's [DWARF](../../glossary.md#dwarf) width, 35 bytes on disk with no padding (`goods_general.spg_tbl`: 21 records, 747 bytes; `goods_dogma03.spg_tbl`: 1 record, 47 bytes):

| Field | Type | Offset in `cShopGoods` |
| --- | --- | --- |
| `mCategory` | `u8` | 0x8 |
| `mID` | `u32` | 0xc |
| `mPrice` | `u64` | 0x10 |
| `mGoldType` | `u8` | 0x18 |
| `mSaleType` | `u8` | 0x20 |
| `mRequiedFavorite` | `u16` | 0x22 |
| `mStartDate`: `mYear`, `mMonth`, `mDay` | `u16`, `u8`, `u8` | 0x28 |
| `mEndDate`: the same | `u16`, `u8`, `u8` | 0x38 |
| `mStockNum`, `mMaxStockNum`, `mReplenishRate`, `mReplenishType` | `u8` | 0x48 to 0x4b |
| `mInGameDays` | `u16` | 0x4c |
| `mRealDate`: `mYear`, `mMonth`, `mDay` | `u16`, `u8`, `u8` | 0x50 |

The dates are `rDate` members, read field by field. `mGoodsIndex` (`u32`, 0x1c) is not in the file. `mRequiedFavorite` is DWARF's spelling.

`rShopGoods::save` (0x1ab0fa0; approximate, since the body oracle answers unavailable for its loop, while its round trip holds on 7 of 7 files) wraps the stream in an `MtDataWriter` and calls the inlined `saveData(MtDataWriter&)`, which writes the magic, `cShopGoods::DATA_VERSION` as a `u16`, a zero `u16` and the count, then `saveData(out, pData)` (0x6e6e40, a recorded body) per record with the same widths.

## Sample values

`nativePC/rom/sg300000/etc/goods_general.spg_tbl` (747 bytes): 21 records in the extractor's `ShopGoodsList` list, the first 5 shown. Decoded by [ddon-extractor](../../glossary.md#ddon-extractor)'s JSON export: the [harness](../../glossary.md#harness)'s field dump does not cover this file, so the columns are the extractor's names, not the layout's members.

| Field | Record 0 | Record 1 | Record 2 | Record 3 | Record 4 |
| --- | --- | --- | --- | --- | --- |
| `Category` | 0 | 0 | 0 | 0 | 0 |
| `CategoryType` | "CATEGORY_ITEM" | "CATEGORY_ITEM" | "CATEGORY_ITEM" | "CATEGORY_ITEM" | "CATEGORY_ITEM" |
| `EndDate` | {Day: 1, Month: 1, Year: 2000} | {Day: 1, Month: 1, Year: 2000} | {Day: 1, Month: 1, Year: 2000} | {Day: 1, Month: 1, Year: 2000} | {Day: 1, Month: 1, Year: 2000} |
| `GoldType` | 0 | 0 | 0 | 0 | 0 |
| `Id` | 34 | 36 | 55 | 57 | 58 |
| `InGameDays` | 1 | 1 | 1 | 1 | 1 |
| `MaxStockNum` | 50 | 50 | 50 | 50 | 50 |
| `Price` | 0 | 0 | 0 | 0 | 0 |

The first 8 of 17 members.

## Data model

What a shop sells: [`cShopGoods`](../../data-classes/game-data-tables/cShopGoods.md) records of a category (`CATEGORY_ITEM` to `CATEGORY_JOB`), an item, a price and currency, a sale window, and stock with its restock rule. Seven shops' files. See [Shops](../../../explanation/features/shops.md).

<!-- data-model:generated begin -->
The classes `rShopGoods` holds its data in: 3 types with 18 fields; of the types, its own code names 2 directly. Generated from the reconstruction's layout records; the *Meaning* and *Places* cells and the text outside this block are written by hand, the rest is not edited by hand.

```mermaid
--8<-- "diagrams/data-model-rShopGoods.mmd"
```

Green: game classes, the resource class and the classes its data is held in; blue: the MT framework; amber: the other resources a member names. A hollow arrow points from a class to its base; a filled diamond marks a member the class holds by value, a plain arrow a pointer member (the members' names on the arrow); a dashed arrow a kind the class's own code creates.

### The kinds of data

| Kind | Places | Bases | Fields |
| --- | --- | --- | --- |
| [`cShopGoods`](../../data-classes/game-data-tables/cShopGoods.md) | The goods of one shop, 7 files. | `MtObject` | 15 |
| `rShopGoods::MyDTI` | None: the class's run-time type record (MT framework). | `MtDTI` | 0 |

### Fields of `rShopGoods`

No data members.

### Nested types

#### `rShopGoods::MyDTI`

A class of 56 bytes (0x38); bases `MtDTI`.

No data members.

### Types reached

| Type | Fields | Size | Page |
| --- | --- | --- | --- |
| `cShopGoods` | 15 | 96 | [`cShopGoods`](../../data-classes/game-data-tables/cShopGoods.md) |
| `cShopGoods::rDate` | 3 | 16 | [`cShopGoods::rDate`](../../data-classes/game-data-tables/cShopGoods.rDate.md) |

### Readers

- `sItemManager::buyGoodsFunc` (`recompilation/src/DD_ONLINE/prog/sItemManager.cpp`)

<!-- data-model:generated end -->

### Statistics

<!-- data-model:statistics begin -->
From ddon-extractor's JSON, which only corroborates: its own key names, not DWARF's, and its own decoders (no value of these files is recorded from the reconstruction's own `load`): 104 records in 7 files. The values below are the extractor's reading, which the reconstruction does not confirm: where its decoder slips, they are not the class's values. Generated from the client's files; do not edit by hand.

#### Records per file

| Files | Records | Fewest | Median | Most |
| --- | --- | --- | --- | --- |
| 7 | 104 | 1 | 17 | 30 |

#### Records by path

Each run of digits is `#`.

| Path | Files | Records |
| --- | --- | --- |
| `nativePC/rom/sg#/etc/*.spg_tbl` | 7 | 104 |

#### Field values

| Field | Offset | Values | Distinct | Least | Greatest | Commonest |
| --- | --- | --- | --- | --- | --- | --- |
| `Category` |  | 104 | 4 | `0` | `3` | `3` (47), `2` (26), `1` (16) |
| `CategoryType` |  | 104 | 4 |  |  | `"CATEGORY_ELEMENT"` (47), `"CATEGORY_ARMOR"` (26), `"CATEGORY_WEAPON"` (16) |
| `EndDate.Day` |  | 104 | 2 | `0` | `1` | `1` (80), `0` (24) |
| `EndDate.Month` |  | 104 | 2 | `0` | `1` | `1` (80), `0` (24) |
| `EndDate.Year` |  | 104 | 1 | `2000` | `2000` | `2000` (104) |
| `GoldType` |  | 104 | 2 | `0` | `3` | `0` (78), `3` (26) |
| `Id` |  | 104 | 83 | `34` | `1311` | `105` (2), `1055` (2), `1066` (2) |
| `InGameDays` |  | 104 | 3 | `0` | `3` | `1` (46), `0` (41), `3` (17) |
| `MaxStockNum` |  | 104 | 3 | `0` | `99` | `0` (58), `99` (25), `50` (21) |
| `Price` |  | 104 | 7 | `0` | `15` | `0` (78), `5` (8), `10` (7) |
| `RealDate.Day` |  | 104 | 2 | `0` | `1` | `1` (80), `0` (24) |
| `RealDate.Month` |  | 104 | 2 | `0` | `1` | `1` (80), `0` (24) |
| `RealDate.Year` |  | 104 | 1 | `2000` | `2000` | `2000` (104) |
| `ReplenishRate` |  | 104 | 4 | `0` | `5` | `1` (60), `0` (37), `5` (5) |
| `ReplenishType` |  | 104 | 1 | `0` | `0` | `0` (104) |
| `ReplenishTypeName` |  | 104 | 1 |  |  | `"REPLENISH_GAME_DAYS"` (104) |
| `RequiredFavorite` |  | 104 | 1 | `0` | `0` | `0` (104) |
| `SaleType` |  | 104 | 1 | `0` | `0` | `0` (104) |
| `SaleTypeName` |  | 104 | 1 |  |  | `"SALE_NORMAL"` (104) |
| `StartDate.Day` |  | 104 | 2 | `0` | `1` | `1` (80), `0` (24) |
| `StartDate.Month` |  | 104 | 2 | `0` | `1` | `1` (80), `0` (24) |
| `StartDate.Year` |  | 104 | 1 | `2000` | `2000` | `2000` (104) |
| `StockNum` |  | 104 | 4 | `0` | `50` | `0` (58), `1` (22), `50` (21) |

#### Classes the extractor names

| Class | Objects |
| --- | --- |
| `ShopGoods` | 104 |
| `ShopGoodsDate` | 312 |

#### Decoded sample

The hand-written [Sample values](#sample-values) section shows `nativePC/rom/sg300000/etc/goods_general.spg_tbl`.

<!-- data-model:statistics end -->

## References

| Direction | Class | Kind |
| --- | --- | --- |
| loaded or held by | [rArchive](../archive-and-container/rArchive.md) | contains: 7 entries in [ARCC](../../glossary.md#arcc) tables |
| loaded or held by | [rLanguageResIDConverter](../archive-and-container/rLanguageResIDConverter.md) | DTI in files: 7 hits in `lng_jpn.lrc` |

## Sample files

| File | Bytes | Folder |
| --- | --- | --- |
| `nativePC/rom/sg300000/etc/goods_general.spg_tbl` | 747 | `sg300000/etc` |
| `nativePC/rom/sg300000/etc/goods_dogma01.spg_tbl` | 292 | `sg300000/etc` |
| `sg300000.arc:etc\goods_general` | 112 packed, 747 unpacked | rom root |

**See also:** how the game uses this class in [Shops, the bazaar, the gacha and GP](../../../explanation/features/shops.md).

One file as a JSON document of the client's text dump, with the names the client's own tables give its ids and enum values beside them: [`client/02030004-v2/sg300000/etc/goods_general.spg_tbl.json`](/client/02030004-v2/sg300000/etc/goods_general.spg_tbl.json).
