---
status: reconstructed
---

# rNpcEditData

What an NPC wears and holds: sixteen equipment ids and one item id, one file per NPC look (`nNNNN_00`), beside its [rCharacterEdit](rCharacterEdit.md) *(inferred from the members and the folders `obj/np/np400000/edit`)*.

## At a glance

| | |
| --- | --- |
| Extension | `.ned` |
| Version | 3: `u32` at 0x4 after the magic `NED\0` (0x44454e); 3 in 64 of 64 sampled files |
| DTI id | `0x4a6a1348` |
| Base chain | `rNpcEditData : cResource : MtObject` |
| Category | [Game data (other)](index.md) |
| Header | `recompilation/src/DD_ONLINE/prog/rNpcEditData.h` |

## Status

| | |
| --- | --- |
| In scope | yes: no whole-root line in `format-census.txt` |
| Files | 585 loose; 585 archive entries, each with a loose twin |
| Load and save code | load: out-of-line; save: out-of-line |
| Load | 585 of 585 |
| Save | own 585 of 585 |
| Status | whole |

## Inner workings

`rNpcEditData::load` (0x6aa5a0) reads the magic and the version (either wrong returns false), then a `u32` word count and that many words into `mEquip`, then `mItem` (`u32`). `rNpcEditData::save` (0x6aa680) writes the magic, 3, the count 16, the 64 bytes of `mEquip` and `mItem`, which makes every file 80 bytes.

## References

| Direction | Class | Kind |
| --- | --- | --- |
| loaded or held by | `rScheduler` ([Event and camera](../event-and-camera/index.md)) | inner: 100 loaded by the harness |
| loaded or held by | `rArchive` ([Archive and container](../archive-and-container/index.md)) | inner: archive entries, 585 loaded by the harness |
| loaded or held by | `rArchiveListArray` ([Archive and container](../archive-and-container/index.md)) | DTI in files: 53 in 12 of 24 sampled `.ala` |
| loaded or held by | `rLanguageResIDConverter` ([Archive and container](../archive-and-container/index.md)) | DTI in files: 291 in `lng_jpn.lrc` |

## Sample files

| File | Bytes | Folder |
| --- | --- | --- |
| `nativePC/rom/npc/n0020/obj/np/np400000/edit/n0020_00.ned` | 80 | `npc/n0020/obj/np/np400000/edit` |
| `nativePC/rom/event/st0100/st0100ev105/obj/np/np400000/edit/n0020_00.ned` | 80 | `event/st0100/st0100ev105/obj/np/np400000/edit` |
| `npc/n0002.arc:obj\np\np400000\edit\n0002_00` | 32 packed, 80 unpacked | `npc` |
