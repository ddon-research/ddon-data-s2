---
status: reconstructed
---

# rGUI

A GUI layout: one screen or widget, with its objects, animations and the resources it draws with (textures, fonts, messages, render targets, sounds and other layouts); 484 files, most under `ui/00_common` ([GUI](../../../explanation/architecture/gui.md)).

## At a glance

| | |
| --- | --- |
| Extension | `.gui` |
| Version | 0x21f13 (139,027): `HEADER::version`, `u32` at 0x4 after the magic `GUI\0` (0x495547); the same in 64 of 64 sampled files |
| DTI id | `0x22948394` |
| Base chain | `rGUI : cResource : MtObject` |
| Category | [GUI and text](index.md) |
| Header | `recompilation/src/XFramework/rGUI.h` |

## Status

!!! note "Harness"
    The harness runs it with a stub for `rGUI::loadEnd`.

| | |
| --- | --- |
| In scope | yes: the host translates the PC layout at staging (32-bit GUI records, `pc32`) |
| Files | 484 loose; 484 archive entries, each with a loose twin |
| Load and save code | load: out-of-line; save: out-of-line, but it returns false |
| Load | 484 of 484 |
| Save | own 0; derived 484 of 484 |
| Status | whole |

## Inner workings

`rGUI::load` (0x1211920) allocates one block of the stream's length, reads the whole file into it as `mpHeader` (`HEADER*`), checks the magic and the version, copies `mpHeader->attr` into `mAttr` and calls `setData()`. Anything else frees the block and returns false. `rGUI::setData` (0x1213e10) walks the records in the block and creates the resources they name: textures ([rTexture](../texture-and-material/rTexture.md), `TEXTURE::pTexture`), render-target textures, fonts ([rGUIFont](rGUIFont.md), `FONT::pFont`), messages ([rGUIMessage](rGUIMessage.md)), other layouts (`rGUI`) by their static DTI, and any other class by a DTI read from the file. `rGUI::save` (0x1212960) returns false, so the round trip uses the reconstruction's derived save.

## References

```mermaid
--8<-- "diagrams/classes-gui.mmd"
```

Blue: framework classes (`XFramework` headers); grey: rSoundSourceMSADPCM, which has no DWARF; amber: the file. An arrow points from a holder to what it holds or reads, labelled with its edge kinds (member, inner, load-call, file path, DTI in files). The archive and index classes are left out.

| Direction | Class | Kind |
| --- | --- | --- |
| loads or holds | [rTexture](../texture-and-material/rTexture.md) | member `TEXTURE::pTexture`; load-call in `setData`; paths in 23 of 24 sampled files |
| loads or holds | [rRenderTargetTexture](../texture-and-material/rRenderTargetTexture.md) | load-call in `setData` (`rGUI.cpp:805`) |
| loads or holds | [rGUIFont](rGUIFont.md) | member `FONT::pFont`; load-call in `setData`; paths in 17 of 24 sampled files |
| loads or holds | [rGUIMessage](rGUIMessage.md) | load-call in `setData` (`rGUI.cpp:849`) |
| loads or holds | [rGUI](rGUI.md) | load-call in `setData` (`rGUI.cpp:865`); paths in 8 of 24 sampled files |
| loads or holds | [cResource](../game-data-other/cResource.md) | load-call in `setData` with a DTI read from the file |
| loads or holds | [rSoundBank](../sound/rSoundBank.md), [rSoundRequest](../sound/rSoundRequest.md), [rSoundSourceMSADPCM](../sound/rSoundSourceMSADPCM.md) | inner, met by the harness |
| loaded or held by | [rArchive](../archive-and-container/rArchive.md) | inner: archive entries |
| loaded or held by | [rScheduler](../event-and-camera/rScheduler.md) | inner, met by the harness |
| loaded or held by | [rArchiveListArray](../archive-and-container/rArchiveListArray.md) | DTI in files: 19 in 10 of 24 sampled `.ala` |
| loaded or held by | [rLanguageResIDConverter](../archive-and-container/rLanguageResIDConverter.md) | DTI in files: 163 in `lng_jpn.lrc` |

## Algorithms

Paths inside the file are game paths without extension, backslash-separated, relative to the rom root, stored beside a DTI id that picks the class (for example `ui\00_font\ddo_font_jpn_win` for an rGUIFont).

## Layout differences

The PC files' records are 32-bit (pointer-sized fields of 4 bytes); the host rewrites them to the PS4's layout at staging with `pc32` ([PS4 and PC layouts](../../../explanation/resources/ps4-and-pc.md)).

## Sample files

| File | Bytes | Folder |
| --- | --- | --- |
| `nativePC/rom/event/st0110/st0110ev000/ui/04_event/event_title.gui` | 15,824 | `event/st0110/st0110ev000/ui/04_event` |
| `nativePC/rom/ui/uGUIClanSearch/ui/02_clan/clansearch.gui` | 91,440 | `ui/uGUIClanSearch/ui/02_clan` |
| `uGUIMenuTest.arc:ui\99_test\test_menu` | 960 packed, 2,976 unpacked | `.` |
