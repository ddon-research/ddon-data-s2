---
status: reconstructed
---

# rBrowserFont

A font for the launcher's built-in browser: a fixed header and one block of font data, about 2 MB, kept as it is *([inferred](../../glossary.md#inferred) from the layout and the folder `launcher/ui/l_uGUITitle/etc/browser`)*.

## At a glance

| | |
| --- | --- |
| Extension | `.bft` |
| Version | 0x20140000 (`DATA_VERSION`, 538,181,632): `u32` at 0x0; the same in 2 of 2 files |
| [DTI](../../glossary.md#dti) id | `0x42c59a8c` |
| [Base chain](../../glossary.md#base-chain) | `rBrowserFont : cResource : MtObject` |
| Category | [GUI and text](index.md) |
| Header | [`recompilation/src/DD_ONLINE/prog/rBrowserFont.h`](/recompilation/src/DD_ONLINE/prog/rBrowserFont.h) |

## Status

| | |
| --- | --- |
| In scope | yes: no whole-root line in the format [census](../../glossary.md#census) |
| Files | 2 loose; 2 archive entries, each with a loose twin |
| [Load and save](../../glossary.md#load-and-save) code | load: out-of-line; save: out-of-line, but it writes nothing |
| Load | 2 of 2 files |
| Save | own 0; derived 2 of 2 [round trips](../../glossary.md#round-trip) |
| [Status](../../glossary.md#whole) | whole |

## Inner workings

`rBrowserFont::load` (0x648d90) clears the resource, reads the version word (anything but 0x20140000 returns false), then `mFontSize` (`u32`, 2,097,152 in both files), allocates that many bytes (16-byte aligned) as `mpFontData` and reads the block into it. `rBrowserFont::save` (0x648e60) only returns true, so the [round trip](../../glossary.md#round-trip) uses the reconstruction's derived save.

## Data model

A font for the in-game web browser, held as raw bytes and a size. The names show only this much; the bytes are handed on whole. *(inferred)*

<!-- data-model:generated begin -->
The classes `rBrowserFont` holds its data in: 1 type with 0 fields; of the types, its own code names 1 directly. Generated from the reconstruction's layout records; the *Meaning* and *Places* cells and the text outside this block are written by hand, the rest is not edited by hand.

```mermaid
--8<-- "diagrams/data-model-rBrowserFont.mmd"
```

Green: game classes, the resource class and the classes its data is held in; blue: the MT framework; amber: the other resources a member names. A hollow arrow points from a class to its base; a filled diamond marks a member the class holds by value, a plain arrow a pointer member (the members' names on the arrow); a dashed arrow a kind the class's own code creates.

### The kinds of data

| Kind | Places | Bases | Fields |
| --- | --- | --- | --- |
| `rBrowserFont::MyDTI` | The run-time type record; no data. | `MtDTI` | 0 |

### Fields of `rBrowserFont`

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x70 | `mFontSize` | `u32` |  | The size in bytes of the font data. *(inferred: the name and `mpFontData`)* |
| 0x78 | `mpFontData` | `void*` |  | The font file's bytes, handed to the in-game web browser whole. *(inferred: the names)* |

### Nested types

#### `rBrowserFont::MyDTI`

A class of 56 bytes (0x38); bases `MtDTI`.

No data members.

### Readers

- the reconstruction's [derived save](../../glossary.md#derived-save) of `rBrowserFont`, which the export leaves out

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
| `nativePC/rom/launcher/ui/l_uGUITitle/etc/browser/fontjpn00.bft` | 2,097,160 | `launcher/ui/l_uGUITitle/etc/browser` |
| `nativePC/rom/launcher/ui/l_uGUITitle/etc/browser/fontjpn01.bft` | 2,097,160 | `launcher/ui/l_uGUITitle/etc/browser` |
| `launcher/ui/l_uGUITitle.arc:etc\browser\fontjpn01` | 836,656 packed, 2,097,160 unpacked | `launcher/ui` |

One file as a JSON document of the client's text dump, with the names the client's own tables give its ids and enum values beside them: [`client/02030004-v2/launcher/ui/l_uGUITitle/etc/browser/fontjpn00.bft.json`](/client/02030004-v2/launcher/ui/l_uGUITitle/etc/browser/fontjpn00.bft.json).
