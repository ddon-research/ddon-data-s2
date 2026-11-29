# `cEmWeakSafe`

<!-- data-model:generated begin -->
## At a glance

| | |
| --- | --- |
| Base chain | `cEmWeakSafe : MtObject` |
| Size | 48 bytes (0x30), a class |
| Header | `recompilation/src/DD_ONLINE/prog/rEmWeakSafe.h` |
| Reached from | [`rEmWeakSafe`](../../resource-classes/game-data-tables/rEmWeakSafe.md) |

## Fields

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x8 | `mParentJntNo` | `s32` |  | The joint the safe sphere follows *(inferred from the name)*. |
| 0xc | `mKeepSphereRad` | `f32` |  | The sphere's radius, 50 to 400 *(inferred from the name)*. |
| 0x10 | `mSafeJntNo` | `s32` |  | A second joint; 0 in every record *(inferred from the name)*. |
| 0x20 | `mOffset` | `MtVector3` | 16 | The sphere's offset from the joint *(inferred from the name)*. |

## Values

Over every file in which the reconstruction's own `load`, run over the client's files, stored `cEmWeakSafe` records: 127 records in 127 files. Generated from the client's files; do not edit by hand.

### Field values

| Field | Offset | Values | Distinct | Least | Greatest | Commonest |
| --- | --- | --- | --- | --- | --- | --- |
| `mParentJntNo` | 0x8 | 127 | 4 | `2` | `145` | `4` (108), `82` (9), `145` (7) |
| `mKeepSphereRad` | 0xc | 127 | 7 | `50` | `400` | `100` (46), `150` (28), `50` (22) |
| `mSafeJntNo` | 0x10 | 127 | 1 | `0` | `0` | `0` (127) |

## Where the code reads it

- `allocData` (`shared/rTbl2.cpp`)
- `cEmWeakSafe::MyDTI::newInstance` (`rEmWeakSafe/rEmWeakSafe.cpp`)
- `deleteData` (`shared/rTbl2.cpp`)
- `getData` (`rEmWeakSafe/rEmWeakSafe.cpp`)
- `getDataNum` (`rEmWeakSafe/rEmWeakSafe.cpp`)
- `load` (`rEmWeakSafe/rEmWeakSafe.cpp`)
- `loadCore` (`rEmWeakSafe/rEmWeakSafe.cpp`)
- `rEmWeakSafe::loadData` (`rEmWeakSafe/rEmWeakSafe.cpp`)
- `save` (`derived/rEmWeakSafe.save.cpp`)
- `~rTbl2` (`rEmWeakSafe/rEmWeakSafe.cpp`)

## Related

- Base: `MtObject`
- The resource: [`rEmWeakSafe`](../../resource-classes/game-data-tables/rEmWeakSafe.md)

<!-- data-model:generated end -->
