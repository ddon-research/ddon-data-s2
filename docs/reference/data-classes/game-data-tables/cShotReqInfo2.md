# `cShotReqInfo2`

<!-- data-model:generated begin -->
## At a glance

| | |
| --- | --- |
| Base chain | `cShotReqInfo2 : MtObject` |
| Size | 304 bytes (0x130), a class |
| Header | `recompilation/src/DD_ONLINE/prog/rShotReqInfo2.h` |
| Reached from | [`rShotReqInfo2`](../../resource-classes/game-data-tables/rShotReqInfo2.md) |

## Fields

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x10 | `mData` | `cShotReqInfo2::SHOT_REQ_INF_ARRAY` |  | The three requests of the record, each a `SHOT_REQ_INF`: whether it is used, its shot flags (`SHOT_REQ_TYPE_*`), group, index, target mode, joint, offsets, live region, enchant element (`ELEMENT_TYPE_NONE`, `_ICE`, `_THUNDER`), absolute position and two HP-rate limits. *(DWARF; the element names through ddon-extractor)* |

## Enums

### `cShotReqInfo2::SHOT_REQ_TYPE`

| Enumerator | Value | Meaning |
| --- | --- | --- |
| `SHOT_REQ_TYPE_DEFAULT` | 2 | The default shot. *(the enumerator)* |
| `SHOT_REQ_TYPE_FURY` | 4 | Fired only when the enemy is enraged. *(inferred: the enumerator)* |
| `SHOT_REQ_TYPE_EROSION_S` | 8 | Fired at small erosion. *(inferred: the enumerator)* |
| `SHOT_REQ_TYPE_EROSION_M` | 16 | Fired at medium erosion. *(inferred: the enumerator)* |
| `SHOT_REQ_TYPE_EROSION_L` | 32 | Fired at large erosion. *(inferred: the enumerator)* |
| `SHOT_REQ_TYPE_EROSION_ALIVE_PARTS_1` | 64 | Fired while one eroded part is alive. *(inferred: the enumerator)* |
| `SHOT_REQ_TYPE_EROSION_ALIVE_PARTS_2` | 128 | Fired while two eroded parts are alive. *(inferred: the enumerator)* |
| `SHOT_REQ_TYPE_EROSION_ALIVE_PARTS_3` | 256 | Fired while three eroded parts are alive. *(inferred: the enumerator)* |
| `SHOT_REQ_TYPE_NO_EROSION` | 512 | Fired only without erosion. *(inferred: the enumerator)* |
| `SHOT_REQ_TYPE_EROSION_LL` | 1024 | Fired at the largest erosion. *(inferred: the enumerator)* |
| `SHOT_REQ_TYPE_EROSION_ALIVE_PARTS_4` | 2048 | Fired while four eroded parts are alive. *(inferred: the enumerator)* |
| `SHOT_REQ_TYPE_CHECK_LIVE_REGION` | 4096 | Checks the request's live region. *(inferred: the enumerator)* |
| `SHOT_REQ_TYPE_NO_FURY` | 8192 | Fired only when the enemy is not enraged. *(inferred: the enumerator)* |
| `SHOT_REQ_TYPE_CHECK_HP_RATE` | 16384 | Checks the request's HP-rate limits. *(inferred: the enumerator)* |

## Values

Over every file in which the reconstruction's own `load`, run over the client's files, stored `cShotReqInfo2` records: 695 records in 27 files. Generated from the client's files; do not edit by hand.

### Field values

No field holds a printed value.

## Where the code reads it

- `rShotReqInfo2::loadData` (`recompilation/src/DD_ONLINE/prog/rShotReqInfo2.cpp`)
- the reconstruction's [derived save](../../glossary.md#derived-save) of `rShotReqInfo2`, which the export leaves out

## Related

- Base: `MtObject`
- The resource class: [`rShotReqInfo2`](../../resource-classes/game-data-tables/rShotReqInfo2.md)

<!-- data-model:generated end -->

## Sample

A file of [`rShotReqInfo2`](../../resource-classes/game-data-tables/rShotReqInfo2.md), the resource class that holds it, as a JSON document of the client's text dump, with the names the client's own tables give its ids and enum values beside them: [`client/02030004-v2/EM/EM010155/obj/em/em010155/params/em010155.sri2.json`](/client/02030004-v2/EM/EM010155/obj/em/em010155/params/em010155.sri2.json).
