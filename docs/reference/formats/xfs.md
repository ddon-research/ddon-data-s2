# XFS (MT serializer, binary)

The binary layout `MtSerializer::deserializeBinary` reads and `serializeBinary` writes ([`MT/MtSerializer.h`](/recompilation/src/MT/MtSerializer.h), `MtSerializer.cpp`), in its PS4 form. All values are little-endian. What [XFS](../glossary.md#xfs) is for: [Wrapper formats](../../explanation/resources/wrappers.md#xfs-serialized-objects).

!!! warning "Partial"
    The struct layouts are [DWARF](../glossary.md#dwarf) facts. The reading order is from the reconstruction: `deserializeBinary` and `readClass` are [harness-verified](../glossary.md#harness-verified) bodies, `readStaticProperty` is harness-verified but differs from the ELF's code in places, `serializeBinary` is a recorded body, and `readDynamicProperty` and `skipProperty` are not described here. The encoding of each property type's value is left to the per-class pages.

## The layout at a glance

The picture shows how the parts of an XFS file refer to each other in the PS4 form: the header, the database (its offset table, the object types with their property records, and the names they point to), one property record drawn to offset with its packed word, and an object's leading `CLASSDATA` word. Dashed parts are *[inferred](../glossary.md#inferred)*; the getter and setter halves are drawn dashed, but `mappingObject` fills them, as the table below gives.

![An XFS file as header, database and objects; the database zoomed: object_num offsets pointing to OBJECTDATA 0, its property records PROPERTYDATA 0, 1 and on, OBJECTDATA 1, and the names, dashed since their place is not described, with an arrow from a property's name offset to them; one PROPERTYDATA of 0x50 bytes to offset: name, the packed word at 0x08, padding, then dashed the getter and setter halves from 0x10 and 0x30; the packed word as bits: type 0 to 7, attr 8 to 15, bytes 16 to 30, disable 31; and an object: CLASSDATA bits inst 0, type 1 to 15, id 16 to 31, then a pointer-width size and one value per property.](../../diagrams/formats-xfs-layout.svg)

## Header

`MtSerializer::HEADER`, 0x18 bytes:

| Offset | Type | Field | Value |
| --- | --- | --- | --- |
| 0x00 | `u32` | `magic` | 0x00534658, `XFS\0` |
| 0x04 | `u16` | `major_version` | must equal `MtSerializer::MAJOR_VERSION`, 15 |
| 0x06 | `u16` | `minor_version` | must equal the version the caller passes: the class's data version |
| 0x08 | `u32` | `max_object_id` | the number of object slots to allocate |
| 0x0C | `u32` | `reserved` | |
| 0x10 | `u32` | `object_num` | the number of object types in the database |
| 0x14 | `u32` | `database_size` | the database's size in bytes |

## Database

`database_size` bytes after the header, read whole into memory. It starts with `object_num` offsets, one per object type, each 8 bytes on the PS4; adding the database's address to an offset gives its `OBJECTDATA`. The names inside are offsets from the database's start in the same way.

`MtSerializer::OBJECTDATA`, a header of 0x10 bytes and its property records:

| Offset | Type | Field | Meaning |
| --- | --- | --- | --- |
| 0x00 | `u32` (8-byte slot) | `id` | the class's [DTI](../glossary.md#dti) id; the reader replaces it with the `MtDTI*` |
| 0x08 | bits 0-14 | `prop_num` | the number of property records |
| 0x08 | bit 15 | `init` | set once the records are mapped to the class's properties (`mappingObject` runs while it is clear) |
| 0x0C | `u32` | `padding1` | |
| 0x10 | `PROPERTYDATA[prop_num]` | `prop` | |

`MtSerializer::PROPERTYDATA`, 0x50 bytes on the PS4:

| Offset | Type | Field | Meaning |
| --- | --- | --- | --- |
| 0x00 | offset (8-byte slot) | `name`, or `ownerofs` | the property's name; `mappingObject` overwrites it with `ownerofs`, the offset of the property's owner in the object, once the name has matched |
| 0x08 | bits 0-7 | `type` | the property's value type |
| 0x08 | bits 8-15 | `attr` | its attributes; `MtProperty::ATTR_DYNAMIC` selects the dynamic reader |
| 0x08 | bits 16-30 | `bytes` | the value's size |
| 0x08 | bit 31 | `disable` | when set, the reader skips the value; `mappingObject` sets it for a property the class lacks and clears it for one it has |
| 0x0C | `u32` | `padding1` | |
| 0x10 | two `u32`, or two 16-byte member-function pointers | `offset`, `count` or `getter`, `getcount` | where the value goes in the object: `mappingObject` fills the property's offset in the object and its count, or, for an `ATTR_DYNAMIC` property, its getters |
| 0x30 | two 16-byte member-function pointers | `setter`, `setcount` | the setters of an `ATTR_DYNAMIC` property, filled by `mappingObject` |

## Objects

After the database come the objects, read by `readClass`. Each starts with a `u32` `MtSerializer::CLASSDATA`:

| Bits | Field | Meaning |
| --- | --- | --- |
| 0 | `inst` | 1 when the object's contents follow here; 0 for a reference to an object already read |
| 1-15 | `type` | the index of its `OBJECTDATA`; 32,767 (`OBJECTDATA_NULL`) is a null pointer |
| 16-31 | `id` | the object's slot, below `max_object_id` |

For an instance, the reader creates the object from the type's DTI (or uses the object the caller passed, when it is of that kind), reads a size of pointer width (8 bytes on the PS4), then one value per property record in order. The first object is the root.

## The algorithm

XFS follows no outside standard: it is [MT](../glossary.md#mt)'s reflection format, the binary form of the `MtProperty` lists each class declares ([Properties](../../explanation/architecture/concepts.md#properties)). No compression or cipher applies inside it; an XFS file that travels in an archive is compressed and encrypted as an archive entry ([Archive](archive.md#the-algorithms)). Its references are object numbers (`CLASSDATA.id`), so a graph with shared or cyclic pointers writes each object once.

| | |
| --- | --- |
| Evidence | `MtSerializer::HEADER`, `OBJECTDATA`, `PROPERTYDATA`, `CLASSDATA` (DWARF, [`MT/MtSerializer.h`](/recompilation/src/MT/MtSerializer.h)); `MtSerializer::deserializeBinary` (0xdcb1f0) |
| On disk | the magic `XFS\0` in all 7,822 PC files the [harness](../glossary.md#harness) reads, and 64,972 pointer-sized properties, every one 4 bytes on the PC |

## PS4 and PC

The [PC client](../glossary.md#pc-client)'s XFS files are 32-bit: the offset slots are 4 bytes and the property records smaller, since the PC's pointers and member-function pointers are smaller. The PS4 reader cannot read them as they are, so the reconstruction's host converts them (`xfs::to_ps4`) for the 22 classes the resource [census](../glossary.md#census) counts as 32-bit XFS ([PS4 and PC layouts](../../explanation/resources/ps4-and-pc.md)). Every PC XFS file the census read has major version 15.
