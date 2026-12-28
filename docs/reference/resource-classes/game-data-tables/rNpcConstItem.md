---
status: reconstructed
---

# rNpcConstItem

A list of tag and offset pairs for NPCs, one file in the shared NPC data *(the purpose is [inferred](../../glossary.md#inferred) from the member and file names only: what `mMTag` tags and what `mOffset` offsets is not in [DWARF](../../glossary.md#dwarf))*.

## At a glance

| | |
| --- | --- |
| Extension | `.nci` |
| Version | `u32` at 0x0 = 2 (`getDataVersion()`, `cNpcConstItem::DATA_VERSION`) |
| [DTI](../../glossary.md#dti) id | `0x1d572fed` |
| [Base chain](../../glossary.md#base-chain) | `rNpcConstItem : rTbl2<cNpcConstItem> : rTbl2Base : cResource : MtObject` |
| Category | [Game data tables](index.md) |
| Header | [`recompilation/src/DD_ONLINE/prog/rNpcConstItem.h`](/recompilation/src/DD_ONLINE/prog/rNpcConstItem.h) |

## Status

| | |
| --- | --- |
| In scope | yes: no whole-root line in the format [census](../../glossary.md#census) |
| Files | 1 loose file; 1 archive entry, with a loose twin |
| [Load and save](../../glossary.md#load-and-save) code | load: out-of-line; save: absent |
| Load | 1 of 1 file |
| Save | own 0; derived 1 of 1 [round trips](../../glossary.md#round-trip) |
| [Status](../../glossary.md#whole) | whole |

## Inner workings

The [rTbl2 layout](../../formats/rtbl2.md): `rTbl2<cNpcConstItem>::load` (0x1a9e460), the default `loadCore` (0x1a9e570), then `rNpcConstItem::loadData` (0x6a9720) per record, which reads each field with `nDDOIO::readData` at its DWARF width, 8 bytes on disk (`npcConstItem.nci`: 26 records, 216 bytes):

| Field | Type | Offset in `cNpcConstItem` |
| --- | --- | --- |
| `mMTag` | `u32` | 0x8 |
| `mOffset` | `u32` | 0xc |

No `save` of its own; the reconstruction's derived save inverts `loadData`.

## Sample values

`nativePC/rom/npc/npc_common/etc/npc/npcConstItem.nci` (216 bytes): 26 records of `cNpcConstItem` (16 bytes), the first 5 shown. Decoded by the reconstruction's load (the [harness](../../glossary.md#harness)'s field dump).

| `mMTag` | `mOffset` |
| --- | --- |
| 0 | 0 |
| 594 | 1 |
| 595 | 1 |
| 596 | 7 |
| 597 | 1 |

[ddon-extractor](../../glossary.md#ddon-extractor)'s JSON agrees on all 52 values compared.

## Data model

26 [`cNpcConstItem`](../../data-classes/game-data-tables/cNpcConstItem.md) pairs of a weapon model tag and an offset, in the shared NPC data. The tags fall in the range of [rWeaponResTable](rWeaponResTable.md)'s `mMTag`; what the offset selects is not traced.

<!-- data-model:generated begin -->
The classes `rNpcConstItem` holds its data in: 2 types with 2 fields; of the types, its own code names 2 directly. Generated from the reconstruction's layout records; the *Meaning* and *Places* cells and the text outside this block are written by hand, the rest is not edited by hand.

```mermaid
--8<-- "diagrams/data-model-rNpcConstItem.mmd"
```

Green: game classes, the resource class and the classes its data is held in; blue: the MT framework; amber: the other resources a member names. A hollow arrow points from a class to its base; a filled diamond marks a member the class holds by value, a plain arrow a pointer member (the members' names on the arrow); a dashed arrow a kind the class's own code creates.

### The kinds of data

| Kind | Places | Bases | Fields |
| --- | --- | --- | --- |
| [`cNpcConstItem`](../../data-classes/game-data-tables/cNpcConstItem.md) | 26 pairs in the shared NPC data. | `MtObject` | 2 |
| `rNpcConstItem::MyDTI` | None: the class's run-time type record (MT framework). | `MtDTI` | 0 |

### Fields of `rNpcConstItem`

No data members.

### Nested types

#### `rNpcConstItem::MyDTI`

A class of 56 bytes (0x38); bases `MtDTI`.

No data members.

### Types reached

| Type | Fields | Size | Page |
| --- | --- | --- | --- |
| `cNpcConstItem` | 2 | 16 | [`cNpcConstItem`](../../data-classes/game-data-tables/cNpcConstItem.md) |

### Readers

- `sEventManager::setTagIdHaveOM` (`recompilation/src/DD_ONLINE/prog/sEventManager.cpp`)
- `sNpcManager::createResource` (`recompilation/src/DD_ONLINE/prog/sNpcManager.cpp`)
- `sNpcManager::getNpcConstItem` (`recompilation/src/DD_ONLINE/prog/sNpcManager.cpp`)
- the reconstruction's [derived save](../../glossary.md#derived-save) of `rNpcConstItem`, which the export leaves out
- `uWeapon::createWeaponModel` (`recompilation/src/DD_ONLINE/prog/uWeapon.cpp`)
- `uWeapon::getNpcItemArcTag` (`recompilation/src/DD_ONLINE/prog/uWeapon.cpp`)

<!-- data-model:generated end -->

### Statistics

<!-- data-model:statistics begin -->
From the reconstruction's own `load`, run over the client's files: 26 records of `cNpcConstItem` in 1 file. Generated from the client's files; do not edit by hand.

ddon-extractor's JSON agrees on all 52 values compared in 1 file.

#### Records per file

| Files | Records | Fewest | Median | Most |
| --- | --- | --- | --- | --- |
| 1 | 26 | 26 | 26 | 26 |

#### Records by path

Each run of digits is `#`.

| Path | Files | Records |
| --- | --- | --- |
| `nativePC/rom/npc/npc_common/etc/npc/*.nci` | 1 | 26 |

#### Field values

| Field | Offset | Values | Distinct | Least | Greatest | Commonest |
| --- | --- | --- | --- | --- | --- | --- |
| `mMTag` | 0x8 | 26 | 20 | `0` | `1089` | `1089` (3), `615` (3), `618` (3) |
| `mOffset` | 0xc | 26 | 12 | `0` | `11` | `1` (13), `2` (3), `0` (1) |

#### Decoded sample

The hand-written [Sample values](#sample-values) section shows `nativePC/rom/npc/npc_common/etc/npc/npcConstItem.nci`.

<!-- data-model:statistics end -->

## References

| Direction | Class | Kind |
| --- | --- | --- |
| loaded or held by | [rArchive](../archive-and-container/rArchive.md) | contains: 1 entry in [ARCC](../../glossary.md#arcc) tables |

## Algorithms

The [rTbl2](../../glossary.md#rtbl2) family row ([rTbl2](../../formats/rtbl2.md)); the same on PC and PS4.

## Sample files

| File | Bytes | Folder |
| --- | --- | --- |
| `nativePC/rom/npc/npc_common/etc/npc/npcConstItem.nci` | 216 | `npc/npc_common/etc/npc` |
| `npc/npc_common.arc:etc\npc\npcConstItem` | 96 packed, 216 unpacked | `npc` |

**See also:** how the game uses this class in [Items, equipment and crafting](../../../explanation/features/items.md) and [NPCs and dialogue](../../../explanation/features/npcs.md).

One file as a JSON document of the client's text dump, with the names the client's own tables give its ids and enum values beside them: [`client/02030004-v2/npc/npc_common/etc/npc/npcConstItem.nci.json`](/client/02030004-v2/npc/npc_common/etc/npc/npcConstItem.nci.json).
