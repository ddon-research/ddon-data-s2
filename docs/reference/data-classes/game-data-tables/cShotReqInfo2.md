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
| 0x10 | `mData` | `cShotReqInfo2::SHOT_REQ_INF_ARRAY` |  |  |

## Enums

### `cShotReqInfo2::SHOT_REQ_TYPE`

| Enumerator | Value | Meaning |
| --- | --- | --- |
| `SHOT_REQ_TYPE_DEFAULT` | 2 |  |
| `SHOT_REQ_TYPE_FURY` | 4 |  |
| `SHOT_REQ_TYPE_EROSION_S` | 8 |  |
| `SHOT_REQ_TYPE_EROSION_M` | 16 |  |
| `SHOT_REQ_TYPE_EROSION_L` | 32 |  |
| `SHOT_REQ_TYPE_EROSION_ALIVE_PARTS_1` | 64 |  |
| `SHOT_REQ_TYPE_EROSION_ALIVE_PARTS_2` | 128 |  |
| `SHOT_REQ_TYPE_EROSION_ALIVE_PARTS_3` | 256 |  |
| `SHOT_REQ_TYPE_NO_EROSION` | 512 |  |
| `SHOT_REQ_TYPE_EROSION_LL` | 1024 |  |
| `SHOT_REQ_TYPE_EROSION_ALIVE_PARTS_4` | 2048 |  |
| `SHOT_REQ_TYPE_CHECK_LIVE_REGION` | 4096 |  |
| `SHOT_REQ_TYPE_NO_FURY` | 8192 |  |
| `SHOT_REQ_TYPE_CHECK_HP_RATE` | 16384 |  |

## Where the code reads it

- `allocData` (`shared/rTbl2.cpp`)
- `cShotReqInfo2::MyDTI::newInstance` (`shared/rShotReqInfo2.cpp`)
- `deleteData` (`shared/rTbl2.cpp`)
- `getData` (`shared/rShotReqInfo2.cpp`)
- `getDataNum` (`shared/rShotReqInfo2.cpp`)
- `load` (`shared/rShotReqInfo2.cpp`)
- `loadCore` (`shared/rShotReqInfo2.cpp`)
- `rShotReqInfo2::loadData` (`shared/rShotReqInfo2.cpp`)
- `save` (`derived/rShotReqInfo2.save.cpp`)
- `~rTbl2` (`shared/rShotReqInfo2.cpp`)

## Related

- Base: `MtObject`
- The resource: [`rShotReqInfo2`](../../resource-classes/game-data-tables/rShotReqInfo2.md)

<!-- data-model:generated end -->
