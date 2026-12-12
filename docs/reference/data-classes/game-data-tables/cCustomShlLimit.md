# `cCustomShlLimit`

<!-- data-model:generated begin -->
## At a glance

| | |
| --- | --- |
| Base chain | `cCustomShlLimit : MtObject` |
| Size | 24 bytes (0x18), a class |
| Header | `recompilation/src/DD_ONLINE/prog/rShlLimit.h` |
| Reached from | [`rCustimShlLimit`](../../resource-classes/game-data-tables/rCustimShlLimit.md) |

## Fields

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x8 | `mLimitId` | `s32` |  | The limit's id; 0 in both rows. Read by `sShlManager::progCustomLimit` (a stub). |
| 0xc | `mShlMaxNum` | `u32` |  | The most shells (projectiles) of the kind alive at once; 4 and 12 *(inferred: "shl" is the game's word for shell, `uShlBase`)*. |
| 0x10 | `mLimitType` | `u32` |  | What the limit counts, 0 or 1 *(inferred from the name)*. |
| 0x14 | `mKillType` | `u32` |  | What happens to the oldest shell past the limit; 1 in both rows *(inferred: the stub's local `pTmpKillShl`)*. |

## Values

Over every file in which the reconstruction's own `load`, run over the client's files, stored `cCustomShlLimit` records: 2 records in 1 file. Generated from the client's files; do not edit by hand.

### Field values

| Field | Offset | Values | Distinct | Least | Greatest | Commonest |
| --- | --- | --- | --- | --- | --- | --- |
| `mLimitId` | 0x8 | 2 | 1 | `0` | `0` | `0` (2) |
| `mShlMaxNum` | 0xc | 2 | 2 | `4` | `12` | `12` (1), `4` (1) |
| `mLimitType` | 0x10 | 2 | 2 | `0` | `1` | `0` (1), `1` (1) |
| `mKillType` | 0x14 | 2 | 1 | `1` | `1` | `1` (2) |

## Where the code reads it

- `rCustimShlLimit::loadData` (`recompilation/src/DD_ONLINE/prog/rShlLimit.cpp`)
- `sShlManager::progCustomLimit` (`recompilation/src/DD_ONLINE/prog/sShlManager.cpp`)
- the reconstruction's [derived save](../../glossary.md#derived-save) of `rCustimShlLimit`, which the export leaves out

## Related

- Base: `MtObject`
- The resource class: [`rCustimShlLimit`](../../resource-classes/game-data-tables/rCustimShlLimit.md)

<!-- data-model:generated end -->

## Sample

A file of [`rCustimShlLimit`](../../resource-classes/game-data-tables/rCustimShlLimit.md), the resource class that holds it, as a JSON document of the client's text dump, with the names the client's own tables give its ids and enum values beside them: [`client/02030004-v2/game_common/param/shl_limit.csl.json`](/client/02030004-v2/game_common/param/shl_limit.csl.json).
