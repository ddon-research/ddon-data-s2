# About the resource lifecycle

How a path becomes a live resource and how it goes away: `sResource`'s tables and threads, `cResource`'s state and virtuals, streams, the type registry's part, and the resources that live inside archives. For readers who know the [cross-cutting concepts](../architecture/concepts.md), above all `MtDTI`. The formats are on the reference pages: [Archive](../../reference/formats/archive.md), [XFS](../../reference/formats/xfs.md), [rTbl2](../../reference/formats/rtbl2.md).

!!! warning "Partial"
    Of the resource machinery's methods with code (`cResource`, `sResource`, `rArchive`, `MtSerializer`, the streams and readers, `rTbl2`, the archive manager), 387 of 491 have a [rendered body](../../reference/glossary.md#rendered-body), real code in place of an empty one. The path from a request to a loaded object goes through stubs: `sResource::create`, `loadBlocking`, `loadAsync`, `loaderHandler`, `precreate` and `decodeProc`. Those steps are drawn from their declarations and marked *[inferred](../../reference/glossary.md#inferred)*. `rArchive::load` and `MtSerializer`'s readers are bodies of the [harness](../../reference/glossary.md#harness)-verified tier: run over the game's files on the reconstruction's [host](../../reference/glossary.md#host), not proven equivalent to the ELF's code. The [census](../../reference/glossary.md#census) of the client's files counts the outcome: the harness loads 18,918 of 18,918 archives and [round-trips](../../reference/glossary.md#round-trip) all of them, and of the 245,909 loose files of 290 resource classes it loads 245,504.

## The two halves

| | `sResource : cSystem` ([`XFramework/sResource.h`](/recompilation/src/XFramework/sResource.h)) | `cResource : MtObject` ([`XFramework/cResource.h`](/recompilation/src/XFramework/cResource.h)) |
| --- | --- | --- |
| Is | the one loader and registry | one loaded file |
| Holds | a type table (`TypeInfo mTypeInfo[1024]`: [DTI](../../reference/glossary.md#dti), [extension](../../reference/glossary.md#extension), attributes), a resource table (`cResource* mpTable[16384]`), a load list (`mpLoadList[1024]`), the loader thread, up to four decode threads with a ring of `RESOURCEWORK` records, the root, resource and native paths | its path (`mPath[64]`, without extension), reference count, attributes, state, quality, tag, size and a 64-bit id |
| Main calls | `create(path, dti, mode)` and its overloads, `makeID(dti, path)`, `getFullPath`, `getResourceDTI(ext, isNative, base)`, `addRef`, `release` | the virtuals, by vtable slot ([the entry, counting from 0, in the class's table of virtual functions, the entry a call through a base-class pointer uses](../../reference/glossary.md#vtable-slot)): `getExt` (slot 7), `create` (9), `loadEnd` (10), `load(MtStream&)` (11), `save(MtStream&)` (12), `convert` (13), `convertEx` (14), `clear` (15) |

A resource is found by id: `makeID` combines the type and the path, and `findTable`, `registTable` and `releaseTable` keep the table. `create(u64 id)` returns a resource already registered under an id; an [ARCS archive](../../reference/formats/archive.md#arcs) is a list of such ids.

## Creating and loading

`create` takes a mode, a set of `sResource::MODE` flags: `MODE_BLOCKING` or `MODE_ASYNC`, `MODE_USECACHE`, `MODE_BACKGROUND`, `MODE_CREATE`, `MODE_NOLOAD`, `MODE_STREAM`, `MODE_PRELOAD` and four quality flags. The diagram follows a request until the resource is usable. Arrows are calls in order; the steps through stubs are *inferred* from the names.

```mermaid
--8<-- "diagrams/resources-create-and-load.mmd"
```

What the reconstructed bodies show:

- **The full path** (`getFullPath`): the native path when the type has `ATTR_NATIVE`, the resource path otherwise, then `\<path>.<ext>`, the extension from `getExt` or from the type table; a path filter set by `setPathFilter` may rewrite it.
- **The type from an extension** (`getResourceDTI`, an [approximate](../../reference/glossary.md#approximate-body) body, rendered by a rule that does not prove it, and which the check against the ELF's code finds different): the type table maps an extension to a DTI under a base type.
- **The base virtuals.** `cResource::load`'s overrides do the reading; the base `save` and `convertEx` return a constant, `loadEnd` and `create` too, so a class without its own `save` cannot be written back by the game.

### State

`cResource::STATE` is a bit set: `STATE_USAGE` (loaded and in use), `STATE_UPDATE`, `STATE_MODIFY`, `STATE_RELOAD`, `STATE_FAILED`, `STATE_UPDATEQUERY`, `STATE_CANCEL` and `STATE_RELOADED`. `cancelRequest` sets `STATE_CANCEL`, which `rArchive::load` checks between entries. `ATTR` holds the type's traits: `ATTR_NATIVE` (a platform file), `ATTR_ARCHIVE`, `ATTR_BACKGROUND`, `ATTR_STREAM`, `ATTR_SAVEABLE`, `ATTR_CREATABLE` and the `ATTR_CONVERTABLE_*` platform bits (360, PS3, Vita, Cafe, PS4, Xbox One).

### Release

`addRef` and `release` count references (`mRefCount`); `sResource::release` drops a resource from the table when the count reaches zero *([inferred](../../reference/glossary.md#inferred) from the name: its body is not recovered, a [stub](../../reference/glossary.md#stub))*. `clear` frees a resource's contents.

## Streams

A resource reads from an `MtStream` ([`MT/MtStream.h`](/recompilation/src/MT/MtStream.h)), a virtual interface: `isReadable`, `isWritable`, `isSeekable`, `isAsyncReadable`, `read`, `readAsync`, `write`, `seek`, `skip`, `getLength`. Three wrappers stack on a file:

- `rArchive::CipherStream` decrypts an encrypted archive's table and data with an `MtCipher`;
- `rArchive::DecompressStream` and `sResource::DecompressStream` inflate an entry with zlib (`z_stream` members, zlib 1.2.8);
- `MtDataReader` buffers a stream and reads values (`rTbl2<T>::load` opens one of 4,096 bytes).

## Inner resources: archives

An archive is a resource whose `load` creates other resources. `rArchive::load` reads its table, asks the path filter (`invokePathFilter`) whether each entry is wanted, and creates each entry by its DTI id with the entry's path and a quality offset from the archive's own. It takes one of two routes:

- **Decode threads.** When the stream reads asynchronously and the archive is not a background load, it calls `setupDecode`, then `entryDecode` per entry (which `precreate`s the resource and fills a `RESOURCEWORK`: offset, packed and unpacked size), then `executeDecode`, which hands the work to the decode threads.
- **In line.** Otherwise it opens a `DecompressStream` over each entry in turn and calls `sResource::create(stream, dti, path, quality)`.

The entries are full resources, registered in the table under their own ids; the archive keeps pointers to them (`mpResource`, `getResource(i)`), and another archive can name them again by id. The census finds 319,556 entries in the [PC client](../../reference/glossary.md#pc-client)'s 16,923 ARCC archives and 15,686 ids in its 1,995 ARCS files.

The diagram shows where an archive's entries end up and how an ARCS file reaches them. An arrow goes from a record to the table's resource it becomes or finds; the dashed route is the one whose last step runs through a stub.

![sResource's table of resources found by id, holding the ARCC archive itself, the resources made from its entries 0 and 1, and every other loaded resource; the ARCC archive's entry records, each creating its resource in the table by type id and path, and its mpResource pointers; an ARCS file's u64 ids finding the same resources with create(u64 id); below, the two routes of rArchive::load: the decode threads (setupDecode, entryDecode, executeDecode, dashed) and in line (a DecompressStream per entry, then sResource::create).](../../diagrams/resources-inner-archives.svg)

## Saving

Saving is a resource's own virtual, `save(MtStream&)`. The census counts 107 resource classes with an out-of-line save of their own; 184 have only `cResource::save`, which returns false, so the game cannot write their files. The reconstruction still writes most of those files back, through a [derived save](../../reference/glossary.md#derived-save) of its own; that is how a class page can call such a class whole, and it says nothing about what the game can do. `sResource::getFullPathSave` names the file to write.

Each class's own load and save, file by file, is on its [class page](../../reference/resource-classes/index.md).

## Where this connects

- [Wrapper formats](wrappers.md): the families most resources are built on.
- [PS4 and PC layouts](ps4-and-pc.md): why the PC files need translating first.
- [Versions and extensions](../../reference/versions-and-extensions.md): how a class names its file type and checks its version.
