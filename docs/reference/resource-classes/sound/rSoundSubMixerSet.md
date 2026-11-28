---
status: partial
---

# rSoundSubMixerSet

The game's one set of sound sub-mixers: lists of the sub-mixer resources the sound system switches between *(from the members `mSubMixerLists` and `BasicSubMixers::mpResource0`; the use is inferred from the file `snd_submixer_set.sms` and the 110 sub-mixer paths in it)*.

## At a glance

| | |
| --- | --- |
| Extension | `.sms` |
| Version | `DATA_VERSION` 1, the XFS minor version (`u16` at 0x6) |
| DTI id | `0x39a0d1d6` |
| Base chain | `rSoundSubMixerSet : cResource : MtObject` |
| Category | [Sound](index.md) |
| Header | `recompilation/src/DD_ONLINE/prog/rSoundSubMixerSet.h` |

## Status

!!! warning "Partial"
    Out of the in-scope count only because its PC file is 32-bit XFS. After the host's translation it loads and round-trips through a derived save.

| | |
| --- | --- |
| In scope | no: a whole-root line in `format-census.txt` (differs: 32-bit XFS) |
| Files | 1 loose file; 1 archive entry |
| Load and save code | load: out of line; save: out of line |
| Load | 1 of 1 files |
| Save | own 0, derived 1 of 1 (a written derived save) |
| Status | out of scope; would be whole |

## Inner workings

`rSoundSubMixerSet::load` (0x6f03d0) deserializes the [XFS](../../formats/xfs.md) database into `this` with an `MtSerializer` (64 KiB), version 1, `MODE_STATE`, then sets `mSubMixerLists.mAutoDelete`, so that the set owns its list entries. `rSoundSubMixerSet::save` (0x6f0470) serializes `this` as version 1 with the class's DTI.

## References

| Direction | Class | Kind |
| --- | --- | --- |
| loads | [rSoundSubMixer](rSoundSubMixer.md) | members `BasicSubMixers::mpResource0` (at 0x10) and its siblings; 110 paths in its file; 28 inner loads |
| held by | [rArchive](../../formats/archive.md) | an entry of `sound/sound_common.arc` |

## Layout differences

The PC file is a 32-bit XFS database; the host widens it with `xfs::to_ps4` at staging ([XFS, PS4 and PC](../../formats/xfs.md#ps4-and-pc)).

## Sample files

| File | Bytes | Folder |
| --- | --- | --- |
| `nativePC/rom/sound/sound_common/sound/set/submix/snd_submixer_set.sms` | 16,946 | `sound/sound_common/sound/set/submix` |
| `sound/sound_common.arc:sound\set\submix\snd_submixer_set` | 1,584 packed, 16,946 unpacked | `nativePC/rom/sound` |
