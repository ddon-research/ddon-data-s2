---
status: reconstructed
---

# rShopGoods

A shop's goods: each record gives a category, an item id, a price and its currency, a sale type, the favour needed, a sale window as start and end dates, the stock and how it is replenished, and an in-game and a real date *(the purpose is inferred from the member names and the file names, `goods_general`, `goods_dogma01`)*.

## At a glance

| | |
| --- | --- |
| Extension | `.spg_tbl` |
| Version | `u16` at 0x4 = 259 (`cShopGoods::DATA_VERSION`), after the `rTable` magic `TBL\0` |
| DTI id | `0x52445468` |
| Base chain | `rShopGoods : rTable : cResource : MtObject` |
| Category | [Game data tables](index.md) |
| Header | `recompilation/src/DD_ONLINE/prog/rShopGoods.h` |

## Status

| | |
| --- | --- |
| In scope | yes: no whole-root line in the format census |
| Files | 7 loose files; 7 archive entries, each with a loose twin |
| Load and save code | load: out-of-line; save: out-of-line |
| Load | 7 of 7 files (all-roots run t649; golden t661 the same) |
| Save | own 7 of 7 round trips; derived 0 |
| Status | whole |

## Inner workings

An `rTable`, not an `rTbl2`: `rShopGoods::load` (0x1ab0f30) wraps the stream in a 4,096-byte `MtDataReader` and calls `loadData(MtDataReader&)` (0x1ab10c0, a recorded body):

| Offset | Type | Field |
| --- | --- | --- |
| 0x0 | `u32` | magic, compared with `rTable::mMagic` (`TBL\0`) |
| 0x4 | `u16` | version, compared with `cShopGoods::DATA_VERSION` (259) |
| 0x6 | `u16` | unused (`dmy`) |
| 0x8 | `u32` | record count |
| 0xc | records | each `new (16u) cShopGoods`, filled by `loadData(in, pObj)` and added to `rTable::mArray` |

`rShopGoods::loadData(MtDataReader&, cShopGoods*)` (0x6e6b80, a recorded body) reads a record with `nDDOIO::readData` at each field's DWARF width, 35 bytes on disk with no padding (`goods_general.spg_tbl`: 21 records, 747 bytes; `goods_dogma03.spg_tbl`: 1 record, 47 bytes):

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

`nativePC/rom/sg300000/etc/goods_general.spg_tbl` (747 bytes): 21 records in the extractor's `ShopGoodsList` list, the first 5 shown. Decoded by ddon-extractor's JSON export: the harness's field dump does not cover this file, so the columns are the extractor's names, not the layout's members.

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

## References

| Direction | Class | Kind |
| --- | --- | --- |
| loaded or held by | [rArchive](../archive-and-container/rArchive.md) | contains: 7 entries in ARCC tables |
| loaded or held by | [rLanguageResIDConverter](../archive-and-container/rLanguageResIDConverter.md) | DTI in files: 7 hits in `lng_jpn.lrc` |

## Sample files

| File | Bytes | Folder |
| --- | --- | --- |
| `nativePC/rom/sg300000/etc/goods_general.spg_tbl` | 747 | `sg300000/etc` |
| `nativePC/rom/sg300000/etc/goods_dogma01.spg_tbl` | 292 | `sg300000/etc` |
| `sg300000.arc:etc\goods_general` | 112 packed, 747 unpacked | rom root |
