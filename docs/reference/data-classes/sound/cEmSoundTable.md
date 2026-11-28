# `cEmSoundTable`

<!-- data-model:generated begin -->
## At a glance

| | |
| --- | --- |
| Base chain | `cEmSoundTable : MtObject` |
| Size | 64 bytes (0x40), a class |
| Header | `recompilation/src/DD_ONLINE/prog/rEmSoundTable.h` |
| Reached from | [`rEmSoundTable`](../../resource-classes/sound/rEmSoundTable.md) |

## Fields

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x8 | `mIdx` | `u32` |  |  |
| 0xc | `mDieIsNoCall` | `bool` |  |  |
| 0x10 | `mSoundResNo` | `u32` |  |  |
| 0x14 | `mSoundNo` | `u32` |  |  |
| 0x18 | `mAttachFlag` | `bool` |  |  |
| 0x1c | `mRequestType` | `u32` |  |  |
| 0x20 | `mBoneNo` | `s32` |  |  |
| 0x30 | `mOffsetPos` | `MtVector3` | 16 |  |

## Where the code reads it

- `allocData` (`shared/rTbl2.cpp`)
- `cEmSoundTable::MyDTI::newInstance` (`rEmSoundTable/rEmSoundTable.cpp`)
- `cpEnemySound::playSound` (`shared/cpEnemySound.cpp`)
- `cpEnemySound::playSoundIdx` (`shared/cpEnemySound.cpp`)
- `deleteData` (`shared/rTbl2.cpp`)
- `getData` (`rEmSoundTable/rEmSoundTable.cpp`)
- `getDataNum` (`rEmSoundTable/rEmSoundTable.cpp`)
- `load` (`rEmSoundTable/rEmSoundTable.cpp`)
- `loadCore` (`rEmSoundTable/rEmSoundTable.cpp`)
- `rEmSoundTable::loadData` (`rEmSoundTable/rEmSoundTable.cpp`)
- `save` (`derived/rEmSoundTable.save.cpp`)
- `~rTbl2` (`rEmSoundTable/rEmSoundTable.cpp`)

## Related

- Base: `MtObject`
- The resource: [`rEmSoundTable`](../../resource-classes/sound/rEmSoundTable.md)

<!-- data-model:generated end -->
