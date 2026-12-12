# `cHumanEnemyParam`

<!-- data-model:generated begin -->
## At a glance

| | |
| --- | --- |
| Base chain | `cHumanEnemyParam : nJobParam::cJobInfo : MtObject` |
| Size | 144 bytes (0x90), a class |
| Header | `recompilation/src/DD_ONLINE/prog/rHumanEnemyParam.h` |
| Reached from | [`rHumanEnemyParam`](../../resource-classes/game-data-tables/rHumanEnemyParam.md) |

## Fields

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x70 | `mMaxHp` | `u32` |  | The human enemy's maximum HP at this level: 162 to 65000. *(inferred: the field name)* |
| 0x74 | `mGuardDef` | `u32` |  | The defence while guarding: 5000 in 736 of 924 records. *(inferred: the field name)* |
| 0x78 | `mWepAtk` | `u32` |  | The weapon's physical attack added to the job stats: 23 to 3360. *(inferred: the field name)* |
| 0x7c | `mWepMAtk` | `u32` |  | The weapon's magic attack: 0 to 3319. *(inferred: the field name)* |
| 0x80 | `mGuardCounterCnt` | `u32` |  | How many guarded hits before a counter: 3 in 803 of 924. *(inferred: the field name)* |
| 0x84 | `mReturnTerritoryContTime` | `f32` |  | How long the enemy may stay out of its territory before it returns: 5400 in every record, 90 seconds if frames. *(inferred: the field name)* |
| 0x88 | `mBeardownEffective` | `u8` |  | Whether a bear-down (pinning) attack works on it; 0 in every record. *(inferred: the field name)* |

## Values

Over every file in which the reconstruction's own `load`, run over the client's files, stored `cHumanEnemyParam` records: 924 records in 76 files. Generated from the client's files; do not edit by hand.

### Field values

| Field | Offset | Values | Distinct | Least | Greatest | Commonest |
| --- | --- | --- | --- | --- | --- | --- |
| `mMaxHp` | 0x70 | 924 | 264 | `162` | `65000` | `2976` (32), `4092` (23), `2884` (20) |
| `mGuardDef` | 0x74 | 924 | 17 | `0` | `5000` | `5000` (736), `0` (155), `484` (6) |
| `mWepAtk` | 0x78 | 924 | 109 | `23` | `3360` | `168` (58), `372` (58), `533` (58) |
| `mWepMAtk` | 0x7c | 924 | 114 | `0` | `3319` | `231` (59), `168` (58), `372` (58) |
| `mGuardCounterCnt` | 0x80 | 924 | 5 | `0` | `9` | `3` (803), `0` (56), `6` (41) |
| `mReturnTerritoryContTime` | 0x84 | 924 | 1 | `5400` | `5400` | `5400` (924) |
| `mBeardownEffective` | 0x88 | 924 | 1 | `0` | `0` | `0` (924) |

## Where the code reads it

- `rHumanEnemyParam::loadData` (`recompilation/src/DD_ONLINE/prog/rHumanEnemyParam.cpp`)
- the reconstruction's [derived save](../../glossary.md#derived-save) of `rHumanEnemyParam`, which the export leaves out

## Related

- Base: [`nJobParam::cJobInfo`](nJobParam.cJobInfo.md)
- The resource class: [`rHumanEnemyParam`](../../resource-classes/game-data-tables/rHumanEnemyParam.md)

<!-- data-model:generated end -->

## Sample

A file of [`rHumanEnemyParam`](../../resource-classes/game-data-tables/rHumanEnemyParam.md), the resource class that holds it, as a JSON document of the client's text dump, with the names the client's own tables give its ids and enum values beside them: [`client/02030004-v2/EM/EM011000/obj/hmem/em011000/params/em011000.hmeparam.json`](/client/02030004-v2/EM/EM011000/obj/hmem/em011000/params/em011000.hmeparam.json).
