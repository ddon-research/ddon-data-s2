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
