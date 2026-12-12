---
status: partial
---

# rSoundSource

The base class of the sound sources: a wave held in a buffer or read from its file, which banks and stream requests point at. It is not a resource root of its own; the files on disk belong to its platform subclasses *(from [DWARF](../../glossary.md#dwarf): `rSoundSource : cResource`, its members `mpBuffer`, `mpFile`, `mBufferLength`, and the PS4 subclasses `rSoundSourceAT9`, whose `getExt` returns `at9`, `rSoundSourceSeAT9` and `rSoundSourceStreamAT9`)*.

## At a glance

| | |
| --- | --- |
| Extension | none of its own (the PS4 subclass `rSoundSourceAT9` has `.at9`) |
| Version | none; client build 02020005 |
| [Base chain](../../glossary.md#base-chain) | `rSoundSource : cResource : MtObject` |
| Category | [Sound](index.md) |
| Header | [`recompilation/src/XFramework/rSoundSource.h`](/recompilation/src/XFramework/rSoundSource.h) |

## Status

!!! warning "Partial"
    Not one of the 291 resource roots, so the census has no row for it, and its load is not reconstructed: `rSoundSource::load` (0x1373130) is still a stub in the reconstruction. The [PC client](../../glossary.md#pc-client)'s sources are [rSoundSourceMSADPCM](../sound/rSoundSourceMSADPCM.md) files, which the PS4 build has no class for.

| | |
| --- | --- |
| In scope | not a root (reached through `rSoundBank::Element::mpSource` and `rSoundStreamRequest::mSourceResourceList`) |
| [Load and save](../../glossary.md#load-and-save) code | load: out-of-line, a stub in the reconstruction; save: none recorded |
| Status | not counted by the census |

## Inner workings

`rSoundSource::read` (0x1373710, an [approximate body](../../glossary.md#approximate-body)) serves reads while the source is open (`mOpenCtr`): from `mpBuffer` when the wave is buffered, clamped to `mBufferLength`, otherwise from `mpFile`, seeking first when the requested position differs from `mFilePosition`. The position kept per caller (`pid`) or in `mGlobalID` advances by the bytes read. `rSoundSource::loadBuffer` (0x1bbc4b0) returns false in the base class.

## References

| Direction | Class | Kind |
| --- | --- | --- |
| held by | [rSoundBank](rSoundBank.md) | member `Element::mpSource` at 0x0; created in its load by the [DTI](../../glossary.md#dti) in the file |
| held by | [rSoundStreamRequest](rSoundStreamRequest.md) | member `mSourceResourceList` at 0x88; created in its load (0x1203730) |
| derived | [rSoundStreamSourcePackage](rSoundStreamSourcePackage.md) | a subclass |

## Algorithms

PC sources are RIFF WAVE in Microsoft ADPCM; PS4 sources are ATRAC9 (see [rSoundSourceMSADPCM](rSoundSourceMSADPCM.md)).

## Sample files

No file is of this class alone. On the PC client its files are of the subclass `rSoundSourceMSADPCM`, for example [`client/02030004-v2/EM/EM011000/sound/se/hm/vo/em011000/wave/a/em011000_vo_a_dia4.xsew.json`](/client/02030004-v2/EM/EM011000/sound/se/hm/vo/em011000/wave/a/em011000_vo_a_dia4.xsew.json).
