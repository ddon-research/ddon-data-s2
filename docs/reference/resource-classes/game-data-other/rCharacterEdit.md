---
status: reconstructed
---

# rCharacterEdit

A character's look as the character editor stores it: one edit parameter block per player preset, NPC or human enemy; 610 files *(inferred from the member and the folders `edit/preset`, `obj/np/.../edit`, `hmem/edit`)*.

## At a glance

| | |
| --- | --- |
| Extension | `.edt` |
| Version | 23: `u32` at 0x4 after the magic `EDT\0` (0x544445); 23 in 64 of 64 sampled files |
| DTI id | `0x3e894fe7` |
| Base chain | `rCharacterEdit : cResource : MtObject` |
| Category | [Game data (other)](index.md) |
| Header | `recompilation/src/DD_ONLINE/prog/rCharacterEdit.h` |

## Status

| | |
| --- | --- |
| In scope | yes: no whole-root line in `format-census.txt` |
| Files | 610 loose; 610 archive entries, each with a loose twin |
| Load and save code | load: out-of-line; save: out-of-line |
| Load | 610 of 610 |
| Save | own 610 of 610 |
| Status | whole |

## Inner workings

`rCharacterEdit::load` (0x651fc0) reads the magic and the version and, when both match and `mpEditParam` (0x70, `cEditParam*`) is set, hands the reader to `cEditParam::load`, whose result it returns. `rCharacterEdit::save` (0x6520a0) writes the magic and 23 and calls `cEditParam::save`. Every file in the sample is 983 bytes, so the block has a fixed size *(inferred from the sizes)*.

## References

| Direction | Class | Kind |
| --- | --- | --- |
| loaded or held by | `rScheduler` ([Event and camera](../event-and-camera/index.md)) | inner: 163 loaded by the harness; paths in 1 of 24 sampled `.sdl` |
| loaded or held by | `rArchive` ([Archive and container](../archive-and-container/index.md)) | inner: archive entries, 610 loaded by the harness |
| loaded or held by | `rArchiveListArray` ([Archive and container](../archive-and-container/index.md)) | DTI in files: 41 in 12 of 24 sampled `.ala` |
| loaded or held by | `rLanguageResIDConverter` ([Archive and container](../archive-and-container/index.md)) | DTI in files: 323 in `lng_jpn.lrc` |

## Sample files

| File | Bytes | Folder |
| --- | --- | --- |
| `nativePC/rom/character_edit/obj/pl/pl000000/edit/preset/body/body_0000_00.edt` | 983 | `character_edit/obj/pl/pl000000/edit/preset/body` |
| `nativePC/rom/npc/n1601/obj/np/np400000/edit/n1601_00.edt` | 983 | `npc/n1601/obj/np/np400000/edit` |
| `nativePC/rom/human_enemy_edit_02/param/hmem/edit/02/hmem_m_04.edt` | 983 | `human_enemy_edit_02/param/hmem/edit/02` |
