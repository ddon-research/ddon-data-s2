---
status: reconstructed
---

# rSoundAreaInfo

The sound setup of one stage area: its stage and area numbers, the ambience and music by day, night, cycle and battle, the equalizer lengths, the sound zones, the ground-attribute sound requests, and the ambient and music requests *(from the members `mStageNo`, `mAreaNo`, `mDayBgmNo`, `mNightBgmNo`, `mBtlBgmNo`, `mpSndZoneRes`, `mpAttributeSTQRes`, `mpBgmSTQRes` and the files' folder `stage/.../sound/etc`)*.

## At a glance

| | |
| --- | --- |
| Extension | `.sar` |
| Version | `DATA_VERSION` 15 (`u32` at 0x4, after the magic `sar\0`) |
| DTI id | `0x2243c1dc` |
| Base chain | `rSoundAreaInfo : cResource : MtObject` |
| Category | [Sound](index.md) |
| Header | `recompilation/src/DD_ONLINE/prog/rSoundAreaInfo.h` |

## Status

| | |
| --- | --- |
| In scope | yes: no layout difference recorded |
| Files | 596 loose files; 596 archive entries |
| Load and save code | load: out of line; save: out of line |
| Load | 596 of 596 files |
| Save | own 596 of 596 |
| Status | whole |

## Inner workings

`rSoundAreaInfo::load` (0x6eb650, a harness-verified approximate body) reads through an `MtDataReader`:

1. `u32` magic 0x726173 (`sar\0`) and `u32` version `DATA_VERSION`.
2. `mStageNo`, `mAreaNo`, `mIsAmb`, `mBgmNo`, `mDayBgmNo`, `mNightBgmNo`, `mIsSecond`, `mIsAmb2`, `mBgmNo2`, `mDayBgmNo2`, `mNightBgmNo2`, `mIsCycle`, `mCycleBgmNo`, `mBtlBgmNo`, `mBtlBgmOutroNo`, and `mEqLength[0..3]`.
3. Three resource references into `mpSndZoneRes[3]`, then `ATTRIBUTE_NUM_MAX` pairs of `mIsAttribute[i]` and a reference into `mpAttributeSTQRes[i]`, then `mpAmbientRes`, `mpBgmSTQRes`, `mpCycleBgmSTQRes` and `mpBtlBgmSTQRes`. Each reference is a 64-byte class name; when it is not empty, a 64-byte path follows and the resource is created from `MtDTI::from(name, cResource::DTI)` and the path.

`rSoundAreaInfo::save` (0x6ebd00, a harness-verified approximate body) writes the same, each reference as its class name and path, or an empty string.

## References

rSoundAreaInfo has 12 resource neighbours, too many for one diagram; the category graph on [About how the resources connect](../../../explanation/resources/connectedness.md) shows the links between [the categories](../index.md#the-categories) instead.

| Direction | Class | Kind |
| --- | --- | --- |
| loads | [rZone](../stage-and-map/rZone.md) | member `mpSndZoneRes[3]` at 0xb8; load-call; 72 paths in 24 of 24 sampled files; 1,777 inner loads |
| loads | [rSoundRequest](rSoundRequest.md) | member `mpAttributeSTQRes[32]` at 0xf0 and the ambient request; 98 paths in 23 of 24 sampled files |
| loads | [rSoundStreamRequest](rSoundStreamRequest.md) | member `mpBgmSTQRes` at 0x1f8 and the cycle and battle music; 25 paths in 12 of 24 |
| loads | [rSoundBank](rSoundBank.md), [rSoundSequenceSe](rSoundSequenceSe.md), [rSoundReverb](rSoundReverb.md) | inner resources through its requests and zones (4,435, 670 and 353 loads) |
| held by | [rStageInfo](../stage-and-map/rStageInfo.md) | member `mprSoundInfo` at 0x148; 288 inner loads; 24 paths in 24 of 24 sampled `.sti` |
| named by | [rStageJoint](../stage-and-map/rStageJoint.md) | 28 paths in 3 of 8 `.sja` |
| named by | [rStageCustomPartsEx](../stage-and-map/rStageCustomPartsEx.md), [rStageCustomParts](../stage-and-map/rStageCustomParts.md) | 194 and 15 DTI ids |
| named by | [rArchiveListArray](../archive-and-container/rArchiveListArray.md), [rLanguageResIDConverter](../archive-and-container/rLanguageResIDConverter.md) | 51 and 131 DTI ids |
| held by | [rArchive](../../formats/archive.md) | entries of the stages' `.arc` |

## Sample files

| File | Bytes | Folder |
| --- | --- | --- |
| `nativePC/rom/stage/pd000/pd000_00/sound/etc/pd000/pd000_m00.sar` | 368 | `stage/pd000/pd000_00/sound/etc/pd000` |
| `nativePC/rom/stage/st0424/st0424/sound/etc/st0424/st0424.sar` | 657 | `stage/st0424/st0424/sound/etc/st0424` |
| `stage/pd000/pd000_00.arc:sound\etc\pd000\pd000_m00` | 128 packed, 368 unpacked | `nativePC/rom/stage/pd000` |
