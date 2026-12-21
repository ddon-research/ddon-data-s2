---
status: reconstructed
---

# rOccluder

Occlusion quads for a room or field part: four corners each, with active and enable flags, which the renderer uses to skip what they hide *(the framework's class; [inferred](../../glossary.md#inferred) from the name and the members of `rOccluder::cQuad`)*.

## At a glance

| | |
| --- | --- |
| Extension | `.occ` |
| Version | `DATA_VERSION` 3411 (`u16` at 0x4, after a `u32` `HEADER_MAGIC`) |
| [DTI](../../glossary.md#dti) id | `0x6a5cdd23` |
| [Base chain](../../glossary.md#base-chain) | `rOccluder : cResource : MtObject` |
| Category | [Stage and map](index.md) |
| Header | [`recompilation/src/XFramework/rOccluder.h`](/recompilation/src/XFramework/rOccluder.h) |

## Status

| | |
| --- | --- |
| In scope | yes: no whole-root line in the format [census](../../glossary.md#census) |
| Files | 46 loose files; 46 archive entries |
| [Load and save](../../glossary.md#load-and-save) code | load: out-of-line; save: out-of-line |
| Load | 46 of 46 files |
| Save | own 46 of 46 |
| [Status](../../glossary.md#whole) | whole |

## Inner workings

`rOccluder::load` (0x11dd430, a [recorded body](../../glossary.md#recorded-body)) reads the stream directly:

1. `HEADER`, 8 bytes: `u32` `magic` (`HEADER_MAGIC`), `u16` `version` (3411), `u16` `dummy`.
2. `mOccluderCount`, a `u32`; the load allocates that many `cQuad`.
3. Per quad: its four corners (`mQuad[4]`) and its flags `mActive` and `mEnable`.

`rOccluder::save` (0x11dd350, a recorded body) writes the same.

## Data model

An occluder is a set of quads, each four corners of a surface (a wall, a hill) that hides what is behind it, so the renderer can skip drawing it. The names show this much; no file of it is decoded here.

<!-- data-model:generated begin -->
The classes `rOccluder` holds its data in: 3 types with 3 fields; of the types, its own code names 3 directly. Generated from the reconstruction's layout records; the *Meaning* and *Places* cells and the text outside this block are written by hand, the rest is not edited by hand.

```mermaid
--8<-- "diagrams/data-model-rOccluder.mmd"
```

Green: game classes, the resource class and the classes its data is held in; blue: the MT framework; amber: the other resources a member names. A hollow arrow points from a class to its base; a filled diamond marks a member the class holds by value, a plain arrow a pointer member (the members' names on the arrow); a dashed arrow a kind the class's own code creates.

### The kinds of data

| Kind | Places | Bases | Fields |
| --- | --- | --- | --- |
| `rOccluder::MyDTI` | No file data: the class's run-time type descriptor (`MtDTI`), which creates and names its instances. | `MtDTI` | 0 |
| `rOccluder::cQuad` | One occluder quad: four corners of a surface that hides what lies behind it from drawing. | `MtObject` | 3 |
| `rOccluder::cQuad::MyDTI` | No file data: the class's run-time type descriptor (`MtDTI`), which creates and names its instances. | `MtDTI` | 0 |

### Fields of `rOccluder`

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x70 | `mOccluderCount` | `u32` |  | How many quads. |
| 0x78 | `mpOccluder` | `rOccluder::cQuad*` |  | The quads. |

### Nested types

#### `rOccluder::MyDTI`

A class of 56 bytes (0x38); bases `MtDTI`.

No data members.

#### `rOccluder::cQuad`

A class of 96 bytes (0x60); bases `MtObject`.

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x10 | `mQuad` | `MtVector3[4]` | 64 | The four corners. |
| 0x50 | `mActive` | `bool` |  | The quad is active *(inferred: the name)*. |
| 0x51 | `mEnable` | `bool` |  | The quad is enabled *(inferred: the name)*. |

#### `rOccluder::cQuad::MyDTI`

A class of 56 bytes (0x38); bases `MtDTI`.

No data members.

### Readers

- `sOccluder::setResource` (`recompilation/src/XFramework/sOccluder.cpp`)
- `sOccluderEx::partsFinal` (`recompilation/src/DD_ONLINE/prog/sOccluderExt.cpp`)
- `sOccluderEx::stageFinal` (`recompilation/src/DD_ONLINE/prog/sOccluderExt.cpp`)

<!-- data-model:generated end -->

### Statistics

<!-- data-model:statistics begin -->
No value source: the reconstruction's own `load` ran over 46 files of this class, and no value of them is recorded; ddon-extractor's JSON has none of them. Generated from the client's files; do not edit by hand.

<!-- data-model:statistics end -->

## References

| Direction | Class | Kind |
| --- | --- | --- |
| held by | [rOccluderEx](rOccluderEx.md) | 46 paths in 17 of 17 sampled files; inner resource (46 on the [harness](../../glossary.md#harness)) |
| held by | [rStageInfo](rStageInfo.md) | inner resource (46 on the harness) |
| held by | [rArchive](../archive-and-container/rArchive.md) | entries of the `stage/*.arc` archives |

## Sample files

| File | Bytes | Folder |
| --- | --- | --- |
| `nativePC/rom/stage/st0200/st0200/scr/lb/lb000/etc/lb000_occ00_0.occ` | 12 | `stage/st0200/st0200/scr/lb/lb000/etc` |
| `nativePC/rom/stage/st0411/st0411/scr/rm/rm111/etc/rm111_occ00_3.occ` | 142 | `stage/st0411/st0411/scr/rm/rm111/etc` |
| `stage/st0200/st0200.arc:scr\lb\lb000\etc\lb000_occ00_0` | 16 packed, 12 unpacked | `nativePC/rom/stage/st0200` |

One file as a JSON document of the client's text dump, with the names the client's own tables give its ids and enum values beside them: [`client/02030004-v2/stage/st0200/st0200/scr/lb/lb000/etc/lb000_occ00_0.occ.json`](/client/02030004-v2/stage/st0200/st0200/scr/lb/lb000/etc/lb000_occ00_0.occ.json).
