---
status: reconstructed
---

# rCraftCapPass

The crafting level caps: per recipe, the level it starts at, its cap, the game version and round that raised it, and a type *(inferred from the member names)*. The same file ships with the crafting data and with two UI archives.

## At a glance

| | |
| --- | --- |
| Extension | `.ccp` |
| Version | `u32` at 0x0 = 2 (`getDataVersion()`, `cCraftCapPassData::DATA_VERSION`) |
| DTI id | `0x72490158` |
| Base chain | `rCraftCapPass : rTbl2<cCraftCapPassData> : rTbl2Base : cResource : MtObject` |
| Category | [Game data tables](index.md) |
| Header | `recompilation/src/DD_ONLINE/prog/rCraftCapPass.h` |

## Status

| | |
| --- | --- |
| In scope | yes: no whole-root line in the format census |
| Files | 3 loose files; 3 archive entries, each with a loose twin |
| Load and save code | load: out-of-line; save: absent |
| Load | 3 of 3 files (all-roots run t649) |
| Save | own 0; derived 3 of 3 round trips |
| Status | whole |

## Inner workings

The [rTbl2 layout](../../formats/rtbl2.md): `rTbl2<cCraftCapPassData>::load` (0x1a811d0), the default `loadCore` (0x1a812e0), then `rCraftCapPass::loadData` (0x659040) per record, 12 bytes on disk (the samples: 8 records, 104 bytes):

| Field | Type | Offset in `cCraftCapPassData` |
| --- | --- | --- |
| `mRecipeId` | `u32` | 0x8 |
| `mStartLv` | `u16` | 0xc |
| `mLvCap` | `u16` | 0xe |
| `mVer` | `u16` | 0x10 |
| `mRound` | `u8` | 0x12 |
| `mType` | `u8` | 0x13 |

No `save` of its own; the reconstruction's derived save inverts `loadData`.

## Sample values

`nativePC/rom/craft_common/craft/craf_cap.ccp` (104 bytes): 8 records of `cCraftCapPassData` (24 bytes), the first 5 shown. Decoded by the reconstruction's load (the harness's field dump, t663).

| `mRecipeId` | `mStartLv` | `mLvCap` | `mVer` | `mRound` | `mType` |
| --- | --- | --- | --- | --- | --- |
| 1406 | 8 | 16 | 100 | 1 | 1 |
| 1488 | 16 | 21 | 110 | 2 | 1 |
| 1490 | 21 | 26 | 120 | 3 | 1 |
| 1523 | 26 | 31 | 130 | 4 | 1 |
| 1841 | 31 | 36 | 200 | 5 | 1 |

ddon-extractor's JSON agrees on all 48 values compared.

## References

| Direction | Class | Kind |
| --- | --- | --- |
| loaded or held by | [rArchive](../archive-and-container/rArchive.md) | contains: 3 entries in ARCC tables |

## Algorithms

The rTbl2 family row ([rTbl2](../../formats/rtbl2.md)); the same on PC and PS4.

## Sample files

| File | Bytes | Folder |
| --- | --- | --- |
| `nativePC/rom/craft_common/craft/craf_cap.ccp` | 104 | `craft_common/craft` |
| `nativePC/rom/ui/uGUICharacter/craft/craf_cap.ccp` | 104 | `ui/uGUICharacter/craft` |
| `ui/uGUICharacter.arc:craft\craf_cap` | 96 packed, 104 unpacked | `ui` |
