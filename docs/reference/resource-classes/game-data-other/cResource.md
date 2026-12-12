---
status: partial
---

# cResource

The base class of every resource: it holds the path, the reference count, the attributes and the state that the resource manager keeps for each loaded file *([inferred](../../glossary.md#inferred) from the members)*, and declares the virtual `load`, `save` and `getExt` that each resource class overrides. Where a file names its class by DTI id, the code that reads it creates the class at run time and calls its `load` through this base.

## At a glance

| | |
| --- | --- |
| Extension | none: each subclass's `getExt` gives its own |
| [DTI](../../glossary.md#dti) id | `0x5cdd1f19` (the JAMCRC of `cResource`); as a load target the DTI is read from the file |
| [Base chain](../../glossary.md#base-chain) | `cResource : MtObject` |
| Category | [Game data (other)](index.md), placed here for the graph's `any (dynamic DTI)` row |
| Header | [`recompilation/src/XFramework/cResource.h`](/recompilation/src/XFramework/cResource.h) |

## Status

!!! warning "Partial"
    Not one of the [census](../../glossary.md#census)'s 291 [roots](../../glossary.md#root), and not loaded from a file of its own: the graph lists it only as the target of loads whose class comes from the data. Each subclass's page gives that class's status.

| | |
| --- | --- |
| In scope | no: not a census root |
| Files | none of its own |
| Status | not a root |

## Inner workings

The members, in order:

| Offset | Member | Type |
| --- | --- | --- |
| 0x8 | `mMagicID` (16 bits), `mMagicTag` (16 bits) | `u32` bit-fields |
| 0xc | `mPath` | `MT_CHAR[64]` |
| 0x4c | `mRefCount` | `s32` |
| 0x50 | `mAttr` | `u32`, the `ATTR_*` flags |
| 0x54 | `mState` (8 bits), `mQuality` (3 bits), `mTag` (21 bits) | `u32` bit-fields |
| 0x58 | `mSize` | `u32` |
| 0x60 | `mID` | `u64` |
| 0x68, 0x6c | `_padding0`, `_padding1` | `u32` |

So every subclass's own members start at 0x70.

The virtual functions a resource class overrides, by [vtable slot](../../glossary.md#vtable-slot) (the entry, counted from 0, of the class's virtual function table that a call through a base-class pointer reaches): `getExt` (7), `compact` (8), `create` (9), `loadEnd` (10), `load(MtStream&)` (11), `save(MtStream&)` (12), `convert` (13), `convertEx(MtStream&, CONVERT_TYPE)` (14) and `clear` (15). Non-virtual `saveAs(path)` saves under another path.

The enums:

- `ATTR` (in `mAttr`): `ATTR_XMLNODE` 1, `ATTR_SAVEABLE` 2, `ATTR_CREATABLE` 4, `ATTR_INTERMEDIATE` 8, `ATTR_NATIVE` 16, `ATTR_TEMP` 32, `ATTR_USECACHE` 64, `ATTR_ARCHIVE` 128, `ATTR_BACKGROUND` 512, `ATTR_USEGDATA` 1024, `ATTR_STREAM` 2048, `ATTR_COMPACTABLE` 4096, and the platform conversion flags `ATTR_CONVERTABLE_360` 8192 through `ATTR_CONVERTABLE_XBOXONE` 1048576.
- `STATE` (in `mState`): `STATE_USAGE` 1, `STATE_UPDATE` 2, `STATE_MODIFY` 4, `STATE_RELOAD` 8, `STATE_FAILED` 16, `STATE_UPDATEQUERY` 32, `STATE_CANCEL` 64, `STATE_RELOADED` 128.
- `QUALITY` (in `mQuality`): `QUALITY_LOWEST` 0 through `QUALITY_HIGHEST` 4, `QUALITY_STREAM_LOW` 5, `QUALITY_STREAM_HIGH` 6.
- `CONVERT_TYPE` (for `convertEx`): `CONVERT_DEFAULT` 0, `CONVERT_360`, `CONVERT_PS3`, `CONVERT_VITA`, `CONVERT_CAFE`, `CONVERT_VITAEMU`, `CONVERT_PS4` (524288) and `CONVERT_XBOXONE`.

How a resource is created, loaded and released: [Resource lifecycle](../../../explanation/resources/lifecycle.md).

## References

The loads whose class comes from the data, each a call to `load` on a `cResource` created from a DTI read at run time:

| Direction | Class | Kind |
| --- | --- | --- |
| loaded or held by | [rArchive](../archive-and-container/rArchive.md) | load-call: `rArchive::load` (0x11c1370), each entry's class from its type id |
| loaded or held by | [rGUI](../gui-and-text/rGUI.md) | load-call: `rGUI::setData` (0x1213e10), two calls |
| loaded or held by | [rScheduler](../event-and-camera/rScheduler.md) | load-call: `rScheduler::load` (0x11dee90) |

## Algorithms

Paths inside resource files are game paths without [extension](../../glossary.md#extension), backslash-separated, relative to the rom root, and usually stored beside a `u32` DTI id that picks the class.

## Sample files

No file is of this class alone: it is the base of every resource class, and each class's page links a sample document of its own.
