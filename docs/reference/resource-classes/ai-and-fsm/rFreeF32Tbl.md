---
status: reconstructed
---

# rFreeF32Tbl

A free-form table of tagged float values, kept as one block in memory: [pawn](../../glossary.md#pawn) information and the weather's settings use it *([inferred](../../glossary.md#inferred) from the layout and the file names `pw_info` and `weather_info`)*.

## At a glance

| | |
| --- | --- |
| Extension | `.f2p` |
| Version | 2 (`DATA_VERSION`): `u32` at 0x0 (`stHeader::Version`); 2 in 2 of 2 files |
| [DTI](../../glossary.md#dti) id | `0x239a4d3f` |
| [Base chain](../../glossary.md#base-chain) | `rFreeF32Tbl : cResource : MtObject` |
| Category | [AI and FSM](index.md) |
| Header | [`recompilation/src/DD_ONLINE/prog/rFreeF32Tbl.h`](/recompilation/src/DD_ONLINE/prog/rFreeF32Tbl.h) |

## Status

| | |
| --- | --- |
| In scope | yes: no whole-root line in the format [census](../../glossary.md#census) |
| Files | 2 loose; 2 archive entries, each with a loose twin |
| [Load and save](../../glossary.md#load-and-save) code | load: out-of-line; save: absent |
| Load | 2 of 2 files |
| Save | own 0; derived 2 of 2 [round trips](../../glossary.md#round-trip) |
| [Status](../../glossary.md#whole) | whole |

## Inner workings

`rFreeF32Tbl::load` (0x679780) allocates one block of the stream's length and points `mpHeader` (0x70) at it. It reads the 8-byte `stHeader` (`HEADER_SIZE`): `Version` (must be 2, or the block is freed) and `TagNum`. It then reads the rest of the file straight after it as `TagNum` `stTag` records (`Tag`, `Type`, and `pVal`, an offset in the file) followed by the values, and turns each `pVal` into a pointer by adding the block's base address. The class has no `save`; the [round trip](../../glossary.md#round-trip) uses the reconstruction's derived save.

## Data model

A table of named float values: each tag names a value and its type. The two files are read: `weather/scr/sky/weather_info.f2p` holds three tags, each of kind 1 and pointing at one float (0.25, 1.0 and 1.35), and `game_common/pw/pw_info.f2p` holds the [pawns](../../glossary.md#pawn)' values, with tags of kinds 1 and 4. Each tag is a 32-bit number, and no instruction of the PS4 client carries any of the tags checked as a constant, so the names they stand for are still open.

<!-- data-model:generated begin -->
The classes `rFreeF32Tbl` holds its data in: 3 types with 6 fields; of the types, its own code names 1 directly. Generated from the reconstruction's layout records; the *Meaning* and *Places* cells and the text outside this block are written by hand, the rest is not edited by hand.

```mermaid
--8<-- "diagrams/data-model-rFreeF32Tbl.mmd"
```

Green: game classes, the resource class and the classes its data is held in; blue: the MT framework; amber: the other resources a member names. A hollow arrow points from a class to its base; a filled diamond marks a member the class holds by value, a plain arrow a pointer member (the members' names on the arrow); a dashed arrow a kind the class's own code creates.

### The kinds of data

| Kind | Places | Bases | Fields |
| --- | --- | --- | --- |
| `rFreeF32Tbl::MyDTI` | The run-time type record; no data. | `MtDTI` | 0 |

### Fields of `rFreeF32Tbl`

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x70 | `mpHeader` | `rFreeF32Tbl::stHeader*` |  | The file as loaded: a header and its tagged values. *(inferred: the type)* |

### Nested types

#### `rFreeF32Tbl::MyDTI`

A class of 56 bytes (0x38); bases `MtDTI`.

No data members.

#### `rFreeF32Tbl::stHeader`

A struct of 24 bytes (0x18); no base.

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x0 | `Version` | `u32` |  | The format version. |
| 0x4 | `TagNum` | `u32` |  | The number of tags in `Tags`. |
| 0x8 | `Tags` | `rFreeF32Tbl::stTag[1]` | 16 | The tagged values; DWARF gives the array one element, and the file holds `TagNum`. *(inferred: the count field)* |

#### `rFreeF32Tbl::stTag`

A struct of 16 bytes (0x10); no base.

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x0 | `Tag` | `u32` |  | The tag that names the value (a hash or id). *(inferred: the name)* |
| 0x4 | `Type` | `u32` |  | The value's type. *(inferred: the name)* |
| 0x8 | `pVal` | `f32*` |  | The float values of the tag. *(inferred: the name and type `f32*`)* |

### Readers

- `sAIPawnSys::getPawnPrmF32` (`recompilation/src/DD_ONLINE/prog/sAIPawnSys.cpp`)
- `sAIPawnSys::getPawnPrmVec3` (`recompilation/src/DD_ONLINE/prog/sAIPawnSys.cpp`)
- `sAIPawnSys::getPawnPrmVec4` (`recompilation/src/DD_ONLINE/prog/sAIPawnSys.cpp`)
- `sAIPawnSys::initGame` (`recompilation/src/DD_ONLINE/prog/sAIPawnSys.cpp`)
- `sWeatherManager::loadWeatherInfoTbl` (`recompilation/src/DD_ONLINE/prog/sWeatherManager.cpp`)
- `sWeatherManager::updateWeatherParamHemiLightBlend` (`recompilation/src/DD_ONLINE/prog/sWeatherManager.cpp`)
- the reconstruction's [derived save](../../glossary.md#derived-save) of `rFreeF32Tbl`, which the export leaves out

<!-- data-model:generated end -->

### Statistics

<!-- data-model:statistics begin -->
No value source: the reconstruction's own `load` ran over 2 files of this class, and no value of them is recorded; ddon-extractor's JSON has none of them. Generated from the client's files; do not edit by hand.

<!-- data-model:statistics end -->

## References

| Direction | Class | Kind |
| --- | --- | --- |
| loaded or held by | [rArchive](../archive-and-container/rArchive.md) | inner: archive entries, 2 loaded by the [harness](../../glossary.md#harness) |

## Sample files

| File | Bytes | Folder |
| --- | --- | --- |
| `nativePC/rom/game_common/pw/pw_info.f2p` | 1,592 | `game_common/pw` |
| `nativePC/rom/weather/scr/sky/weather_info.f2p` | 56 | `weather/scr/sky` |
| `weather.arc:scr\sky\weather_info` | 56 packed, 56 unpacked | `.` |

One file as a JSON document of the client's text dump, with the names the client's own tables give its ids and enum values beside them: [`client/02030004-v2/game_common/pw/pw_info.f2p.json`](/client/02030004-v2/game_common/pw/pw_info.f2p.json).
