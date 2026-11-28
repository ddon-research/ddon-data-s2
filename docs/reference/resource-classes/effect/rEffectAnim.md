---
status: reconstructed
---

# rEffectAnim

A texture animation for effects: a parameter block of sequences that the effect lists and 2D effects play on their particles *(inferred from the members `mSeqNum`, `mOptionFlag`, its use by `rEffectList::ResourceInfo::mpAnim`, and the files' folder `effect/tex`)*.

## At a glance

| | |
| --- | --- |
| Extension | `.ean` |
| Version | 0x20120224 (`u32` at 0x4, after the magic `EAN\0`), a constant in the load |
| DTI id | `0x4e397417` |
| Base chain | `rEffectAnim : cResource : MtObject` |
| Category | [Effect](index.md) |
| Header | `recompilation/src/XFramework/rEffectAnim.h` |

## Status

| | |
| --- | --- |
| In scope | yes: no layout difference recorded |
| Files | 11,125 loose files; 11,125 archive entries |
| Load and save code | load: out of line; save: out of line |
| Load | 11,125 of 11,125 files |
| Save | own 11,125 of 11,125 |
| Status | whole |

## Inner workings

`rEffectAnim::load` (0x11f29e0, an approximate body) reads the whole file into a temporary buffer and checks its 16-byte `EAN_HEADER`:

1. `Magic` must be 0x4e4145 (`EAN\0`) and `Version` 0x20120224; a `ParamBuffSize` of 0 fails the load.
2. It frees any previous parameter buffer, allocates and clears `ParamBuffSize` bytes and copies the data after the header into them (`mParamBuffSize`).
3. `mSeqNum` takes the header's `SeqNum` (`u32` at 0xc); the low 24 bits of the sequence count and a flag for a non-zero `OptionFlag` are packed into the word at 0x74.

The approximate body reaches the buffer pointer at 0x78 and the packed word at 0x74 by offset. `rEffectAnim::save` (0x11f2b70, an approximate body) writes the 16-byte header (magic, version, `ParamBuffSize`, `SeqNum`, `OptionFlag`) and the buffer, and succeeds when every byte is written.

## References

```mermaid
--8<-- "diagrams/classes-effectanim.mmd"
```

Blue: framework classes (`XFramework` headers); green: game classes (`DD_ONLINE` headers); amber: the file. An arrow points from a holder to what it holds or reads, labelled with its edge kinds (member, inner, load-call, file path, DTI in files). The archive and index classes are left out.

| Direction | Class | Kind |
| --- | --- | --- |
| held by | [rEffectList](rEffectList.md) | member `ResourceInfo::mpAnim` at 0x20; created in `createParticleResources` (0x11f2fa0); 161 paths in 23 of 24 sampled files; 52,480 inner loads |
| loaded by | [rEffect2D](rEffect2D.md) | load-call in `ResourceInfo::checkCreate`; 126 paths |
| loaded by | [rEffectProvider](rEffectProvider.md), [rScheduler](../event-and-camera/rScheduler.md), [rStageInfo](../stage-and-map/rStageInfo.md) | inner resources (13,506, 318 and 529 loads) |
| held by | [rArchive](../../formats/archive.md) | entries such as `Human.arc` and `character_edit_select.arc` |

## Sample files

| File | Bytes | Folder |
| --- | --- | --- |
| `nativePC/rom/EM/EM010100/effect/tex/cm/t_cm00_00.ean` | 2,424 | `EM/EM010100/effect/tex/cm` |
| `nativePC/rom/EM/EM018401/effect/tex/cm/t_cm09_00.ean` | 1,616 | `EM/EM018401/effect/tex/cm` |
| `Human.arc:effect\tex\cm\t_cm00_00` | 608 packed, 2,424 unpacked | `nativePC/rom` |
