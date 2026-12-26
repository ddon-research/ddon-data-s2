---
status: reconstructed
---

# rSoundSubMixerSet

The game's one set of sound sub-mixers: lists of the sub-mixer resources the sound system switches between *(from the members `mSubMixerLists` and `BasicSubMixers::mpResource0`; the use is [inferred](../../glossary.md#inferred) from the file `snd_submixer_set.sms` and the 110 sub-mixer paths in it)*.

## At a glance

| | |
| --- | --- |
| Extension | `.sms` |
| Version | `DATA_VERSION` 1, the [XFS](../../glossary.md#xfs) minor version (`u16` at 0x6) |
| [DTI](../../glossary.md#dti) id | `0x39a0d1d6` |
| [Base chain](../../glossary.md#base-chain) | `rSoundSubMixerSet : cResource : MtObject` |
| Category | [Sound](index.md) |
| Header | [`recompilation/src/DD_ONLINE/prog/rSoundSubMixerSet.h`](/recompilation/src/DD_ONLINE/prog/rSoundSubMixerSet.h) |

## Status

| | |
| --- | --- |
| In scope | yes: the host translates the PC layout at staging (32-bit XFS, `xfs::to_ps4`) |
| Files | 1 loose file; 1 archive entry |
| [Load and save](../../glossary.md#load-and-save) code | load: out-of-line; save: out-of-line |
| Load | 1 of 1 file |
| Save | own 0,; derived 1 of 1 (a written derived save) |
| [Status](../../glossary.md#whole) | whole |

## Inner workings

`rSoundSubMixerSet::load` (0x6f03d0) deserializes the [XFS](../../formats/xfs.md) database into `this` with an `MtSerializer` (64 KiB), version 1, `MODE_STATE`, then sets `mSubMixerLists.mAutoDelete`, so that the set owns its list entries. `rSoundSubMixerSet::save` (0x6f0470) serializes `this` as version 1 with the class's DTI.

## Data model

The one sub-mixer set lists the game's mix states by id, each id with up to eight sub-mixer files ([rSoundSubMixer](rSoundSubMixer.md)); the file names 110 sub-mixers. An event switches the mix by such an id (`cEventParam::mSubMixerBefore`) *(the join is inferred from the names)*.

<!-- data-model:generated begin -->
The classes `rSoundSubMixerSet` holds its data in: 3 types with 9 fields; of the types, its own code names 3 directly. Generated from the reconstruction's layout records; the *Meaning* and *Places* cells and the text outside this block are written by hand, the rest is not edited by hand.

```mermaid
--8<-- "diagrams/data-model-rSoundSubMixerSet.mmd"
```

Green: game classes, the resource class and the classes its data is held in; blue: the MT framework; amber: the other resources a member names. A hollow arrow points from a class to its base; a filled diamond marks a member the class holds by value, a plain arrow a pointer member (the members' names on the arrow); a dashed arrow a kind the class's own code creates.

### The kinds of data

| Kind | Places | Bases | Fields |
| --- | --- | --- | --- |
| `rSoundSubMixerSet::BasicSubMixers` | One entry of the set: an id and up to eight sub-mixer files ([rSoundSubMixer](rSoundSubMixer.md)). | `MtObject` | 9 |
| `rSoundSubMixerSet::BasicSubMixers::MyDTI` | The class's run-time type record ([DTI](../../glossary.md#dti)); it holds no data. | `MtDTI` | 0 |
| `rSoundSubMixerSet::MyDTI` | The class's run-time type record ([DTI](../../glossary.md#dti)); it holds no data. | `MtDTI` | 0 |

### Fields of `rSoundSubMixerSet`

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x70 | `mSubMixerLists` | `MtArray` | 32 | The entries, an `MtArray` of `BasicSubMixers` deserialized from the XFS data; `load` makes the set own them. |

### Nested types

#### `rSoundSubMixerSet::BasicSubMixers`

A class of 80 bytes (0x50); bases `MtObject`.

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x8 | `mID` | `u32` |  | The entry's id, which the game switches to, as `cEventParam::mSubMixerBefore` does. *(inferred: the names)* |
| 0x10 | `mpResource0` | `rSoundSubMixer*` |  | The first sub-mixer of the entry. |
| 0x18 | `mpResource1` | `rSoundSubMixer*` |  | The second. |
| 0x20 | `mpResource2` | `rSoundSubMixer*` |  | The third. |
| 0x28 | `mpResource3` | `rSoundSubMixer*` |  | The fourth. |
| 0x30 | `mpResource4` | `rSoundSubMixer*` |  | The fifth. |
| 0x38 | `mpResource5` | `rSoundSubMixer*` |  | The sixth. |
| 0x40 | `mpResource6` | `rSoundSubMixer*` |  | The seventh. |
| 0x48 | `mpResource7` | `rSoundSubMixer*` |  | The eighth. |

#### `rSoundSubMixerSet::BasicSubMixers::MyDTI`

A class of 56 bytes (0x38); bases `MtDTI`.

No data members.

#### `rSoundSubMixerSet::MyDTI`

A class of 56 bytes (0x38); bases `MtDTI`.

No data members.

### Other resources it names

- [`rSoundSubMixer`](rSoundSubMixer.md)

### Readers

- `sSoundExt::changeSubMixer` (`recompilation/src/DD_ONLINE/prog/sSoundExt.cpp`)
- `sSoundExt::loadCommonData` (`recompilation/src/DD_ONLINE/prog/sSoundExt.cpp`)
- the reconstruction's [derived save](../../glossary.md#derived-save) of `rSoundSubMixerSet`, which the export leaves out

<!-- data-model:generated end -->

### Statistics

<!-- data-model:statistics begin -->
No value source: the reconstruction's own `load` ran over 1 file of this class, and no value of them is recorded; ddon-extractor's JSON has none of them. Generated from the client's files; do not edit by hand.

<!-- data-model:statistics end -->

## References

| Direction | Class | Kind |
| --- | --- | --- |
| loads | [rSoundSubMixer](rSoundSubMixer.md) | members `BasicSubMixers::mpResource0` (at 0x10) and its siblings; 110 paths in its file; 28 inner loads |
| held by | [rArchive](../archive-and-container/rArchive.md) | an entry of `sound/sound_common.arc` |

## Layout differences

The PC file is a 32-bit XFS database; the host widens it with `xfs::to_ps4` at staging ([XFS, PS4 and PC](../../formats/xfs.md#ps4-and-pc)).

## Sample files

| File | Bytes | Folder |
| --- | --- | --- |
| `nativePC/rom/sound/sound_common/sound/set/submix/snd_submixer_set.sms` | 16,946 | `sound/sound_common/sound/set/submix` |
| `sound/sound_common.arc:sound\set\submix\snd_submixer_set` | 1,584 packed, 16,946 unpacked | `nativePC/rom/sound` |

One file as a JSON document of the client's text dump, with the names the client's own tables give its ids and enum values beside them: [`client/02030004-v2/sound/sound_common/sound/set/submix/snd_submixer_set.sms.json`](/client/02030004-v2/sound/sound_common/sound/set/submix/snd_submixer_set.sms.json).
