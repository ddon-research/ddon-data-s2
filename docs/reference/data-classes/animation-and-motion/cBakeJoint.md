# `cBakeJoint`

<!-- data-model:generated begin -->
## At a glance

| | |
| --- | --- |
| Base chain | `cBakeJoint : MtObject` |
| Size | 16 bytes (0x10), a class |
| Header | `recompilation/src/DD_ONLINE/prog/rBakeJoint.h` |
| Reached from | [`rBakeJoint`](../../resource-classes/animation-and-motion/rBakeJoint.md) |

## Fields

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x8 | `mBake` | `bool` |  | Whether the joint's pose is baked; true on 261 of the 1,024 joints of the four files. *(inferred: the name)* |
| 0x9 | `mRefJnt` | `u8` |  | The joint it is baked against, or 255 for none (763 records); 4, 8 and 12 are the commonest. *(inferred: the name)* |

## Values

Over every file in which the reconstruction's own `load`, run over the client's files, stored `cBakeJoint` records: 1024 records in 4 files. Generated from the client's files; do not edit by hand.

### Field values

| Field | Offset | Values | Distinct | Least | Greatest | Commonest |
| --- | --- | --- | --- | --- | --- | --- |
| `mBake` | 0x8 | 1024 | 2 |  |  | `false` (763), `true` (261) |
| `mRefJnt` | 0x9 | 1024 | 17 | `4` | `255` | `255` (763), `4` (156), `12` (32) |

## Where the code reads it

- `allocData` (`rBakeJoint/rBakeJoint.cpp`)
- `allocData` (`shared/rTbl2.cpp`)
- `cBakeJoint::MyDTI::newInstance` (`rBakeJoint/rBakeJoint.cpp`)
- `deleteData` (`shared/rTbl2.cpp`)
- `getData` (`rBakeJoint/rBakeJoint.cpp`)
- `getDataNum` (`rBakeJoint/rBakeJoint.cpp`)
- `load` (`rBakeJoint/rBakeJoint.cpp`)
- `loadCore` (`rBakeJoint/rBakeJoint.cpp`)
- `rBakeJoint::loadCore` (`rBakeJoint/rBakeJoint.cpp`)
- `rBakeJoint::loadData` (`rBakeJoint/rBakeJoint.cpp`)
- `save` (`derived/rBakeJoint.save.cpp`)
- `~rTbl2` (`rBakeJoint/rBakeJoint.cpp`)

## Related

- Base: `MtObject`
- The resource: [`rBakeJoint`](../../resource-classes/animation-and-motion/rBakeJoint.md)

<!-- data-model:generated end -->
