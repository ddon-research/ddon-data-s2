# About the cross-cutting concepts

The ideas every subsystem shares: the object model, the run-time type registry, properties, allocators and the system singleton. They come from [MT](../../reference/glossary.md#mt) and XFramework and appear in almost every class of the game. For readers who know the [layers](index.md#5-building-blocks-level-1).

!!! warning "Partial"
    The classes and their members are [DWARF](../../reference/glossary.md#dwarf) declarations. The registry's core is partly reconstructed: `MtDTI::from(name, root)` has a body, while `MtDTI`'s constructor, which registers a type and gives it its id, is a [stub](../../reference/glossary.md#stub), a body not recovered. The id's formula below is the hash function's body checked against every resource class's id, not the constructor's call.

## MtObject

`MtObject` ([`MT/MtObject.h`](/recompilation/src/MT/MtObject.h)) is the root of nearly every class. Its virtuals are the same in every subclass, in vtable-slot order ([glossary](../../reference/glossary.md#vtable-slot)): a *vtable slot* is the entry, counting from 0, in the class's table of virtual functions, the entry a call through a base-class pointer uses. Two destructors come first, at slots 0 and 1, then `createUI(MtProperty&)` at vtable slot 2, `isEnableInstance()` at 3, `createProperty(MtPropertyList&)` at 4 and `getDTI()` at 5. A class's own virtuals start after them; `cUnit::move` at slot 9 or `cResource::load` at slot 11 are numbered on that base.

## The type registry: MtDTI

Every `MtObject` class has a static `DTI` of a nested `MyDTI : MtDTI` class and returns it from `getDTI()`. An `MtDTI` ([`MT/MtDTI.h`](/recompilation/src/MT/MtDTI.h)) records the class's name, its parent, child and sibling types (`mpParent`, `mpChild`, `mpNext`), its size (23 bits, in 4-byte units: `getSize` shifts it left by 2), an allocator index (6 bits), attributes (3 bits) and a 32-bit id (`mID`). `MyDTI::newInstance()` creates an object of the class; the definitions show the arguments, for example `sDDOMain::DTI("sDDOMain", &sMain::DTI, 0x57FB0, 0, 0)`.

`MtDTI::from(u32 id)` and `from(name, root)` find a type. This is how files name classes: an archive entry, an [XFS](../../reference/glossary.md#xfs) object and a serialized property all carry a [DTI](../../reference/glossary.md#dti) id, and the loader turns it into an object with `newInstance` ([Resource lifecycle](../resources/lifecycle.md)). The id is a hash of the class name.

The picture shows how an object reaches its type and how the types form a tree. `getDTI()` in the fixed part of every vtable returns the class's record; the record is drawn to offset with its packed word as bits, and its three type pointers link the records into the class tree. The dashed field is *[inferred](../../reference/glossary.md#inferred)*.

![MtObject's vtable: slots 0 and 1 the destructors, 2 createUI, 3 isEnableInstance, 4 createProperty, 5 getDTI, then from slot 6 a subclass's own virtuals, for example cUnit::move at 9 and cResource::load at 11; getDTI returns an MtDTI record of 0x38 bytes: the vtable pointer, mName, mpNext, mpChild, mpParent, mpLink dashed as the next in its hash bucket, the packed word at 0x30 and mID at 0x34; the packed word as bits: mSize 0 to 22 in 4-byte units, mAllocatorIndex 23 to 28, mAttr 29 to 31; the type tree: MtObject::DTI's mpChild points to cResource::DTI, which points by mpNext to cUnit::DTI and on to MtObject's other direct subclasses, each pointing back by mpParent.](../../diagrams/architecture-object-and-dti.svg)

### The id: JAMCRC of the name

`id = ~CRC32(name) & 0x7fffffff`: the CRC-32 of the class's name, without the final inversion, kept to 31 bits.

| | |
| --- | --- |
| Algorithm | CRC-32 with the reflected polynomial 0xEDB88320, the one of zlib's `crc32`, table-driven; `MtCRC::getCRC` steps `crc = T[(crc ^ b) & 0xff] ^ (crc >> 8)` from the initial value it is passed and applies no final xor. That variant is known as JAMCRC, the bitwise inverse of zlib's result. |
| Standard | the CRC-32 of ISO/IEC 3309 and ITU-T V.42 §8.1.1.6.2 |
| What the client changes | the mask to 31 bits; a nested class hashes its qualified name (`rAcquirement::rAbilityData` → 0x67c828fe) |
| Evidence | `MtCRC::getCRC` (0xd7e390, `MtCRC.cpp:9`); the formula gives the id of all 291 resource classes, with no exception |

Files carry these ids, so a type id with no class in the [ELF](../../reference/glossary.md#elf) can still be named: the PC archives' 0x724df879 is `rSoundSourceMSADPCM` ([Sound](sound/index.md#the-files)) and 0x53dec7d3 is `rLinkageEnemy`.

## Properties

`createProperty(MtPropertyList&)` lists an object's fields as `MtProperty` records: name, type, offset or getter and setter. The serializer reads and writes objects through these lists ([XFS](../../reference/formats/xfs.md)), and the debug UI shows them through `createUI`. `sApp`'s setting items (`sApp::Item`, 256 of them) are properties too.

## Allocators

Every class has a static `getAllocator()` and class-scoped `operator new` and `operator delete` with an alignment. The reconstructed bodies route them to `MtMemoryAllocator::getAllocator(Class::DTI)`, so the allocator is chosen by the type's allocator index. `MtMemory::getAllocator(n)` gives the numbered heaps directly; `rArchive`'s zlib callbacks use heap 12.

## Systems

A system is a `cSystem : MtObject` with one instance, `getInstance()` and the static `mpInstance` ([Frameworks and their boundary](frameworks.md)). `cSystem` adds a critical section, `reset`, `move`, `createMenu` and `applyWorldOffset`. `cSystem` befriends the systems that need its locks, and `sMain` befriends the classes that read its timers, which is why DWARF lists long `friend` sets on both.

## World offset

`cSystem::applyWorldOffset` and `cUnit::applyWorldOffset` take an offset and an absolute offset, and `sDDOMain` holds an `sWorldOffset`: the world can be shifted under every system and unit at once. `sDDOMain::applyWorldOffset` passes the offset on to each of its 33 systems in turn; six of them (the grass, the occluders, AI, the units, the lights and the general points) also get the absolute offset, the others zero.
