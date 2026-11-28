---
status: reconstructed
---

# rShrinkBlowValue

The motion of a character knocked back: per damage type and level, a horizontal speed and acceleration and a vertical speed and gravity *(the purpose is inferred from the member and class names; the class sits in the damage calculation's header, `rCalcDamage.h`)*.

## At a glance

| | |
| --- | --- |
| Extension | `.sbv` |
| Version | `u32` at 0x0 = 2 (`getDataVersion()`, `cShrinkBlowValue::DATA_VERSION`) |
| DTI id | `0x2979ff46` |
| Base chain | `rShrinkBlowValue : rTbl2<cShrinkBlowValue> : rTbl2Base : cResource : MtObject` |
| Category | [Game data tables](index.md) |
| Header | `recompilation/src/DD_ONLINE/prog/rCalcDamage.h` |

## Status

| | |
| --- | --- |
| In scope | yes: no whole-root line in the format census |
| Files | 1 loose file; 1 archive entry, with a loose twin |
| Load and save code | load: out-of-line; save: absent |
| Load | 1 of 1 files (all-roots run t649) |
| Save | own 0; derived 1 of 1 round trips |
| Status | whole |

## Inner workings

The [rTbl2 layout](../../formats/rtbl2.md): `rTbl2<cShrinkBlowValue>::load` (0x1a78530), the default `loadCore` (0x1a78640), then `rShrinkBlowValue::loadData` (0x64b3e0) per record, which reads each field with `nDDOIO::readData` at its DWARF width, 24 bytes on disk (`shrinkBlowValue.sbv`: 48 records, 1,160 bytes):

| Field | Type | Offset in `cShrinkBlowValue` |
| --- | --- | --- |
| `mDamageType` | `u32` | 0x8 |
| `mLv` | `u32` | 0xc |
| `mSpeedXZ` | `f32` | 0x10 |
| `mAccelerateXZ` | `f32` | 0x14 |
| `mSpeedY` | `f32` | 0x18 |
| `mGravityY` | `f32` | 0x1c |

The header holds the other damage tables, among them [rCalcDamageLvAdj](rCalcDamageLvAdj.md). No `save` of its own; the reconstruction's derived save inverts `loadData`.

## Sample values

`nativePC/rom/game_common/etc/shrinkBlowValue.sbv` (1,160 bytes): 48 records of `cShrinkBlowValue` (32 bytes), the first 5 shown. Decoded by the reconstruction's load (the harness's field dump, t663).

| `mDamageType` | `mLv` | `mSpeedXZ` | `mAccelerateXZ` | `mSpeedY` | `mGravityY` |
| --- | --- | --- | --- | --- | --- |
| 0 | 1 | 14.5 | -3.25 | 0 | -3.25 |
| 0 | 2 | 35.75 | -3.25 | 0 | -3.25 |
| 0 | 3 | 47.75 | -3.25 | 0 | -3.25 |
| 1 | 1 | 14.5 | -3.25 | 0 | -3.25 |
| 1 | 2 | 35.75 | -3.25 | 0 | -3.25 |

ddon-extractor's JSON agrees on all 288 values compared.

## References

| Direction | Class | Kind |
| --- | --- | --- |
| loaded or held by | [rArchive](../archive-and-container/rArchive.md) | contains: 1 entry in ARCC tables |

## Algorithms

The rTbl2 family row ([rTbl2](../../formats/rtbl2.md)); the same on PC and PS4.

## Sample files

| File | Bytes | Folder |
| --- | --- | --- |
| `nativePC/rom/game_common/etc/shrinkBlowValue.sbv` | 1,160 | `game_common/etc` |
| `game_common.arc:etc\shrinkBlowValue` | 272 packed, 1,160 unpacked | rom root |
