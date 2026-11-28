---
status: partial
---

# rSoundRequest

The table a game object plays its sound effects through: request elements that point into sound banks, with speaker sets, speakers and directional curves for positioning *(from the load and save: `Element`, `mBankList`, `rSoundSpeakerSetXml::SpeakerSet`, `Speaker`, `DirectionalCurve`)*.

## At a glance

| | |
| --- | --- |
| Extension | `.srqr` |
| Version | `NativeFileVersion` (`u32` at 0x4, after the magic `SRQR`); 3 in 64 of 64 sampled files |
| DTI id | `0x1bcc4966` |
| Base chain | `rSoundRequest : cResource : MtObject` |
| Category | [Sound](index.md) |
| Header | `recompilation/src/XFramework/rSoundRequest.h` |

## Status

!!! warning "Partial"
    Out of the in-scope count only because its PC layout differs (32-bit sound requests). The host translates every file, and all 5,811 then load and round-trip.

| | |
| --- | --- |
| In scope | no: a whole-root line in `format-census.txt` (differs: 32-bit sound requests) |
| Files | 5,811 loose files; 5,811 archive entries, each with a loose twin |
| Load and save code | load: out of line; save: out of line |
| Load | 5,811 of 5,811 files |
| Save | own 63, derived 5,811 of 5,811 (a written derived save) |
| Status | out of scope; would be whole |

## Inner workings

`rSoundRequest::load` (0x1200810, a recorded body) frees the previous data, reads the whole file into `mpRawData` and checks its `ReadHeader`: `Magic` must be `NativeFileMagic` and `Version` `NativeFileVersion`, otherwise the data is freed and the load fails. `setup` (0x1200910) then fixes up the image and creates each bank the elements name into `mBankList`, and `createReqNoToIndexTbl` builds the lookup from request number to element.

`rSoundRequest::save` (0x1200f20, a recorded body) writes, when there are elements: a `WriteHeader` with the element, speaker-set, speaker, directional-curve and curve-element counts; labelled offsets to each table (-1 for an absent one); the elements with their bank, speaker-set and package pointers cleared; a label per bank and the banks' paths; then, 16-byte aligned, the speaker sets, the speakers, the directional curves and their elements, each cross-reference written as an index or -1.

## References

| Direction | Class | Kind |
| --- | --- | --- |
| loads | [rSoundBank](rSoundBank.md) | member `mBankList` at 0xb8; load-call in `setup`; 37 paths in 24 of 24 sampled files |
| loads | rSoundRequest (itself) | 22 paths in 22 of 24 sampled files |
| loads | [rSoundSourceMSADPCM](rSoundSourceMSADPCM.md) | inner resources through its banks (placeholders) |
| held by | [rSoundAreaInfo](rSoundAreaInfo.md) | member `mpAttributeSTQRes[32]` at 0xf0; created in its load (0x6eb650); 98 paths |
| held by | [rSoundSequenceSe](rSoundSequenceSe.md) | member `mpRequest` at 0x70; 24 paths in 24 of 24 sampled files |
| held by | [rEffectList](../effect/rEffectList.md) | member `ResourceInfo::mpSoundRequest` at 0x58 |
| loaded by | `rWeatherParamInfoTbl` | created in its `loadData` (0x714970) |
| loaded by | `rStageInfo`, `rZone`, `rGUI` | inner resources (2,042, 796 and 1 loads); 21 paths in `.zon` files |
| named by | `rShlParamList` | 163 paths in 23 of 24 sampled `.shl` |
| named by | `rOmParam`, `rWeatherInfoTbl`, `rWeaponResTable`, `rWepCateResTbl` | 160, 32, 12 and 6 DTI ids |
| named by | `rArchiveListArray`, `rLanguageResIDConverter` | 215 and 1,017 DTI ids |
| held by | [rArchive](../../formats/archive.md) | entries such as `Human.arc` and `MyRoom.arc` |

## Layout differences

The request tables hold pointer-sized offsets and pointers: 4 bytes on the PC, 8 on the PS4. The host's `pc32` translation widens them at staging ([PS4 and PC](../../../explanation/resources/ps4-and-pc.md)).

## Sample files

| File | Bytes | Folder |
| --- | --- | --- |
| `nativePC/rom/EM/EM010100/sound/se/em/em010100/se/em010100.srqr` | 3,264 | `EM/EM010100/sound/se/em/em010100/se` |
| `nativePC/rom/stage/st0200/st0200/sound/se/mt/mt_grass/mt_grass.srqr` | 1,984 | `stage/st0200/st0200/sound/se/mt/mt_grass` |
| `Human.arc:sound\se\hm\hm_com\hm_com` | 1,456 packed, 15,504 unpacked | `nativePC/rom` |
