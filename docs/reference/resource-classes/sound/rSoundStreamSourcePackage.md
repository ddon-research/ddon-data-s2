---
status: partial
---

# rSoundStreamSourcePackage

A package holding the stream sources of one stream request, opened under the request's own path when the sound system uses packages *(from `rSoundStreamRequest::load`, which creates it with the request's path, and its `read`, which offsets reads into the package; the package's file layout is not in the evidence)*.

## At a glance

| | |
| --- | --- |
| Extension | none recorded |
| Version | none; client build 02020005 |
| [Base chain](../../glossary.md#base-chain) | `rSoundStreamSourcePackage : rSoundSource : cResource : MtObject` |
| Category | [Sound](index.md) |
| Header | [`recompilation/src/XFramework/rSoundStreamSourcePackage.h`](/recompilation/src/XFramework/rSoundStreamSourcePackage.h) |

## Status

!!! warning "Partial"
    Not one of the 291 resource roots, and the PC corpus has no file for it: the [harness](../../glossary.md#harness) places a [placeholder](../../glossary.md#placeholder) each time a class asks for one (1,322 from stream requests). Its load has a proven [body](../../glossary.md#body), which was not read for this page.

| | |
| --- | --- |
| In scope | not a root (reached through `rSoundStreamRequest::mpStreamSourcePackage`) |
| Files | none in the corpus |
| [Load and save](../../glossary.md#load-and-save) code | load: out-of-line (0x12f80e0) |
| Status | not counted by the census |

## Inner workings

`rSoundStreamSourcePackage::read` (0x12f8200) reads through `rSoundSource::read` and then moves `mFilePosition` by the source's offset in the package. `rSoundStreamRequest::load` asks it for a source's parameters with `setSourceParamFromPackage`.

## References

```mermaid
--8<-- "diagrams/classes-soundstreamsourcepackage.mmd"
```

Blue: framework classes (`XFramework` headers); green: game classes (`DD_ONLINE` headers). No file node: the class has no [extension](../../glossary.md#extension) recorded. An arrow points from a holder to what it holds or reads, labelled with its edge kinds (member, inner, load-call, file path, [DTI](../../glossary.md#dti) in files). The archive and index classes are left out.

| Direction | Class | Kind |
| --- | --- | --- |
| base | [rSoundSource](rSoundSource.md) | its base class |
| held by | [rSoundStreamRequest](rSoundStreamRequest.md) | member `mpStreamSourcePackage` at 0xf0; created in its load |
| requested by | [rScheduler](../event-and-camera/rScheduler.md), [rSoundAreaInfo](rSoundAreaInfo.md), [rStageInfo](../stage-and-map/rStageInfo.md), [rZone](../stage-and-map/rZone.md) | inner resources through their stream requests (placeholders) |

## Sample files

The PC client's archives hold no file of this class, so its text dump has no sample document.
