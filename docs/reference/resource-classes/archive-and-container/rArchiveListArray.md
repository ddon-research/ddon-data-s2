---
status: reconstructed
---

# rArchiveListArray

An index of archives and the resources in them: a list of tags, each with an archive path and an array of nodes naming resources by DTI id and path, so the game can find which [rArchive](rArchive.md) holds a resource *(inferred from the members `Tag`, `mpArcPath`, `mpNodeArray` and the 1,527 archive paths in its files)*. 256 files, `ala/ala/00.ala` to `ff.ala`, and a launcher set.

## At a glance

| | |
| --- | --- |
| Extension | `.ala` |
| Version | `DATA_VERSION` 11 (`u32` at 0x0, before `MagicNo`) |
| DTI id | `0x04640630` |
| Base chain | `rArchiveListArray : cResource : MtObject` |
| Category | [Archive and container](index.md) |
| Header | `recompilation/src/DD_ONLINE/prog/rArchiveListArray.h` |

## Status

| | |
| --- | --- |
| In scope | yes: the host translates the PC layout at staging (32-bit record tables, `pc32`) |
| Files | 256 loose files; 256 archive entries |
| Load and save code | load: out of line; save: absent |
| Load | 256 of 256 files, after translation |
| Save | 256 of 256 round-trip through a derived save |
| Status | whole |

## Inner workings

`rArchiveListArray::load` (0x642d00, a recorded body) allocates one buffer for the whole file into `mpHeader` and reads:

1. The `stHeader`: `Version` (11), `MagicNo`, `ConvHash`, `TagNum`, `TargetTagNo`.
2. The rest of the file into `Tag[]`. For each of the `TagNum` tags, the stored offsets `mpNodeArray` and `mpArcPath` become pointers into the buffer, and each node's `mpDbgResData` is cleared.

The game cannot write these files; the derived save is written by hand.

## Sample values

`nativePC/rom/ala/ala/00.ala` (17,422 bytes): 123 records in the extractor's `Tag` list, the first 5 shown. Decoded by ddon-extractor's JSON export: the harness's field dump does not cover this file, so the columns are the extractor's names, not the layout's members.

| `ArcPath` | `ArcPathPointer` | `Group` | `NodeArray` | `NodeArrayPointer` | `NodeNum` | `TagId` | `Type` |
| --- | --- | --- | --- | --- | --- | --- | --- |
| "om\om502508" | 14560 | 0 | [3 entries] | 2968 | 3 | 52889600 | 0 |
| "stage\st0123\lot\st0123_16m19n" | 14572 | 0 | [6 entries] | 3040 | 6 | 144075904 | 0 |
| "event\st0572\st0572ev000" | 14603 | 0 | [12 entries] | 3184 | 12 | 151132928 | 0 |
| "om\om502300" | 14628 | 0 | [1 entries] | 3472 | 1 | 158465152 | 0 |
| "ui\02_map\map\rm002\rm002_m02_0101_0000" | 14640 | 0 | [1 entries] | 3496 | 1 | 316216704 | 0 |

## References

| Direction | Class | Kind |
| --- | --- | --- |
| names | [rArchive](rArchive.md) | 1,527 paths and 159 DTI ids in 12 of 24 sampled files |
| names | 104 more classes | DTI ids, such as [rLayout](../stage-and-map/rLayout.md) 1,313, [rModel](../model-and-mesh/rModel.md) 407, [rTexture](../texture-and-material/rTexture.md) 402 (with 132 paths), [rCollision](../collision-and-physics/rCollision.md) 276 |
| named by | [rLanguageResIDConverter](rLanguageResIDConverter.md) | 128 DTI ids in its one file |
| held by | [rArchive](rArchive.md) | `ala.arc`, `launcher/ala.arc` |

## Layout differences

`cArchiveListTag::mpNodeArray` and `mpArcPath` are offsets in pointer-sized slots: 4 bytes in the PC files, 8 in the PS4 layout. The host widens the records with `pc32` before the PS4 load reads them ([PS4 and PC layouts](../../../explanation/resources/ps4-and-pc.md)).

## Sample files

| File | Bytes | Folder |
| --- | --- | --- |
| `nativePC/rom/ala/ala/00.ala` | 17,422 | `ala/ala` |
| `nativePC/rom/launcher/ala/ala_launcher/2a.ala` | 16 | `launcher/ala/ala_launcher` |
| `ala.arc:ala\00` | 6,448 packed, 17,422 unpacked | `nativePC/rom` |
