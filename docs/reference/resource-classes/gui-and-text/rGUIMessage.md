---
status: reconstructed
---

# rGUIMessage

A message package: the game's text for one screen, quest, talk or list, as named messages in one language, found by name through a hash table; 6,840 files, the largest class in this category ([GUI](../../../explanation/architecture/gui.md)).

## At a glance

| | |
| --- | --- |
| Extension | `.gmd` |
| Version | 0x10302 (66,306): `u32` at 0x4 after the magic `GMD\0` (0x444d47), checked by the load; the same in 64 of 64 sampled files |
| DTI id | `0x242bb29a` |
| Base chain | `rGUIMessage : cResource : MtObject` |
| Category | [GUI and text](index.md) |
| Header | `recompilation/src/XFramework/rGUIMessage.h` |

## Status

| | |
| --- | --- |
| In scope | yes: no whole-root line in `format-census.txt`; files whose `u32` at 0x14 is not 0 have 32-bit message indices and are left out (a per-file line) |
| Files | 6,840 loose; 6,840 archive entries, each with a loose twin |
| Load and save code | load: out-of-line; save: out-of-line |
| Load | 6,840 of 6,840 |
| Save | own 6,840 of 6,840 |
| Status | whole |

## Inner workings

`rGUIMessage::load` (0x12179d0, a recorded body) reads after the magic and `mVersion`: `mLanguageId` (`u32`), `mUpdateTime` (`u64`), `mIndexNum`, `mMessageNum`, `mIndexNameBufferSize`, `mBufferSize` and the package name's length. It allocates one block for the index table, the message pointer table, the package name, the index names and the message text, and reads in turn the package name (`mPackageName`), `mIndexNum` 32-byte `INDEX` records (`mpIndex`: index, hashes A and B, and a name offset and a link offset, each in a union with a pointer the load fills *(inferred from the unions)*) with the 256-entry hash table `mpHashTable`, the index name buffer and the message buffer (`mBufferTop`), whose zero-terminated strings `mpMessage` then points to.

`rGUIMessage::save` (0x1217cf0) writes the same header and tables, turning the pointers back into offsets.

## Sample values

`nativePC/rom/MyRoom/ui/00_message/common/furniture_group_name.gmd` (1,548 bytes): 9 records in the extractor's `Indices` list, the first 5 shown. Decoded by ddon-extractor's JSON export: the harness's field dump does not cover this file, so the columns are the extractor's names, not the layout's members.

| `Index` | `Key` | `KeyCrcHashDouble` | `KeyCrcHashTriple` | `KeyOffset` | `LinkOffset` | `Message` | `MessageIndex` |
| --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | "FURNITURE_GROUP_NAME_1" | 418188484 | 3737738995 | 0 | 0 | "Study" | 0 |
| 1 | "FURNITURE_GROUP_NAME_2" | 4144063555 | 250497249 | 23 | 0 | "Kitchen" | 1 |
| 2 | "FURNITURE_GROUP_NAME_3" | 460701185 | 1091353327 | 46 | 0 | "Bed" | 2 |
| 3 | "FURNITURE_GROUP_NAME_4" | 4087919372 | 1976656516 | 69 | 0 | "Table" | 3 |
| 4 | "FURNITURE_GROUP_NAME_7" | 474274699 | 2784392342 | 92 | 0 | "Bath" | 4 |

## References

```mermaid
--8<-- "diagrams/classes-guimessage.mmd"
```

Blue: framework classes (`XFramework` headers); green: game classes (`DD_ONLINE` headers); amber: the file. An arrow points from a holder to what it holds or reads, labelled with its edge kinds (member, inner, load-call, file path, DTI in files). The archive and index classes are left out.

| Direction | Class | Kind |
| --- | --- | --- |
| loaded or held by | [rGUI](rGUI.md) | load-call in `rGUI::setData` (`rGUI.cpp:849`) |
| loaded or held by | [rReplaceWardGmdList](rReplaceWardGmdList.md) | DTI in files: 117 in `same_letter_list.repgmdlist` |
| loaded or held by | [rScheduler](../event-and-camera/rScheduler.md) | inner: 39 loaded by the harness |
| loaded or held by | [rArchive](../archive-and-container/rArchive.md) | inner: archive entries, 6,836 loaded by the harness |
| loaded or held by | [rArchiveListArray](../archive-and-container/rArchiveListArray.md) | DTI in files: 783 in 12 of 24 sampled `.ala` |
| loaded or held by | [rLanguageResIDConverter](../archive-and-container/rLanguageResIDConverter.md) | DTI in files: 2,595 in `lng_jpn.lrc` |

## Layout differences

Some PC files carry 32-bit message indices (`u32` at 0x14 not 0). The host translates those files at staging with `pc32`; the census leaves them out of the class's count ([PS4 and PC layouts](../../../explanation/resources/ps4-and-pc.md)).

## Sample files

| File | Bytes | Folder |
| --- | --- | --- |
| `nativePC/rom/MyRoom/ui/00_message/common/furniture_group_name.gmd` | 1,548 | `MyRoom/ui/00_message/common` |
| `nativePC/rom/quest/q40000149/ui/00_message/examine_message/quest/quest_examine_q40000149.gmd` | 48 | `quest/q40000149/ui/00_message/examine_message/quest` |
| `character_edit_select.arc:ui\00_message\ui\character_edit_dialog_win` | 2,920 packed, 7,692 unpacked | `.` |
