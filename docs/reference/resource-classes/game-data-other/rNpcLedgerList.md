---
status: reconstructed
---

# rNpcLedgerList

The NPC ledger: every NPC with its id, class name and name messages, unit type, sex, job, finger (handedness), voice type, and the institutions (shops and services) it runs with the flags that open them *(inferred from the members and the file name `npc.nll`)*.

## At a glance

| | |
| --- | --- |
| Extension | `.nll` |
| Version | 6: `u32` at 0x4 after the magic `nll\0` (0x6c6c6e); 6 in the one file |
| DTI id | `0x19054795` |
| Base chain | `rNpcLedgerList : cResource : MtObject` |
| Category | [Game data (other)](index.md) |
| Header | `recompilation/src/DD_ONLINE/prog/rNpcLedgerList.h` |

## Status

| | |
| --- | --- |
| In scope | yes: no whole-root line in `format-census.txt` |
| Files | 1 loose; 1 archive entry, with a loose twin |
| Load and save code | load: out-of-line; save: out-of-line |
| Load | 1 of 1 |
| Save | own 1 of 1 |
| Status | whole |

## Inner workings

`rNpcLedgerList::load` (0x6ac510, a recorded body) reads the magic and the version (either wrong returns false), empties `mArray` (0x70), reads the NPC count and, when it is not 0, allocates that many `cItem` in one array and loads each with `cItem::load`. A `cItem` holds `mInstitutionList` (0x8, `cInstitution`: `mInstitutionOpenList` of `cInstitutionOpenData` (`mType`, `mFlagNo`), `mInstitutionId`, `mInstitutionParam`), then `mNpcId`, `mClassNameId`, `mNameId`, `mUnitTypeParam` (`u32`) and `mSex`, `mJobId`, `mFinger`, `mVoiceType`, `mUnitType` (`u8`). `rNpcLedgerList::save` (0x6ac430) writes the magic, 6, the count and each item's `save`.

## Sample values

`nativePC/rom/npc/npc_common/etc/npc/npc.nll` (20,496 bytes): 704 records in the extractor's `NpcLedgerList` list, the first 5 shown. Decoded by ddon-extractor's JSON export: the harness's field dump does not cover this file, so the columns are the extractor's names, not the layout's members.

| Field | Record 0 | Record 1 | Record 2 | Record 3 | Record 4 |
| --- | --- | --- | --- | --- | --- |
| `ClassNameId` | 1 | 0 | 0 | 2 | 0 |
| `Finger` | 0 | 3 | 4 | 5 | 6 |
| `InstitutionList` | [3 entries] | [] | [] | [1 entries] | [] |
| `JobId` | 0 | 4 | 6 | 4 | 1 |
| `JobName` | {En: "None", Jp: "None"} | {En: "Priest", Jp: "Priest"} | {En: "Sorcerer", Jp: "Sorcerer"} | {En: "Priest", Jp: "Priest"} | {En: "Fighter", Jp: "Fighter"} |
| `NameId` | 0 | 1 | 2 | 3 | 4 |
| `NpcClassName` | {En: "Dragon Force Augmentation", Jp: "Dragon Force Augmentation"} | {En: "(No Title)", Jp: "(No Title)"} | {En: "(No Title)", Jp: "(No Title)"} | {En: "Historian", Jp: "Historian"} | {En: "(No Title)", Jp: "(No Title)"} |
| `NpcId` | 1 | 2 | 3 | 4 | 5 |

The first 8 of 16 members.

## References

| Direction | Class | Kind |
| --- | --- | --- |
| loaded or held by | [rArchive](../archive-and-container/rArchive.md) | inner: archive entry, loaded by the harness |

## Sample files

| File | Bytes | Folder |
| --- | --- | --- |
| `nativePC/rom/npc/npc_common/etc/npc/npc.nll` | 20,496 | `npc/npc_common/etc/npc` |
| `npc/npc_common.arc:etc\npc\npc` | 6,152 packed, 20,496 unpacked | `npc` |

How NPCs use this class: [NPCs and dialogue](../../../explanation/features/npcs.md).
