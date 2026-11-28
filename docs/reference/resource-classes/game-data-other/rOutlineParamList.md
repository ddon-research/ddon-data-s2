---
status: partial
---

# rOutlineParamList

The outline effects drawn around characters: per entry its priority, length and looping, weather rate, blend and colour types, key-framed outer and inner colours and balance, and optional shader parameters *(inferred from the members of `cOutlineParam` and the file name `outline.olp`)*.

## At a glance

| | |
| --- | --- |
| Extension | `.olp` |
| Version | XFS 15, minor version 1 (`DATA_VERSION = 1`); `u16` at 0x6 is 1 in the one file |
| DTI id | `0x069a1911` |
| Base chain | `rOutlineParamList : cResource : MtObject` |
| Category | [Game data (other)](index.md) |
| Header | `recompilation/src/DD_ONLINE/prog/rOutlineParamList.h` |

## Status

!!! warning "Partial"
    Out of the census's scope: the PC file is 32-bit XFS. The host translates it at staging (`xfs::to_ps4`), and then it loads and round-trips through the class's own save, so the class would be whole.

| | |
| --- | --- |
| In scope | no: a whole-root line in `format-census.txt` (differs: 32-bit XFS) |
| Files | 1 loose; 1 archive entry, with a loose twin |
| Load and save code | load: out-of-line; save: out-of-line |
| Load | 1 of 1 |
| Save | own 1 of 1 |
| Status | out of scope (differs: 32-bit XFS); would be whole |

## Inner workings

`rOutlineParamList::load` (0x6c9020) is an [XFS](../../formats/xfs.md) object load, `deserializeBinary(in, 1, this, MODE_STATE)`, which fills `mParamList` (0x70, `MtArray`) with `cOutlineParam` objects; `rOutlineParamList::save` (0x6c90b0) is its mirror, `serializeBinary(out, 1, this, MODE_STATE, &DTI)`. A `cOutlineParam` holds `mPriority`, `mFrame`, `mIsLoop`, `mIsOWAgain`, `mEndFrame`, `mWeatherRate`, `mOutlineBlendType`, `mOutlineColorType`, the key-framed `mOutlineOColor` and `mOutlineIColor` (`cKeyFrameValueColor`) and `mOutlineBalanceOffset`, `mOutlineBalanceScale`, `mOutlineBalance` (`cKeyFrameValueF32`), and `mIsUseShaderParam`, `mShaderMode`, `mShaderBlendRate`, `mShaderBasePower`.

## References

| Direction | Class | Kind |
| --- | --- | --- |
| loaded or held by | `rArchive` ([Archive and container](../archive-and-container/index.md)) | inner: archive entry, loaded by the harness |

## Algorithms

The XFS family ([XFS](../../formats/xfs.md)).

## Layout differences

The PC file is 32-bit XFS; the host rewrites it to the PS4's 64-bit layout at staging with `xfs::to_ps4` ([PS4 and PC layouts](../../../explanation/resources/ps4-and-pc.md)).

## Sample files

| File | Bytes | Folder |
| --- | --- | --- |
| `nativePC/rom/effect_common/param/outline.olp` | 48,641 | `effect_common/param` |
| `effect_common.arc:param\outline` | 4,816 packed, 48,641 unpacked | `.` |
