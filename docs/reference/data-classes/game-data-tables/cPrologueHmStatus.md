# `cPrologueHmStatus`

<!-- data-model:generated begin -->
## At a glance

| | |
| --- | --- |
| Base chain | `cPrologueHmStatus : MtObject` |
| Size | 32 bytes (0x20), a class |
| Header | `recompilation/src/DD_ONLINE/prog/rPrologueHmStatus.h` |
| Reached from | [`rPrologueHmStatus`](../../resource-classes/game-data-tables/rPrologueHmStatus.md) |

## Fields

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x8 | `mJob` | `u8` |  | The job: 1, 3, 4 and 5 (Fighter, Hunter, Priest, Shield Sage). *(the job numbering of [`cJobMasterCtrl`](cJobMasterCtrl.md))* |
| 0x9 | `mLv` | `u8` |  | The level: 15 for all four. *(values)* |
| 0xa | `mAtk` | `u16` |  | Physical attack. *(inferred: the field name)* |
| 0xc | `mDef` | `u16` |  | Physical defence. *(inferred: the field name)* |
| 0xe | `mMAtk` | `u16` |  | Magic attack. *(inferred: the field name)* |
| 0x10 | `mMDef` | `u16` |  | Magic defence. *(inferred: the field name)* |
| 0x12 | `mCustomId1` | `u8` |  | The first custom skill. *(inferred: the field name)* |
| 0x13 | `mCustomId2` | `u8` |  | The second custom skill. *(inferred: the field name)* |
| 0x14 | `mCustomId3` | `u8` |  | The third custom skill. *(inferred: the field name)* |
| 0x15 | `mCustomId4` | `u8` |  | The fourth custom skill. *(inferred: the field name)* |
| 0x16 | `mCustomId1Lv` | `u8` |  | The first skill's level. *(inferred: the field name)* |
| 0x17 | `mCustomId2Lv` | `u8` |  | The second skill's level. *(inferred: the field name)* |
| 0x18 | `mCustomId3Lv` | `u8` |  | The third skill's level. *(inferred: the field name)* |
| 0x19 | `mCustomId4Lv` | `u8` |  | The fourth skill's level. *(inferred: the field name)* |
| 0x1a | `mNormalId1` | `u8` |  | The first normal skill. *(inferred: the field name)* |
| 0x1b | `mNormalId2` | `u8` |  | The second normal skill. *(inferred: the field name)* |
| 0x1c | `mNormalId3` | `u8` |  | The third normal skill; 0 in all four. *(inferred: the field name)* |

## Values

Over every file in which the reconstruction's own `load`, run over the client's files, stored `cPrologueHmStatus` records: 4 records in 1 file. Generated from the client's files; do not edit by hand.

### Field values

| Field | Offset | Values | Distinct | Least | Greatest | Commonest |
| --- | --- | --- | --- | --- | --- | --- |
| `mJob` | 0x8 | 4 | 4 | `1` | `5` | `1` (1), `3` (1), `4` (1) |
| `mLv` | 0x9 | 4 | 1 | `15` | `15` | `15` (4) |
| `mAtk` | 0xa | 4 | 4 | `48` | `78` | `48` (1), `72` (1), `75` (1) |
| `mDef` | 0xc | 4 | 4 | `9` | `31` | `20` (1), `24` (1), `31` (1) |
| `mMAtk` | 0xe | 4 | 4 | `48` | `78` | `48` (1), `50` (1), `72` (1) |
| `mMDef` | 0x10 | 4 | 4 | `19` | `31` | `19` (1), `20` (1), `24` (1) |
| `mCustomId1` | 0x12 | 4 | 1 | `1` | `1` | `1` (4) |
| `mCustomId2` | 0x13 | 4 | 3 | `3` | `8` | `3` (2), `6` (1), `8` (1) |
| `mCustomId3` | 0x14 | 4 | 2 | `2` | `5` | `2` (2), `5` (2) |
| `mCustomId4` | 0x15 | 4 | 2 | `5` | `7` | `5` (2), `7` (2) |
| `mCustomId1Lv` | 0x16 | 4 | 1 | `1` | `1` | `1` (4) |
| `mCustomId2Lv` | 0x17 | 4 | 1 | `1` | `1` | `1` (4) |
| `mCustomId3Lv` | 0x18 | 4 | 1 | `1` | `1` | `1` (4) |
| `mCustomId4Lv` | 0x19 | 4 | 1 | `1` | `1` | `1` (4) |
| `mNormalId1` | 0x1a | 4 | 2 | `1` | `2` | `1` (3), `2` (1) |
| `mNormalId2` | 0x1b | 4 | 2 | `2` | `3` | `3` (3), `2` (1) |
| `mNormalId3` | 0x1c | 4 | 1 | `0` | `0` | `0` (4) |

## Where the code reads it

- `rPrologueHmStatus::loadData` (`recompilation/src/DD_ONLINE/prog/rPrologueHmStatus.cpp`)
- the reconstruction's [derived save](../../glossary.md#derived-save) of `rPrologueHmStatus`, which the export leaves out

## Related

- Base: `MtObject`
- The resource class: [`rPrologueHmStatus`](../../resource-classes/game-data-tables/rPrologueHmStatus.md)

<!-- data-model:generated end -->

## Sample

A file of [`rPrologueHmStatus`](../../resource-classes/game-data-tables/rPrologueHmStatus.md), the resource class that holds it, as a JSON document of the client's text dump, with the names the client's own tables give its ids and enum values beside them: [`client/02030004-v2/game_common/param/prologue_status.phs.json`](/client/02030004-v2/game_common/param/prologue_status.phs.json).
