---
status: partial
---

# rTexDetailEdit

Per-texture detail settings: a list of texture paths, each with a form, a type and whether it ignores the detail limit *(inferred from the members `mPath`, `mForm`, `mType`, `mIgnoreLimit`)*. The scene's texture detail feeds the mip bias of [rTexture](rTexture.md) (`sScene::getTextureDetail`). One file, `base/etc/ddo_texture_detail.tde`.

## At a glance

| | |
| --- | --- |
| Extension | `.tde` |
| Version | `DATA_VERSION` 6, as the [XFS](../../formats/xfs.md) minor version (`u16` at 0x6); the PC file is XFS 15.6 |
| DTI id | `0x6f62d575` |
| Base chain | `rTexDetailEdit : cResource : MtObject` |
| Category | [Texture and material](index.md) |
| Header | `recompilation/src/DD_ONLINE/prog/rTexDetailEdit.h` |

## Status

!!! warning "Partial"
    Out of the census's scope only because its PC file is 32-bit XFS. After the host translates it (`xfs::to_ps4`), it loads and round-trips.

| | |
| --- | --- |
| In scope | no: the PC layout differs (32-bit XFS) |
| Files | 1 loose file; 1 archive entry |
| Load and save code | load: out of line; save: out of line |
| Load | 1 of 1 file, after translation |
| Save | 1 of 1 round-trips through its own save |
| Status | out of scope; would be whole |

## Inner workings

`rTexDetailEdit::load` (0x70d660, rendered) is one call: `MtSerializer::deserializeBinary` with version 6 and `MODE_STATE`, into the object itself ([XFS](../../formats/xfs.md)). `rTexDetailEdit::save` (0x70d5d0, rendered) is `serializeBinary` with the same version and mode and the class's DTI.

## References

| Direction | Class | Kind |
| --- | --- | --- |
| names | [rTexture](rTexture.md) | 18 paths in its one file |
| held by | [rArchive](../archive-and-container/rArchive.md) | `base.arc` |

## Layout differences

The PC file is 32-bit XFS: 4-byte offsets and smaller property records. The host converts it to the PS4 layout with `xfs::to_ps4` before the PS4 load reads it ([PS4 and PC layouts](../../../explanation/resources/ps4-and-pc.md)).

## Sample files

| File | Bytes | Folder |
| --- | --- | --- |
| `nativePC/rom/base/etc/ddo_texture_detail.tde` | 1,475 | `base/etc` |
| `base.arc:etc\ddo_texture_detail` | 408 packed, 1,475 unpacked | `nativePC/rom` |
