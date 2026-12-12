---
status: partial
---

# rGUIPhotoFrame

A table of photo frames for the GUI: each record names a frame and the resource that draws it *(the purpose is [inferred](../../glossary.md#inferred) from the class and member names)*. It is not one of the [census](../../glossary.md#census)'s 291 [roots](../../glossary.md#root): no file of it was found, and the reconstruction's sources hold no header for it.

## At a glance

| | |
| --- | --- |
| Extension | `.pho` (`rGUIPhotoFrame::getExt`) |
| Version | 1 (`rGUIPhotoFrame::getDataVersion`) |
| [DTI](../../glossary.md#dti) id | `0x689cd6d5` (in `lng_jpn.lrc`; it matches the DTI rule below) |
| Category | [GUI and text](index.md) |

## Status

!!! warning "Partial"
    The class's code is in the PS4 client, but no file of it was found: the language resource table names its DTI, the census found no `.pho` file, and the PC client's archives hold none.

| | |
| --- | --- |
| In scope | not a root |
| Status | code read, no file |

## Inner workings

`rGUIPhotoFrame` is an `rTbl2` of `cGUIPhotoFrameRes` records (24 bytes: `MtObject`, then `mFrameName` and `mResourceName`, both `MtString`). `rGUIPhotoFrame::loadData` (0x67db70) reads a record as two strings of up to 256 bytes, the frame's name and then the resource's name. Which screen loads a `.pho` file is still open: the photo screen, `uGUIPhoto`, loads its frame (`mPhotoFrame`) through a texture archive loader, and whether that path reaches this class was not traced.

## References

| Direction | Class | Kind |
| --- | --- | --- |
| loaded or held by | [rLanguageResIDConverter](../archive-and-container/rLanguageResIDConverter.md) | DTI in files: 1 in `lng_jpn.lrc` (kept here although under 3: it is the only evidence) |

## Algorithms

The DTI id is the class name's CRC-32 with the final inversion left out (JAMCRC), masked to 31 bits; for this name it gives `0x689cd6d5`, the id in the file.

## Sample files

The PC client's archives hold no file of this class, so its text dump has no sample document.
