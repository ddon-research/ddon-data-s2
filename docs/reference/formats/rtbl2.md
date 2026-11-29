# rTbl2 table

The layout `rTbl2<T>::load` reads ([`DD_ONLINE/prog/rTbl2.h`](/recompilation/src/DD_ONLINE/prog/rTbl2.h), `rTbl2.cpp`): the base of 160 of the game's 291 resource classes. All values are little-endian. What the family is for: [Wrapper formats](../../explanation/resources/wrappers.md#rtbl2-tables).

!!! warning "Partial"
    The layout below is the default `loadCore`. A class that overrides `loadCore` ([vtable slot](../glossary.md#vtable-slot) 21, the 22nd entry of its virtual function table, counted from 0) reads something else after the version, and each record's layout is its class's `loadData`; both are on the per-class pages ([Resource classes](../resource-classes/index.md)). The version check is from the template bodies in `rTbl2.h`; the disk check is the resource [census](../glossary.md#census) and a six-file sample.

## Layout

| Offset | Type | Field | Read by |
| --- | --- | --- | --- |
| 0x0 | `u32` | version | `loadRoot`: the load fails unless it equals the class's `getDataVersion()` |
| 0x4 | `u32` | record count | the default `loadCore`, which then allocates the records |
| 0x8 | records | `count` records of the class's type `T` | `loadData(r, &mpData[i])`, once per record |

The format follows no outside standard and has no compression or cipher of its own: it is the version check, a count and the records, each field written as the class's `loadData` reads it. A table that travels in an archive is compressed and encrypted as an archive entry ([Archive](archive.md#the-algorithms)).

Values are read through `MtDataReader` (a 4,096-byte buffer over the stream); `rTbl2Base::readDataValue` reads a `u32` with `nDDOIO::readData`.

## In memory

`rTbl2Base : cResource` is 0x70 bytes. `rTbl2<T>` adds `mpData` (`T*`) at 0x70 and `mDataNum` at 0x78. `getData(i)` and `getDataNum()` serve them.

## On disk

In all 160 [rTbl2](../glossary.md#rtbl2) classes, `u32` at 0 equals the class's `getDataVersion()` in every sampled file (up to 64 per [extension](../glossary.md#extension); resource census). For a class that keeps the default `loadCore`, or whose override only calls it (`rAIPawnOrder`), `u32` at 4 is the record count:

| Class | Extension | Version at 0x0 | `u32` at 0x4 | File size |
| --- | --- | --- | --- | --- |
| `rAchievement` | `.acv` | 2 | 1,318 | 18,460 |
| `rAIPawnOrder` | `.pao` | 15 | 43 | 2,416 |
| `rAIPawnAutoWordTbl` | `.paw` | 4 | 106 | 8,912 |
| `rAIPawnSkillParamTbl` | `.aps` | 6 | not a count | 24,852 |
| `rAIPawnActNoSwitch` | `.pas` | 5 | not a count | 252 |
| `rAIPawnEmParam` | `.pep` | 15 | not a count | 364 |

The last three override `loadCore` and read their own fields before the default's count. [rAIPawnSkillParamTbl](../resource-classes/ai-and-fsm/rAIPawnSkillParamTbl.md) and [rAIPawnActNoSwitch](../resource-classes/ai-and-fsm/rAIPawnActNoSwitch.md) read one `u32` at 0x4 that the load does not keep, then call the default `loadCore`, so their count is at 0x8. [rAIPawnEmParam](../resource-classes/ai-and-fsm/rAIPawnEmParam.md) reads `mDistance` and `mRangeSize` (`f32`) and `mRootPoint` (`u32`) from 0x4, so its count is at 0x10.

## Saving

`rTbl2` declares no `save`: a table class that declares none of its own inherits `cResource::save`, which returns false.
