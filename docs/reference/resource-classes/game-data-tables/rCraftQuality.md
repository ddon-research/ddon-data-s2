---
status: reconstructed
---

# rCraftQuality

Crafting quality bonuses: per item, a bonus, a rank limit and a level *(inferred from the member names)*.

## At a glance

| | |
| --- | --- |
| Extension | `.cqr` |
| Version | `u32` at 0x0 = 1 (`getDataVersion()`, `cCraftQualityData::DATA_VERSION`) |
| DTI id | `0x5cb51b78` |
| Base chain | `rCraftQuality : rTbl2<cCraftQualityData> : rTbl2Base : cResource : MtObject` |
| Category | [Game data tables](index.md) |
| Header | `recompilation/src/DD_ONLINE/prog/rCraftQuality.h` |

## Status

| | |
| --- | --- |
| In scope | yes: no whole-root line in the format census |
| Files | 1 loose file; 1 archive entry with a loose twin |
| Load and save code | load: out-of-line; save: absent |
| Load | 1 of 1 file (all-roots run t649) |
| Save | own 0; derived 1 of 1 round trip |
| Status | whole |

## Inner workings

The [rTbl2 layout](../../formats/rtbl2.md): `rTbl2<cCraftQualityData>::load` (0x1a81b60), the default `loadCore` (0x1a81c70), then `rCraftQuality::loadData` (0x659a80) per record, 11 bytes on disk (the sample: 6 records, 74 bytes):

| Field | Type | Offset in `cCraftQualityData` |
| --- | --- | --- |
| `mItemNo` | `u32` | 0x8 |
| `mBonus` | `u32` | 0xc |
| `mRankLimit` | `u16` | 0x10 |
| `mLv` | `u8` | 0x12 |

No `save` of its own; the reconstruction's derived save inverts `loadData`.

## Sample values

`nativePC/rom/game_common/craft/craft_quality.cqr` (74 bytes): 6 records of `cCraftQualityData` (24 bytes), the first 5 shown. Decoded by the reconstruction's load (the harness's field dump, t663).

| `mItemNo` | `mBonus` | `mRankLimit` | `mLv` |
| --- | --- | --- | --- |
| 8035 | 0 | 255 | 1 |
| 8036 | 0 | 255 | 2 |
| 8052 | 0 | 255 | 2 |
| 8067 | 0 | 255 | 1 |
| 8068 | 0 | 255 | 2 |

ddon-extractor's JSON agrees on all 24 values compared.

## References

| Direction | Class | Kind |
| --- | --- | --- |
| loaded or held by | [rArchive](../archive-and-container/rArchive.md) | contains: 1 entry in ARCC tables |

## Algorithms

The rTbl2 family row ([rTbl2](../../formats/rtbl2.md)); the same on PC and PS4.

## Sample files

| File | Bytes | Folder |
| --- | --- | --- |
| `nativePC/rom/game_common/craft/craft_quality.cqr` | 74 | `game_common/craft` |
| `game_common.arc:craft\craft_quality` | 40 packed, 74 unpacked | rom root |
