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
| 0x8 | `mIdx` | `u32` |  | The record's index in the enemy's table, 1 to 12 (or all ones on one record). *(inferred: the name)* |
| 0xc | `mDieIsNoCall` | `bool` |  | Whether the sound is not played once the enemy has died; true on 11 of 243. |
| 0x10 | `mSoundResNo` | `u32` |  | Which of the enemy's sound requests holds the sound; 0 on every record. *(inferred: the name)* |
| 0x14 | `mSoundNo` | `u32` |  | The sound's request number, 100 to 602; 501 on 115 records. *(inferred: the name, as `rSoundRequest::Element::mReqNo`)* |
| 0x18 | `mAttachFlag` | `bool` |  | Whether the sound follows the bone; true on 229. *(inferred: the name)* |
| 0x1c | `mRequestType` | `u32` |  | How the sound is requested; 0 on every record. *(inferred: the name)* |
| 0x20 | `mBoneNo` | `s32` |  | The joint the sound plays at, or -1 for the body. *(inferred: the name)* |
| 0x30 | `mOffsetPos` | `MtVector3` | 16 | An offset from that joint. *(inferred: the name)* |

## Values

Over every file in which the reconstruction's own `load`, run over the client's files, stored `cEmSoundTable` records: 243 records in 104 files. Generated from the client's files; do not edit by hand.

### Field values

| Field | Offset | Values | Distinct | Least | Greatest | Commonest |
| --- | --- | --- | --- | --- | --- | --- |
| `mIdx` | 0x8 | 243 | 12 | `1` | `4294967295` | `1` (104), `2` (40), `3` (24) |
| `mDieIsNoCall` | 0xc | 243 | 2 |  |  | `false` (232), `true` (11) |
| `mSoundResNo` | 0x10 | 243 | 1 | `0` | `0` | `0` (243) |
| `mSoundNo` | 0x14 | 243 | 13 | `100` | `602` | `501` (115), `506` (38), `503` (30) |
| `mAttachFlag` | 0x18 | 243 | 2 |  |  | `true` (229), `false` (14) |
| `mRequestType` | 0x1c | 243 | 1 | `0` | `0` | `0` (243) |
| `mBoneNo` | 0x20 | 243 | 44 | `-1` | `253` | `2` (54), `4` (24), `145` (20) |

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
