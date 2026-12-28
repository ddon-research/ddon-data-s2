---
status: reconstructed
---

# rPartnerPawnTalk

What a partner [pawn](../../glossary.md#pawn) says in the player's room: lists of talks, each entry a talk number and a type *([inferred](../../glossary.md#inferred) from the members and the file `MyRoom/etc/npc/PartnerPawnTalk.ppt`)*.

## At a glance

| | |
| --- | --- |
| Extension | `.ppt` |
| Version | 1 (`DATA_VERSION`): `u32` at 0x4 after the magic `ppt\0` (0x747070); 1 in the one file |
| [DTI](../../glossary.md#dti) id | `0x1484a7fb` |
| [Base chain](../../glossary.md#base-chain) | `rPartnerPawnTalk : cResource : MtObject` |
| Category | [Game data (other)](index.md) |
| Header | [`recompilation/src/DD_ONLINE/prog/rPartnerPawnTalk.h`](/recompilation/src/DD_ONLINE/prog/rPartnerPawnTalk.h) |

## Status

| | |
| --- | --- |
| In scope | yes: the host translates the PC layout at staging (32-bit declared sizes, `pc32`) |
| Files | 1 loose; 1 archive entry, with a loose twin |
| [Load and save](../../glossary.md#load-and-save) code | load: out-of-line; save: out-of-line |
| Load | 1 of 1 file |
| Save | own 1 of 1 |
| [Status](../../glossary.md#whole) | whole |

## Inner workings

`rPartnerPawnTalk::load` (0x6b41c0, a [recorded body](../../glossary.md#recorded-body)) reads the magic and the version (either wrong returns false), then the list count and the block size. It allocates the block (16-byte aligned), places the `InfoBinary` headers at its start and, for each list, reads its talk count and that many `TalkDataBinary` (`mTalk`, `mType`, `u16` each) into the block after them, each group aligned to 16 bytes, and sets the list's `mpTalkList` and `mTalkListNum`. It keeps the block as `mpArray` with `mArrayNum`.

`rPartnerPawnTalk::save` (0x6b4400) writes the magic, the version, the count, the block size it computes the same way (header size and each list, each rounded up to 16), then each list's count and entries.

## Sample values

`nativePC/rom/MyRoom/etc/npc/PartnerPawnTalk.ppt` (676 bytes): 6 records in the extractor's `PartnerPawnTalk` list, the first 5 shown. Decoded by [ddon-extractor](../../glossary.md#ddon-extractor)'s JSON export: the [harness](../../glossary.md#harness)'s field dump does not cover this file, so the columns are the extractor's names, not the layout's members.

| `TalkList` |
| --- |
| [12 entries] |
| [18 entries] |
| [24 entries] |
| [30 entries] |
| [35 entries] |

## Data model

The lines a partner pawn says in the player's room: 6 sets of lines, each line a message number and its kind (ddon-extractor's names: a greeting, a talk).

<!-- data-model:generated begin -->
The classes `rPartnerPawnTalk` holds its data in: 5 types with 4 fields; of the types, its own code names 5 directly. Generated from the reconstruction's layout records; the *Meaning* and *Places* cells and the text outside this block are written by hand, the rest is not edited by hand.

```mermaid
--8<-- "diagrams/data-model-rPartnerPawnTalk.mmd"
```

Green: game classes, the resource class and the classes its data is held in; blue: the MT framework; amber: the other resources a member names. A hollow arrow points from a class to its base; a filled diamond marks a member the class holds by value, a plain arrow a pointer member (the members' names on the arrow); a dashed arrow a kind the class's own code creates.

### The kinds of data

| Kind | Places | Bases | Fields |
| --- | --- | --- | --- |
| `rPartnerPawnTalk::InfoBinary` | The lines of one partner pawn's talk: 6 in `PartnerPawnTalk.ppt`. | `MtObject` | 2 |
| `rPartnerPawnTalk::InfoBinary::MyDTI` | The run-time type record of the class; no data. | `MtDTI` | 0 |
| `rPartnerPawnTalk::InfoBinary::TalkDataBinary` | One line: a message and its kind. | `MtObject` | 2 |
| `rPartnerPawnTalk::InfoBinary::TalkDataBinary::MyDTI` | The run-time type record of the class; no data. | `MtDTI` | 0 |
| `rPartnerPawnTalk::MyDTI` | The run-time type record of the class; no data. | `MtDTI` | 0 |

### Fields of `rPartnerPawnTalk`

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x70 | `mpArray` | `rPartnerPawnTalk::InfoBinary*` |  | The 6 talk sets. |
| 0x78 | `mArrayNum` | `u32` |  | The number of sets. |

### Nested types

#### `rPartnerPawnTalk::InfoBinary`

A class of 24 bytes (0x18); bases `MtObject`.

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x8 | `mpTalkList` | `rPartnerPawnTalk::InfoBinary::TalkDataBinary*` |  | The set's lines (12, 18, 24 …). *(values)* |
| 0x10 | `mTalkListNum` | `u32` |  | The number of lines. |

#### `rPartnerPawnTalk::InfoBinary::MyDTI`

A class of 56 bytes (0x38); bases `MtDTI`.

No data members.

#### `rPartnerPawnTalk::InfoBinary::TalkDataBinary`

A class of 16 bytes (0x10); bases `MtObject`.

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x8 | `mTalk` | `u16` |  | The message number of the line. *(inferred: the name)* |
| 0xa | `mType` | `u16` |  | The line's kind: ddon-extractor names 0 greeting and 1 talk. |

#### `rPartnerPawnTalk::InfoBinary::TalkDataBinary::MyDTI`

A class of 56 bytes (0x38); bases `MtDTI`.

No data members.

#### `rPartnerPawnTalk::MyDTI`

A class of 56 bytes (0x38); bases `MtDTI`.

No data members.

### Readers

- `cpPartnerPawn::moveInit` (`recompilation/src/DD_ONLINE/prog/cpPartnerPawn.cpp`)

<!-- data-model:generated end -->

### Statistics

<!-- data-model:statistics begin -->
From ddon-extractor's JSON, which only corroborates: its own key names, not DWARF's, and its own decoders (no value of these files is recorded from the reconstruction's own `load`): 6 records in 1 file. The values below are the extractor's reading, which the reconstruction does not confirm: where its decoder slips, they are not the class's values. Generated from the client's files; do not edit by hand.

#### Records per file

| Files | Records | Fewest | Median | Most |
| --- | --- | --- | --- | --- |
| 1 | 6 | 6 | 6 | 6 |

#### Records by path

Each run of digits is `#`.

| Path | Files | Records |
| --- | --- | --- |
| `nativePC/rom/MyRoom/etc/npc/*.ppt` | 1 | 6 |

#### Field values

| Field | Offset | Values | Distinct | Least | Greatest | Commonest |
| --- | --- | --- | --- | --- | --- | --- |
| `TalkList[].Talk` |  | 159 | 40 | `13` | `59` | `13` (6), `14` (6), `18` (6) |
| `TalkList[].Type` |  | 159 | 2 | `0` | `1` | `1` (132), `0` (27) |
| `TalkList[].TypeName` |  | 159 | 2 |  |  | `"TYPE_TALK"` (132), `"TYPE_GREETING"` (27) |

#### Classes the extractor names

| Class | Objects |
| --- | --- |
| `PartnerPawnTalkInfo` | 6 |
| `PartnerPawnTalkInfoData` | 159 |

#### Decoded sample

The hand-written [Sample values](#sample-values) section shows `nativePC/rom/MyRoom/etc/npc/PartnerPawnTalk.ppt`.

<!-- data-model:statistics end -->

## References

| Direction | Class | Kind |
| --- | --- | --- |
| loaded or held by | [rArchive](../archive-and-container/rArchive.md) | inner: archive entry, loaded by the harness |

## Layout differences

The declared block size counts the PC's `InfoBinary`, which holds a 32-bit pointer; the PS4's is wider. The host rewrites the size at staging with `pc32` ([PS4 and PC layouts](../../../explanation/resources/ps4-and-pc.md)) *(inferred from the [census](../../glossary.md#census)'s verdict, 32-bit declared sizes)*.

## Sample files

| File | Bytes | Folder |
| --- | --- | --- |
| `nativePC/rom/MyRoom/etc/npc/PartnerPawnTalk.ppt` | 676 | `MyRoom/etc/npc` |
| `MyRoom.arc:etc\npc\PartnerPawnTalk` | 128 packed, 676 unpacked | `.` |

**See also:** how the game uses this class in [Pawns](../../../explanation/features/pawns.md).

One file as a JSON document of the client's text dump, with the names the client's own tables give its ids and enum values beside them: [`client/02030004-v2/MyRoom/etc/npc/PartnerPawnTalk.ppt.json`](/client/02030004-v2/MyRoom/etc/npc/PartnerPawnTalk.ppt.json).
