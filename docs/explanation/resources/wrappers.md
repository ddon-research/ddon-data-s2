# About the wrapper formats

Most resource files are built on one of three shared formats: the archive, which holds other resources; [XFS](../../reference/glossary.md#xfs), [MT](../../reference/glossary.md#mt)'s binary form of an object graph; and the game's `rTbl2` tables. A class that uses none of them reads its own layout in its own `load`. This page explains what each family is for and how a class joins it; the byte layouts are on the reference pages ([Archive](../../reference/formats/archive.md), [XFS](../../reference/formats/xfs.md), [rTbl2](../../reference/formats/rtbl2.md)). For readers who know the [resource lifecycle](lifecycle.md).

!!! warning "Partial"
    The three families' load paths are reconstructed, but not all at the same tier. `rArchive::load` and `MtSerializer::deserializeBinary` are [harness](../../reference/glossary.md#harness)-verified (run over the [PC client](../../reference/glossary.md#pc-client)'s files on the reconstruction's host; the archive one loads 18,918 of 18,918 archives) without a proof against the ELF's code; `MtSerializer::serializeBinary` is a recorded body. `rTbl2<T>::load`, `loadRoot` and `loadCore` are template bodies in [`DD_ONLINE/prog/rTbl2.h`](/recompilation/src/DD_ONLINE/prog/rTbl2.h). How many classes use each family is counted from the class declarations, not from a run of the game.

## Which family a class uses

| Family | Base or call | What a file holds | Classes |
| --- | --- | --- | --- |
| Archive | `rArchive : cResource` ([`XFramework/rArchive.h`](/recompilation/src/XFramework/rArchive.h)) | a table of entries, each a whole resource file, compressed and usually encrypted; or a list of resource ids | `rArchive` alone: no class derives from it ([Archives](archives.md)) |
| XFS | `MtSerializer::deserializeBinary`, called from a class's own `load` | one object graph: objects named by type id, their properties by name | classes whose data is a tree of `MtObject`s: settings, AI, GUI and effect data among others |
| [rTbl2](../../reference/glossary.md#rtbl2) | `rTbl2<T> : rTbl2Base : cResource` ([`DD_ONLINE/prog/rTbl2.h`](/recompilation/src/DD_ONLINE/prog/rTbl2.h)) | a version, then a count and an array of records of one type | 160 of the 291 resource classes: the game's parameter tables, in several categories (the game data tables category is another count: [Game data tables](../../reference/resource-classes/game-data-tables/index.md)) |
| Own layout | a direct `cResource` subclass with its own `load` | anything: textures, models, motions, collision, sound banks | the framework's media classes and a few game files, among them the game's archive lists `rArchiveListArray` and `rLanguageResIDConverter`, which name archives but have no ARC layout ([Archives](archives.md)) |

The diagram shows how a class joins a family. A solid arrow with a hollow head points from a class to its base ([DWARF](../../reference/glossary.md#dwarf) inheritance); the dashed arrow is a call in a rendered body. The archive is one class of its own and the tables join by deriving, XFS by a call from the class's own `load`, and an own-layout class derives straight from `cResource`. `rAdjustParam`, `rAIFSM`, `rTexture` and `rModel` are examples of their families.

```mermaid
--8<-- "diagrams/resources-wrapper-families.mmd"
```

Legend: violet, MT; blue, XFramework; green, the game ([`DD_ONLINE/prog`](/recompilation/src/DD_ONLINE/prog)). Parameters are drawn without their `&` and `*`.

## Archives

An archive exists so that many small files travel as one, and so that one area or menu can be loaded with one request. An entry is a complete resource file under its own path and type; loading the archive creates each entry as a resource of that type ([Inner resources](lifecycle.md#inner-resources-archives)). The variant with ids instead of entries, ARCS, adds no data: it names resources another archive already loaded, so that a set can be held together. The archive gives each entry a quality offset and lets a path filter skip entries.

## XFS: serialized objects

XFS is how MT writes any object whose fields are declared as properties ([Properties](../architecture/concepts.md#properties)). The writer walks an object and the objects it points to, gives each a number, and writes per object its type id and its properties: the property's name, type and value, or a reference to another object by number. The reader does the reverse: it creates each object from its type id through `MtDTI::from` and `newInstance`, then sets each property it finds by name, and skips the ones the class lacks: the first object of a type matches the type's property records with the class's properties by name and type (`MtSerializer::mappingObject`) and marks each record it cannot match `disable`, and the reader steps over the values of those records (`skipProperty`). A file is therefore tied to class and property names, not to a struct's layout, and a class's `DATA_VERSION` travels as the XFS minor version.

A class joins by calling the serializer from its `load` with its own root object; `MtSerializer::MODE` picks which properties take part (`MODE_STATE`, `MODE_CONFIG` or `MODE_USER`, against each property's attributes, through `isSerializable`).

## rTbl2: tables

`rTbl2<T>` is the game's table resource: a class names its record type `T`, its [extension](../../reference/glossary.md#extension) (`getExt`), its version (`getDataVersion`) and how one record is read (`loadData`), and inherits the rest. `load` wraps the stream in an `MtDataReader` of 4,096 bytes and calls `loadRoot`, which reads a `u32` and fails unless it equals `getDataVersion()`; then `loadCore` reads a `u32` count, allocates the records and calls `loadData` for each. A class with a different body overrides `loadCore` (vtable slot 21: the 22nd entry, counting from 0, of the class's table of virtual functions; [glossary](../../reference/glossary.md#vtable-slot)). The records stay in `mpData` with their count in `mDataNum`, and `getData(i)` and `getDataNum()` serve them. `rTbl2` declares no `save`, so a table class writes nothing back unless it declares its own.

## Own layouts

A class outside the three families reads its file directly: a header with a magic and a version, then data the class understands. The framework's media types work this way (`rTexture`, `rModel`, `rMotionList`, `rCollision`, `rSoundBank`). Many of these files are memory images of the class's own structs, with offsets that become pointers after loading *(inferred from the 32-bit translation the host needs for them)*, which is why their PC files differ from the PS4's ([PS4 and PC layouts](ps4-and-pc.md)).

### Textures: MT's container around DXGI blocks

An `rTexture` file (`.tex`; `rRenderTargetTexture`, `.rtex`, reads the same header) is not a DDS file. It has MT's own 16-byte header of bit fields (`rTexture::HEADER`, DWARF [`XFramework/rTexture.h`](/recompilation/src/XFramework/rTexture.h)), and only its pixel blocks are the ones a DDS file holds:

| Offset | Fields, low bits first |
| --- | --- |
| 0x0 | `magic`, `TEX\0` |
| 0x4 | `version`:16, `attr`:8, `prebias`:4, `type`:4 |
| 0x8 | `level_count`:6, `width`:13, `height`:13 |
| 0xC | `array_count`:8, `format`:8, `depth`:13, `auto_resize`:1, `render_target`:1, `use_vtf`:1 |

A cube map adds a 0x6c-byte `SHFACTOR` (nine RGB spherical-harmonics coefficients). Then come `level_count` × `array_count` subresource offsets, and the mip chains they point to.

| | |
| --- | --- |
| Compared with DDS | no `DDS ` magic, no 124-byte `DDS_HEADER` with its `DDS_PIXELFORMAT` and FourCC (Microsoft's *Programming Guide for DDS*): the header above takes their place |
| Block formats | `format` is an `nDraw::FORMAT_TYPE`, 55 values named after `DXGI_FORMAT` (`BC1_UNORM` 19, `BC1_UNORM_SRGB` 20, `BC3_UNORM_SRGB` 24, `BC7_UNORM` 48 among them), whose BC1, BC2, BC3, BC5 and BC7 blocks are those of Direct3D 11's *Texture Block Compression*, plus MT's own `BCX_*` variants: `BCX_GRAYSCALE` 25, the normal maps `BCX_NM1` and `BCX_NM2` 30 and 31, `BCX_NH` 37, `BCX_RGBNL` 41, `BCX_YCCA` 42 and 43, and `BCX_RGBI` and `BCX_RGBY`. Whether the `BCX_*` blocks can be written as a plain DDS file is not known. |
| Version | `getDataVersion()` returns 0x2000 \| 157 with the sRGB flag and 0xa000 \| 157 without |
| Evidence | `rTexture::load` (0x11e1ee0, `rTexture.cpp:78`); `nDraw::Texture::getGPUFormatType` (0x1163760), whose table from `FORMAT_TYPE` to the PS4's `sce::Gnm::DataFormat` is named `d3dfmt[55]` |
| On the PC's disk | in 4,000 of the 81,927 `.tex` files: magic `TEX\0` and version 0x209d in all of them, no DDS magic; 3,922 two-dimensional and 78 cube maps; the formats `BC3_UNORM_SRGB` 1,168, `BC1_UNORM_SRGB` 1,167, `BCX_NM2` 958, `BCX_GRAYSCALE` 530, `BC1_UNORM` 112, `BCX_NH` 26, and 39 files in 4 other formats |

The PC's subresource offsets are 32-bit and the PS4 reads pointer-sized ones, so the reconstruction's host widens the table ([PS4 and PC layouts](ps4-and-pc.md)). The PS4 build uploads the blocks through Gnm, with its own tiling (`computeSurfaceTileMode`, `initAs2dArray`).

## Where this connects

- [Versions and extensions](../../reference/versions-and-extensions.md): how each family checks its version.
- [Read an rTbl2 table](../../how-to/read-an-rtbl2-table.md) and [List an archive](../../how-to/list-an-archive.md).
