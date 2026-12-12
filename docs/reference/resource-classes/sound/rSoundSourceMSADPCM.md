---
status: partial
---

# rSoundSourceMSADPCM

The [PC client](../../glossary.md#pc-client)'s sound waves: RIFF WAVE files in Microsoft ADPCM, one per sound a bank or request plays. The PS4 build has no such class; it plays ATRAC9 waves through its AT9 source classes instead *(from the files' RIFF headers and the archives' type id; the class name is the one whose DTI hash is that id)*.

## At a glance

| | |
| --- | --- |
| Extension | `.xsew` |
| Version | none; a RIFF WAVE file |
| [DTI](../../glossary.md#dti) id | `0x724df879`, the hash of the name `rSoundSourceMSADPCM`; the PS4 [ELF](../../glossary.md#elf) has no `MtDTI` with this id |
| [Base chain](../../glossary.md#base-chain) | none in the PS4 ELF |
| Category | [Sound](index.md) |
| Header | none: no [DWARF](../../glossary.md#dwarf) for this class |

## Status

!!! warning "Partial"
    Not a PS4 class, so there is nothing to reconstruct. The [harness](../../glossary.md#harness) keeps the 90,483 archive entries of type 0x724df879 by a host class (`ok_with_host_class`); the sound classes that name them see a [placeholder](../../glossary.md#placeholder) where the corpus has no PS4 source.

| | |
| --- | --- |
| In scope | not a root: no class in the PS4 build |
| Files | 90,483 `.xsew` loose files, the 90,483 entries of type 0x724df879 |
| [Load and save](../../glossary.md#load-and-save) code | none in the ELF |
| Status | kept by a host class in the harness |

## Inner workings

The file is a RIFF WAVE file. Its `fmt ` chunk is 50 bytes (0x32): `wFormatTag` 2 (`WAVE_FORMAT_ADPCM`), 4 bits per sample, `wSamplesPerBlock` 128 and the 7 standard coefficient pairs (256,0; 512,-256; 0,0; 192,64; 240,0; 460,-208; 392,-232). The one file read in full (`job01_cs13_wsh.xsew`) has 1 channel and a block align of 70.

## References

```mermaid
--8<-- "diagrams/classes-soundsourcemsadpcm.mmd"
```

Grey: this class, which has no DWARF; blue: framework classes (`XFramework` headers); green: game classes (`DD_ONLINE` headers); amber: the file. An arrow points from a holder to what it holds or reads, labelled with its edge kinds (member, inner, load-call, file path, DTI in files). The archive and index classes are left out.

| Direction | Class | Kind |
| --- | --- | --- |
| named by | [rSoundBank](rSoundBank.md) | 444 paths and 130 DTI ids in 24 of 24 sampled files; inner resource |
| named by | [rSoundRequest](rSoundRequest.md), [rSoundAreaInfo](rSoundAreaInfo.md), [rSoundSequenceSe](rSoundSequenceSe.md) | inner resources (placeholders) |
| named by | [rStageInfo](../stage-and-map/rStageInfo.md), [rZone](../stage-and-map/rZone.md), [rGUI](../gui-and-text/rGUI.md) | inner resources (placeholders) |
| held by | [rArchive](../archive-and-container/rArchive.md) | 90,483 entries |

## Algorithms

Microsoft ADPCM in RIFF/WAVE (`mmreg.h` `ADPCMWAVEFORMAT`; Microsoft, *Multimedia Standards Update*, 1994). The PS4 counterpart is Sony's ATRAC9 (`rSoundSourceAT9`, `rSoundSourceSeAT9`, `rSoundSourceStreamAT9`).

## Layout differences

The whole class is PC-only ([PS4 and PC](../../../explanation/resources/ps4-and-pc.md)). The host does not convert the waves; it keeps the entries by a host class so that the banks that name them load.

## Sample files

| File | Bytes | Folder |
| --- | --- | --- |
| `Human.arc:sound\se\hm\hm_com\wave\hm_jump_01` | 4,416 packed, 7,384 unpacked | `nativePC/rom` |
| `MyRoom.arc:sound\se\id\id_room\wave\id_room_present` | 43,648 packed, 77,104 unpacked | `nativePC/rom` |

**See also:** how the game uses this class in [Enemies and spawning](../../../explanation/features/enemies.md).

One file as a JSON document of the client's text dump, with the names the client's own tables give its ids and enum values beside them: [`client/02030004-v2/EM/EM011000/sound/se/hm/vo/em011000/wave/a/em011000_vo_a_dia4.xsew.json`](/client/02030004-v2/EM/EM011000/sound/se/hm/vo/em011000/wave/a/em011000_vo_a_dia4.xsew.json).
