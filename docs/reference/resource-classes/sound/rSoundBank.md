---
status: partial
---

# rSoundBank

A bank of sound effects: programs that select elements, elements that each name a sound source (a wave file) with its playback settings, and buses *(from the load's `Header`, `Program`, `Element` and `Bus` records and the element's `mpSource`)*.

## At a glance

| | |
| --- | --- |
| Extension | `.sbkr` |
| Version | `mVersion` (`u32` at 0x4, after the magic `SBKR`); 4 in 64 of 64 sampled files |
| DTI id | `0x15d782fb` |
| Base chain | `rSoundBank : cResource : MtObject` |
| Category | [Sound](index.md) |
| Header | `recompilation/src/XFramework/rSoundBank.h` |

## Status

!!! warning "Partial"
    Out of the in-scope count only because its PC layout differs (32-bit sound programs). The host translates every file, and all 7,175 then load and round-trip through its own save. The wave files the elements name are PC-only `rSoundSourceMSADPCM` entries, which the harness keeps by a host class.

| | |
| --- | --- |
| In scope | no: a whole-root line in `format-census.txt` (differs: 32-bit sound programs) |
| Files | 7,175 loose files; 7,175 archive entries, each with a loose twin |
| Load and save code | load: out of line; save: out of line |
| Load | 7,175 of 7,175 files |
| Save | own 7,175 of 7,175 |
| Status | out of scope; would be whole |

## Inner workings

`rSoundBank::load` (0xe45a70, a recorded body) reads through an `MtDataReader`:

1. A `Header`: `mMagic` must be 0x524b4253 (`SBKR`) and `mVersion` the class's `mVersion`. It frees the previous data and takes `mProgramNum`, `mElementNum` and `mBusNum`.
2. One allocation holds the `Program`, `Element` and `Bus` arrays in that order.
3. `mProgramNum` `Program` records, read raw; each `mpElements`, an element index in the file, becomes a pointer into the element array.
4. Per element: a 64-byte path, then the rest of the `Element` from `mDTIID` on. With a path, `mpSource` is created through `sResource::create` with the class `MtDTI::from(mDTIID)`; without one it is null.
5. `mBusNum` `Bus` records, read raw.

`rSoundBank::loadEnd` (0xe45cf0) prepares each source in use for buffering and releases the others. `rSoundBank::save` (0xe45d80, a recorded body) writes the header, the programs with their element pointers turned back into indices, and per element its source's path and DTI id (the parent class's id when the source class is intermediate), or a zero id and an empty string, followed by the element's fields from `mOscillator` on; then the buses.

## References

| Direction | Class | Kind |
| --- | --- | --- |
| loads | [rSoundSource](rSoundSource.md) | member `Element::mpSource` at 0x0; load-call by the DTI in the file |
| loads | [rSoundSourceMSADPCM](rSoundSourceMSADPCM.md) | 444 paths and 130 DTI ids in 24 of 24 sampled files |
| held by | [rSoundRequest](rSoundRequest.md) | member `mBankList` at 0xb8; created in `rSoundRequest::setup` (0x1200910); 37 paths in 24 of 24 sampled files |
| loaded by | [rSoundAreaInfo](rSoundAreaInfo.md), [rSoundSequenceSe](rSoundSequenceSe.md) | inner resources; 98 and 19 paths |
| loaded by | `rStageInfo`, `rZone`, `rGUI` | inner resources; 21 paths in `.zon` files |
| named by | `rShlParamList` | 161 paths in 22 of 24 sampled `.shl` |
| held by | [rArchive](../../formats/archive.md) | entries such as `Human.arc` and `MyRoom.arc` |

## Algorithms

The bank's sources are wave files. On the PC they are RIFF WAVE files in Microsoft ADPCM (`wFormatTag` 2, 4 bits per sample, 128 samples per block); the PS4 build plays ATRAC9 through its AT9 source classes instead. The sources' DTI ids in the PC banks are those of `rSoundSourceMSADPCM` (algorithms table, resource graph 2026-11-28).

## Layout differences

A `Program`'s `mpElements` is pointer-sized: the PC file holds 4-byte slots, the PS4 reads 8. The host's `pc32` translation (`sound_bank.rs`) widens the programs at staging ([PS4 and PC](../../../explanation/resources/ps4-and-pc.md)).

## Sample files

| File | Bytes | Folder |
| --- | --- | --- |
| `nativePC/rom/EM/EM010100/sound/se/em/em010100/se/em010100.sbkr` | 3,389 | `EM/EM010100/sound/se/em/em010100/se` |
| `nativePC/rom/stage/st0120/st0120/sound/se/mt/mt_stone/mt_stone.sbkr` | 2,928 | `stage/st0120/st0120/sound/se/mt/mt_stone` |
| `Human.arc:sound\se\hm\hm_com\hm_com` | 1,192 packed, 8,537 unpacked | `nativePC/rom` |
