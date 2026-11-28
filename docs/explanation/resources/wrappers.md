# About the wrapper formats

Most resource files are built on one of three shared formats: the archive, which holds other resources; XFS, MT's binary form of an object graph; and the game's `rTbl2` tables. A class that uses none of them reads its own layout in its own `load`. This page explains what each family is for and how a class joins it; the byte layouts are on the reference pages ([Archive](../../reference/formats/archive.md), [XFS](../../reference/formats/xfs.md), [rTbl2](../../reference/formats/rtbl2.md)). For readers who know the [resource lifecycle](lifecycle.md).

!!! warning "Partial"
    The three families' load paths are reconstructed in the bundle of 2026-11-28, but not all at the same tier. `rArchive::load` and `MtSerializer::deserializeBinary` are harness-verified (run over the PC client's files on the reconstruction's host; the archive one loads 18,918 of 18,918 archives) without a proof against the ELF's code; `MtSerializer::serializeBinary` is a recorded body. `rTbl2<T>::load`, `loadRoot` and `loadCore` are template bodies in `DD_ONLINE/prog/rTbl2.h`. How many classes use each family is counted from the class declarations, not from a run of the game.

## Which family a class uses

| Family | Base or call | What a file holds | Classes |
| --- | --- | --- | --- |
| Archive | `rArchive : cResource` (`XFramework/rArchive.h`) | a table of entries, each a whole resource file, compressed and usually encrypted; or a list of resource ids | `rArchive` and the game's archive lists |
| XFS | `MtSerializer::deserializeBinary`, called from a class's own `load` | one object graph: objects named by type id, their properties by name | classes whose data is a tree of `MtObject`s: settings, AI, GUI and effect data among others |
| rTbl2 | `rTbl2<T> : rTbl2Base : cResource` (`DD_ONLINE/prog/rTbl2.h`) | a version, then a count and an array of records of one type | 160 of the 291 resource classes: the game's parameter tables |
| Own layout | a direct `cResource` subclass with its own `load` | anything: textures, models, motions, collision, sound banks | the framework's media classes and a few game files |

## Archives

An archive exists so that many small files travel as one, and so that one area or menu can be loaded with one request. An entry is a complete resource file under its own path and type; loading the archive creates each entry as a resource of that type ([Inner resources](lifecycle.md#inner-resources-archives)). The variant with ids instead of entries, ARCS, adds no data: it names resources another archive already loaded, so that a set can be held together. The archive gives each entry a quality offset and lets a path filter skip entries.

## XFS: serialized objects

XFS is how MT writes any object whose fields are declared as properties ([Properties](../architecture/concepts.md#properties)). The writer walks an object and the objects it points to, gives each a number, and writes per object its type id and its properties: the property's name, type and value, or a reference to another object by number. The reader does the reverse: it creates each object from its type id through `MtDTI::from` and `newInstance`, then sets each property it finds by name, and skips the ones it cannot set *(inferred from `skipProperty`; the body is not examined here)*. A file is therefore tied to class and property names, not to a struct's layout, and a class's `DATA_VERSION` travels as the XFS minor version.

A class joins by calling the serializer from its `load` with its own root object; `MtSerializer::MODE` picks which properties take part (`MODE_STATE`, `MODE_CONFIG` or `MODE_USER`, against each property's attributes, through `isSerializable`).

## rTbl2: tables

`rTbl2<T>` is the game's table resource: a class names its record type `T`, its extension (`getExt`), its version (`getDataVersion`) and how one record is read (`loadData`), and inherits the rest. `load` wraps the stream in an `MtDataReader` of 4,096 bytes and calls `loadRoot`, which reads a `u32` and fails unless it equals `getDataVersion()`; then `loadCore` reads a `u32` count, allocates the records and calls `loadData` for each. A class with a different body overrides `loadCore` (slot 21). The records stay in `mpData` with their count in `mDataNum`, and `getData(i)` and `getDataNum()` serve them. `rTbl2` declares no `save`, so a table class writes nothing back unless it declares its own.

## Own layouts

A class outside the three families reads its file directly: a header with a magic and a version, then data the class understands. The framework's media types work this way (`rTexture`, `rModel`, `rMotionList`, `rCollision`, `rSoundBank`). Many of these files are memory images of the class's own structs, with offsets that become pointers after loading *(inferred from the 32-bit translation the host needs for them)*, which is why their PC files differ from the PS4's ([PS4 and PC layouts](ps4-and-pc.md)).

## Where this connects

- [Versions and extensions](../../reference/versions-and-extensions.md): how each family checks its version.
- [Read an rTbl2 table](../../how-to/read-an-rtbl2-table.md) and [List an archive](../../how-to/list-an-archive.md).
