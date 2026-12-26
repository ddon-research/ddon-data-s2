---
status: reconstructed
---

# rVfxLightInfluence

The one table of how much the scene's light influences visual effects: per entry a light intensity, custom values and two environment values *([inferred](../../glossary.md#inferred) from the record fields `mLightIntensity`, `mCustom1` to `mCustom6`, `mEnv1`, `mEnv2` and the file name `vfxlightinf`)*.

## At a glance

| | |
| --- | --- |
| Extension | `.eli` |
| Version | 3 (`u32` at 0x0, the [rTbl2](../../glossary.md#rtbl2) version; `getDataVersion` returns 3) |
| [DTI](../../glossary.md#dti) id | `0x1da085fe` |
| [Base chain](../../glossary.md#base-chain) | `rVfxLightInfluence : rTbl2Base : cResource : MtObject` |
| Category | [Effect](index.md) |
| Header | [`recompilation/src/DD_ONLINE/prog/sEffectExt.h`](/recompilation/src/DD_ONLINE/prog/sEffectExt.h) (declared beside `sEffectExt`) |

## Status

| | |
| --- | --- |
| In scope | yes: no whole-root line in the format [census](../../glossary.md#census) |
| Files | 1 loose file; 1 archive entry |
| [Load and save](../../glossary.md#load-and-save) code | load: out-of-line; save: absent (only `cResource::save`) |
| Load | 1 of 1 file |
| Save | derived 1 of 1 (an inverted derived save) |
| [Status](../../glossary.md#whole) | whole |

## Inner workings

An [rTbl2](../../formats/rtbl2.md) table of `cVfxLightInfluence` records, read by `rTbl2<cVfxLightInfluence>::load` (0x1ac38d0) and `loadCore` (0x1ac39e0). `rVfxLightInfluence::loadData` (0x778b00) reads per record `mLightIntensity`, `mCustom1`, `mCustom2`, `mCustom3`, `mCustom4`, `mCustom6`, `mEnv1` and `mEnv2`, all `f32`, which is every field [DWARF](../../glossary.md#dwarf) gives `cVfxLightInfluence` (it has no `mCustom5`). The file holds 16 records (`u32` at 0x4).

## Sample values

`nativePC/rom/effect_common/effect/vfxlightinf.eli` (520 bytes): 16 records of `cVfxLightInfluence` (40 bytes), the first 5 shown. Decoded by the reconstruction's load (the [harness](../../glossary.md#harness)'s field dump).

| `mLightIntensity` | `mCustom1` | `mCustom2` | `mCustom3` | `mCustom4` | `mCustom6` | `mEnv1` | `mEnv2` |
| --- | --- | --- | --- | --- | --- | --- | --- |
| 5 | 0.07 | 0.1 | 1 | 0.04 | 0.05 | 0.85 | 0.4 |
| 5 | 0.08 | 0.12 | 1 | 0.06 | 0.06 | 0.9 | 0.4 |
| 4 | 0.08 | 0.12 | 0.95 | 0.07 | 0.06 | 0.8 | 0.4 |
| 3 | 0.09 | 0.15 | 0.93 | 0.08 | 0.07 | 0.7 | 0.37 |
| 2 | 0.13 | 0.2 | 0.93 | 0.1 | 0.1 | 0.6 | 0.3 |

[ddon-extractor](../../glossary.md#ddon-extractor)'s JSON agrees on all 128 values compared.

## Data model

`vfxlightinf.eli` says how strongly the scene's light acts on visual effects: 16 steps, each a light intensity (0 to 5) with five custom values and two environment values. What the custom and environment values scale is not in the evidence.

<!-- data-model:generated begin -->
The classes `rVfxLightInfluence` holds its data in: 2 types with 8 fields; of the types, its own code names 2 directly. Generated from the reconstruction's layout records; the *Meaning* and *Places* cells and the text outside this block are written by hand, the rest is not edited by hand.

```mermaid
--8<-- "diagrams/data-model-rVfxLightInfluence.mmd"
```

Green: game classes, the resource class and the classes its data is held in; blue: the MT framework; amber: the other resources a member names. A hollow arrow points from a class to its base; a filled diamond marks a member the class holds by value, a plain arrow a pointer member (the members' names on the arrow); a dashed arrow a kind the class's own code creates.

### The kinds of data

| Kind | Places | Bases | Fields |
| --- | --- | --- | --- |
| [`cVfxLightInfluence`](../../data-classes/effect/cVfxLightInfluence.md) | One step of how strongly the scene's light acts on effects: a light intensity with its custom and environment values; 16 in the one file. | `MtObject` | 8 |
| `rVfxLightInfluence::MyDTI` | The class's run-time type record ([DTI](../../glossary.md#dti)); it holds no data. | `MtDTI` | 0 |

### Fields of `rVfxLightInfluence`

No data members.

### Nested types

#### `rVfxLightInfluence::MyDTI`

A class of 56 bytes (0x38); bases `MtDTI`.

No data members.

### Types reached

| Type | Fields | Size | Page |
| --- | --- | --- | --- |
| `cVfxLightInfluence` | 8 | 40 | [`cVfxLightInfluence`](../../data-classes/effect/cVfxLightInfluence.md) |

### Readers

- `sEffectExt::getCommonELI` (`recompilation/src/DD_ONLINE/prog/sEffectExt.cpp`)
- the reconstruction's [derived save](../../glossary.md#derived-save) of `rVfxLightInfluence`, which the export leaves out
- `uEffectExt::setupLightInf` (`recompilation/src/DD_ONLINE/prog/uEffectExt.cpp`)

<!-- data-model:generated end -->

### Statistics

<!-- data-model:statistics begin -->
From the reconstruction's own `load`, run over the client's files: 16 records of `cVfxLightInfluence` in 1 file. Generated from the client's files; do not edit by hand.

ddon-extractor's JSON agrees on all 128 values compared in 1 file.

#### Records per file

| Files | Records | Fewest | Median | Most |
| --- | --- | --- | --- | --- |
| 1 | 16 | 16 | 16 | 16 |

#### Records by path

Each run of digits is `#`.

| Path | Files | Records |
| --- | --- | --- |
| `nativePC/rom/effect_common/effect/*.eli` | 1 | 16 |

#### Field values

| Field | Offset | Values | Distinct | Least | Greatest | Commonest |
| --- | --- | --- | --- | --- | --- | --- |
| `mLightIntensity` | 0x8 | 16 | 15 | `0` | `5` | `5` (2), `0` (1), `0.1` (1) |
| `mCustom1` | 0xc | 16 | 13 | `0.07` | `0.99` | `0.08` (2), `0.5` (2), `0.55` (2) |
| `mCustom2` | 0x10 | 16 | 12 | `0.1` | `0.98` | `0.5` (3), `0.12` (2), `0.45` (2) |
| `mCustom3` | 0x14 | 16 | 13 | `0` | `1` | `0.9` (2), `0.93` (2), `1` (2) |
| `mCustom4` | 0x18 | 16 | 13 | `0.04` | `0.5` | `0.45` (3), `0.4` (2), `0.04` (1) |
| `mCustom6` | 0x1c | 16 | 14 | `0.05` | `0.85` | `0.06` (2), `0.4` (2), `0.05` (1) |
| `mEnv1` | 0x20 | 16 | 13 | `0.1` | `0.9` | `0.16` (3), `0.17` (2), `0.1` (1) |
| `mEnv2` | 0x24 | 16 | 14 | `0.005` | `0.4` | `0.4` (3), `0.005` (1), `0.024` (1) |

#### Decoded sample

The hand-written [Sample values](#sample-values) section shows `nativePC/rom/effect_common/effect/vfxlightinf.eli`.

<!-- data-model:statistics end -->

## References

| Direction | Class | Kind |
| --- | --- | --- |
| held by | [rArchive](../archive-and-container/rArchive.md) | an entry of `effect_common.arc` |

## Sample files

| File | Bytes | Folder |
| --- | --- | --- |
| `nativePC/rom/effect_common/effect/vfxlightinf.eli` | 520 | `effect_common/effect` |
| `effect_common.arc:effect\vfxlightinf` | 312 packed, 520 unpacked | `nativePC/rom` |

One file as a JSON document of the client's text dump, with the names the client's own tables give its ids and enum values beside them: [`client/02030004-v2/effect_common/effect/vfxlightinf.eli.json`](/client/02030004-v2/effect_common/effect/vfxlightinf.eli.json).
