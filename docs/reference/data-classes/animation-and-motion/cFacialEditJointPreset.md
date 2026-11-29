# `cFacialEditJointPreset`

<!-- data-model:generated begin -->
## At a glance

| | |
| --- | --- |
| Base chain | `cFacialEditJointPreset : MtObject` |
| Size | 64 bytes (0x40), a class |
| Header | `recompilation/src/DD_ONLINE/prog/rFacialEditJointPreset.h` |
| Reached from | [`rFacialEditJointPreset`](../../resource-classes/animation-and-motion/rFacialEditJointPreset.md) |

## Fields

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x8 | `mJntNo` | `s32` |  | The face joint the preset moves, a joint number from 80 to 223; 65 joints appear. |
| 0x10 | `mTrans` | `MtVector3` | 16 | The translation added to the joint. *(inferred: the name)* |
| 0x20 | `mRot` | `MtVector3` | 16 | The rotation added to the joint. *(inferred: the name)* |
| 0x30 | `mScale` | `MtVector3` | 16 | The joint's scale. *(inferred: the name)* |

## Values

Over every file in which the reconstruction's own `load`, run over the client's files, stored `cFacialEditJointPreset` records: 8710 records in 625 files. Generated from the client's files; do not edit by hand.

### Field values

| Field | Offset | Values | Distinct | Least | Greatest | Commonest |
| --- | --- | --- | --- | --- | --- | --- |
| `mJntNo` | 0x8 | 8710 | 65 | `80` | `223` | `100` (236), `206` (236), `207` (236) |

## Where the code reads it

- `allocData` (`shared/rFacialEditJointPreset.cpp`)
- `allocData` (`shared/rTbl2.cpp`)
- `cFacialEditJointPreset::MyDTI::newInstance` (`shared/rFacialEditJointPreset.cpp`)
- `deleteData` (`shared/rTbl2.cpp`)
- `getData` (`shared/rFacialEditJointPreset.cpp`)
- `getDataNum` (`shared/rFacialEditJointPreset.cpp`)
- `load` (`shared/rFacialEditJointPreset.cpp`)
- `loadCore` (`shared/rFacialEditJointPreset.cpp`)
- `rFacialEditJointPreset::loadData` (`shared/rFacialEditJointPreset.cpp`)
- `save` (`derived/rFacialEditJointPreset.save.cpp`)
- `~rTbl2` (`shared/rFacialEditJointPreset.cpp`)

## Related

- Base: `MtObject`
- The resource: [`rFacialEditJointPreset`](../../resource-classes/animation-and-motion/rFacialEditJointPreset.md)

<!-- data-model:generated end -->
