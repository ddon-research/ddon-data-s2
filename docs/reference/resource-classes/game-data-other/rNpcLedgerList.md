---
status: reconstructed
---

# rNpcLedgerList

The NPC ledger: every NPC with its id, class name and name messages, unit type, sex, job, finger (handedness), voice type, and the institutions (shops and services) it runs with the flags that open them *([inferred](../../glossary.md#inferred) from the members and the file name `npc.nll`)*.

## At a glance

| | |
| --- | --- |
| Extension | `.nll` |
| Version | 6: `u32` at 0x4 after the magic `nll\0` (0x6c6c6e); 6 in the one file |
| [DTI](../../glossary.md#dti) id | `0x19054795` |
| [Base chain](../../glossary.md#base-chain) | `rNpcLedgerList : cResource : MtObject` |
| Category | [Game data (other)](index.md) |
| Header | [`recompilation/src/DD_ONLINE/prog/rNpcLedgerList.h`](/recompilation/src/DD_ONLINE/prog/rNpcLedgerList.h) |

## Status

| | |
| --- | --- |
| In scope | yes: no whole-root line in the format [census](../../glossary.md#census) |
| Files | 1 loose; 1 archive entry, with a loose twin |
| [Load and save](../../glossary.md#load-and-save) code | load: out-of-line; save: out-of-line |
| Load | 1 of 1 file |
| Save | own 1 of 1 |
| [Status](../../glossary.md#whole) | whole |

## Inner workings

`rNpcLedgerList::load` (0x6ac510, a [recorded body](../../glossary.md#recorded-body)) reads the magic and the version (either wrong returns false), empties `mArray` (0x70), reads the NPC count and, when it is not 0, allocates that many `cItem` in one array and loads each with `cItem::load`. A `cItem` holds `mInstitutionList` (0x8, `cInstitution`: `mInstitutionOpenList` of `cInstitutionOpenData` (`mType`, `mFlagNo`), `mInstitutionId`, `mInstitutionParam`), then `mNpcId`, `mClassNameId`, `mNameId`, `mUnitTypeParam` (`u32`) and `mSex`, `mJobId`, `mFinger`, `mVoiceType`, `mUnitType` (`u8`). `rNpcLedgerList::save` (0x6ac430) writes the magic, 6, the count and each item's `save`.

## Sample values

`nativePC/rom/npc/npc_common/etc/npc/npc.nll` (20,496 bytes): 704 records in the extractor's `NpcLedgerList` list, the first 5 shown. Decoded by [ddon-extractor](../../glossary.md#ddon-extractor)'s JSON export: the [harness](../../glossary.md#harness)'s field dump does not cover this file, so the columns are the extractor's names, not the layout's members.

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

## Data model

The NPC ledger: who each of the 704 NPCs is. An entry, `cItem`, gives the NPC id that [stage](../../glossary.md#stage) layouts and [quests](../../glossary.md#quest) place, the name and title through their message numbers, sex, job, voice and the kind of unit; and the services it offers (`cInstitution`), each with the flags that open it. NPC 1 is the White Dragon, whose services include "Dragon Force Augmentation"; NPC 2 is Mysial, a Priest. Treating weakness, arts support, party organisation and the inn are the most common services. [NPCs and dialogue](../../../explanation/features/npcs.md) explains the ledger's use.

<!-- data-model:generated begin -->
The classes `rNpcLedgerList` holds its data in: 7 types with 15 fields; of the types, its own code names 7 directly. Generated from the reconstruction's layout records; the *Meaning* and *Places* cells and the text outside this block are written by hand, the rest is not edited by hand.

```mermaid
--8<-- "diagrams/data-model-rNpcLedgerList.mmd"
```

Green: game classes, the resource class and the classes its data is held in; blue: the MT framework; amber: the other resources a member names. A hollow arrow points from a class to its base; a filled diamond marks a member the class holds by value, a plain arrow a pointer member (the members' names on the arrow); a dashed arrow a kind the class's own code creates.

### The kinds of data

| Kind | Places | Bases | Fields |
| --- | --- | --- | --- |
| `rNpcLedgerList::MyDTI` | The run-time type record of the class; no data. | `MtDTI` | 0 |
| `rNpcLedgerList::cItem` | One NPC of the ledger: 704 in `npc.nll`, ids from 1 (1 The White Dragon, 2 Mysial, 3 Klaus) *(names: ddon-extractor's NPC-name GMD lookup)*. | `MtObject` | 10 |
| `rNpcLedgerList::cItem::MyDTI` | The run-time type record of the class; no data. | `MtDTI` | 0 |
| `rNpcLedgerList::cItem::cInstitution` | A service the NPC offers (inn, shop, party organisation, …). | `MtObject` | 3 |
| `rNpcLedgerList::cItem::cInstitution::MyDTI` | The run-time type record of the class; no data. | `MtDTI` | 0 |
| `rNpcLedgerList::cItem::cInstitutionOpenData` | A condition that opens the service: a flag. | `MtObject` | 2 |
| `rNpcLedgerList::cItem::cInstitutionOpenData::MyDTI` | The run-time type record of the class; no data. | `MtDTI` | 0 |

### Fields of `rNpcLedgerList`

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x70 | `mArray` | `MtTypedArray<rNpcLedgerList::cItem>` | 32 | The 704 NPCs. |

### Nested types

#### `rNpcLedgerList::MyDTI`

A class of 56 bytes (0x38); bases `MtDTI`.

No data members.

#### `rNpcLedgerList::cItem`

A class of 64 bytes (0x40); bases `MtObject`.

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x8 | `mInstitutionList` | `MtTypedArray<rNpcLedgerList::cItem::cInstitution>` | 32 | The NPC's services (3 for the White Dragon). *(values)* |
| 0x28 | `mNpcId` | `u32` |  | The NPC id that layouts and quests name (`cSetInfoNpc`'s NPC id). *(inferred: the name)* |
| 0x2c | `mClassNameId` | `u32` |  | The message number of the NPC's title (1: "Dragon Force Augmentation"; 0: no title). *(names: ddon-extractor)* |
| 0x30 | `mNameId` | `u32` |  | The message number of the NPC's name. *(names: ddon-extractor)* |
| 0x34 | `mUnitTypeParam` | `u32` |  | A parameter of the unit type. *(inferred: the name)* |
| 0x38 | `mSex` | `u8` |  | The sex: ddon-extractor names 1 male (273 NPCs), 2 female (144), 3 not applicable (139) and 0 none (148). |
| 0x39 | `mJobId` | `u8` |  | The NPC's job (4 Priest for Mysial, 6 Sorcerer for Klaus). *(names: ddon-extractor)* |
| 0x3a | `mFinger` | `u8` |  | The finger pose of the hands. *(inferred: the name)* |
| 0x3b | `mVoiceType` | `u8` |  | The voice set (ddon-extractor: `VOICE_TYPE_N0001` …). |
| 0x3c | `mUnitType` | `u8` |  | The kind of unit the NPC is: ddon-extractor names none (453), pawn (100), human SP (30), enemy (22), the craft stations and more. |

#### `rNpcLedgerList::cItem::MyDTI`

A class of 56 bytes (0x38); bases `MtDTI`.

No data members.

#### `rNpcLedgerList::cItem::cInstitution`

A class of 48 bytes (0x30); bases `MtObject`.

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x8 | `mInstitutionOpenList` | `MtTypedArray<rNpcLedgerList::cItem::cInstitutionOpenData>` | 32 | The conditions that open it. |
| 0x28 | `mInstitutionId` | `u32` |  | The service, a function id: ddon-extractor names 46 treat weakness, 10 arts support, 13 party organisation, 7 inn, 12 grand mission, 4 shop. |
| 0x2c | `mInstitutionParam` | `u32` |  | The service's parameter (a shop or menu number). *(inferred: the name)* |

#### `rNpcLedgerList::cItem::cInstitution::MyDTI`

A class of 56 bytes (0x38); bases `MtDTI`.

No data members.

#### `rNpcLedgerList::cItem::cInstitutionOpenData`

A class of 16 bytes (0x10); bases `MtObject`.

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x8 | `mType` | `u32` |  | The condition kind (ddon-extractor: 1 `INST_TYPE_OPEN`). |
| 0xc | `mFlagNo` | `u32` |  | The flag that opens the service (659, 657). *(inferred: the name)* |

#### `rNpcLedgerList::cItem::cInstitutionOpenData::MyDTI`

A class of 56 bytes (0x38); bases `MtDTI`.

No data members.

### Readers

- `sNpcManager::applyNpcInfo` (`recompilation/src/DD_ONLINE/prog/sNpcManager.cpp`)
- `sNpcManager::createNpcLedgerList` (`recompilation/src/DD_ONLINE/prog/sNpcManager.cpp`)
- `sNpcManager::getFunctionId` (`recompilation/src/DD_ONLINE/prog/sNpcManager.cpp`)
- `sNpcManager::getFunctionOpenData` (`recompilation/src/DD_ONLINE/prog/sNpcManager.cpp`)
- `sNpcManager::getFunctionOpenDataNum` (`recompilation/src/DD_ONLINE/prog/sNpcManager.cpp`)
- `sNpcManager::getFunctionParam` (`recompilation/src/DD_ONLINE/prog/sNpcManager.cpp`)
- `sNpcManager::getJobId` (`recompilation/src/DD_ONLINE/prog/sNpcManager.cpp`)
- `sNpcManager::getNpcClassName` (`recompilation/src/DD_ONLINE/prog/sNpcManager.cpp`)
- `sNpcManager::getNpcName` (`recompilation/src/DD_ONLINE/prog/sNpcManager.cpp`)
- `sNpcManager::getNpcUnitType` (`recompilation/src/DD_ONLINE/prog/sNpcManager.cpp`)
- `sNpcManager::getNpcVoiceType` (`recompilation/src/DD_ONLINE/prog/sNpcManager.cpp`)
- `sNpcManager::isHaveEnableFunction` (`recompilation/src/DD_ONLINE/prog/sNpcManager.cpp`)
- `sNpcManager::isHaveFunction` (`recompilation/src/DD_ONLINE/prog/sNpcManager.cpp`)
- `uControlNpc::setupNpcLedgerParam` (`recompilation/src/DD_ONLINE/prog/uControlNpc.cpp`)
- `uDDOActorModelPl::initCharacterEdit` (`recompilation/src/DD_ONLINE/prog/uDDOActorModelPl.cpp`)

<!-- data-model:generated end -->

### Statistics

<!-- data-model:statistics begin -->
From ddon-extractor's JSON, which only corroborates: its own key names, not DWARF's, and its own decoders (no value of these files is recorded from the reconstruction's own `load`): 704 records in 1 file. The values below are the extractor's reading, which the reconstruction does not confirm: where its decoder slips, they are not the class's values. Generated from the client's files; do not edit by hand.

#### Records per file

| Files | Records | Fewest | Median | Most |
| --- | --- | --- | --- | --- |
| 1 | 704 | 704 | 704 | 704 |

#### Records by path

Each run of digits is `#`.

| Path | Files | Records |
| --- | --- | --- |
| `nativePC/rom/npc/npc_common/etc/npc/*.nll` | 1 | 704 |

#### Field values

| Field | Offset | Values | Distinct | Least | Greatest | Commonest |
| --- | --- | --- | --- | --- | --- | --- |
| `ClassNameId` |  | 704 | 151 | `0` | `150` | `0` (554), `1` (1), `10` (1) |
| `Finger` |  | 704 | 22 | `0` | `27` | `0` (392), `1` (145), `3` (56) |
| `InstitutionList[].FunctionId` |  | 209 | 37 | `3` | `60` | `3` (25), `46` (23), `7` (23) |
| `InstitutionList[].FunctionIdType` |  | 209 | 37 |  |  | `"FUNC_ID_SHOP_GENERAL"` (25), `"FUNC_ID_INN"` (23), `"FUNC_ID_RECOVER_WEAK"` (23) |
| `InstitutionList[].FunctionName.En` |  | 209 | 34 |  |  | `"Shop"` (54), `"Inn"` (23), `"Treat Weakness"` (23) |
| `InstitutionList[].FunctionName.Jp` |  | 209 | 34 |  |  | `"Shop"` (54), `"Inn"` (23), `"Treat Weakness"` (23) |
| `InstitutionList[].FunctionOpenList[].FlagNo` |  | 47 | 19 | `657` | `2477` | `660` (11), `659` (10), `657` (7) |
| `InstitutionList[].FunctionOpenList[].Type` |  | 47 | 2 | `0` | `1` | `1` (46), `0` (1) |
| `InstitutionList[].FunctionOpenList[].TypeName` |  | 47 | 2 |  |  | `"INST_TYPE_OPEN"` (46), `"INST_TYPE_CLOSED"` (1) |
| `InstitutionList[].FunctionParam` |  | 209 | 102 | `1` | `202` | `155` (23), `67` (17), `71` (16) |
| `InstitutionList[].FunctionOpenList` |  | 162 | 1 |  |  | `[]` (162) |
| `JobId` |  | 704 | 11 | `0` | `10` | `0` (390), `1` (143), `3` (66) |
| `JobName.En` |  | 704 | 11 |  |  | `"None"` (390), `"Fighter"` (143), `"Hunter"` (66) |
| `JobName.Jp` |  | 704 | 11 |  |  | `"None"` (390), `"Fighter"` (143), `"Hunter"` (66) |
| `NameId` |  | 704 | 704 | `0` | `703` | `0` (1), `1` (1), `10` (1) |
| `NpcClassName.En` |  | 704 | 61 |  |  | `"(No Title)"` (554), `"Adventure Organizer"` (16), `"Inn / Arts Support"` (16) |
| `NpcClassName.Jp` |  | 704 | 61 |  |  | `"(No Title)"` (554), `"Adventure Organizer"` (16), `"Inn / Arts Support"` (16) |
| `NpcId` |  | 704 | 704 | `0` | `9012` (共闘セット用NPC *(JP)*) | `0` (1), `1` (The White Dragon) (1), `10` (Theodor) (1) |
| `NpcName.En` |  | 704 | 659 |  |  | `"Arisen Corps Regimental Soldier"` (13), `"Lifeless Villager"` (5), `""` (4) |
| `NpcName.Jp` |  | 704 | 659 |  |  | `"Arisen Corps Regimental Soldier"` (13), `"Lifeless Villager"` (5), `""` (4) |
| `Sex` |  | 704 | 4 | `0` | `3` | `1` (273), `0` (148), `2` (144) |
| `SexType` |  | 704 | 4 |  |  | `"SEX_MALE"` (273), `"SEX_NONE"` (148), `"SEX_FEMALE"` (144) |
| `UnitType` |  | 704 | 18 | `0` | `19` | `0` (453), `6` (100), `2` (30) |
| `UnitTypeName` |  | 704 | 18 |  |  | `"UNIT_TYPE_NONE"` (453), `"UNIT_TYPE_PAWN"` (100), `"UNIT_TYPE_HUMAN_SP"` (30) |
| `UnitTypeParam` |  | 704 | 109 | `0` | `88112` | `0` (555), `65792` (11), `1` (4) |
| `VoiceType` |  | 704 | 76 | `0` | `98` | `34` (173), `0` (124), `2` (48) |
| `VoiceTypeName` |  | 704 | 76 |  |  | `"VOICE_TYPE_PAWN_0"` (173), `"VOICE_TYPE_NONE"` (124), `"VOICE_TYPE_M_02_0"` (48) |
| `InstitutionList` |  | 554 | 1 |  |  | `[]` (554) |

The names come from the game's message files (`npc_name.gmd`), joined to the ids as the [name index](../../names/index.md) describes.

#### Classes the extractor names

| Class | Objects |
| --- | --- |
| `NpcLedgerListItem` | 704 |
| `NpcLedgerListItemInstitution` | 209 |
| `NpcLedgerListItemInstitutionOpenData` | 47 |

#### Decoded sample

The hand-written [Sample values](#sample-values) section shows `nativePC/rom/npc/npc_common/etc/npc/npc.nll`.

<!-- data-model:statistics end -->

## References

| Direction | Class | Kind |
| --- | --- | --- |
| loaded or held by | [rArchive](../archive-and-container/rArchive.md) | inner: archive entry, loaded by the harness |

## Sample files

| File | Bytes | Folder |
| --- | --- | --- |
| `nativePC/rom/npc/npc_common/etc/npc/npc.nll` | 20,496 | `npc/npc_common/etc/npc` |
| `npc/npc_common.arc:etc\npc\npc` | 6,152 packed, 20,496 unpacked | `npc` |

**See also:** how the game uses this class in [NPCs and dialogue](../../../explanation/features/npcs.md).

One file as a JSON document of the client's text dump, with the names the client's own tables give its ids and enum values beside them: [`client/02030004-v2/npc/npc_common/etc/npc/npc.nll.json`](/client/02030004-v2/npc/npc_common/etc/npc/npc.nll.json).
