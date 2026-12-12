---
status: partial
---

# rSoundSimpleCurve

A simple curve a sound sub-mixer uses, stored as an [XFS](../../glossary.md#xfs) object *(from the member `rSoundSubMixer::mpSimpleCurve[4]` and the XFS load; what the curve shapes is not in the evidence)*.

## At a glance

| | |
| --- | --- |
| Extension | none recorded |
| Version | 1, the XFS minor version the load passes |
| [Base chain](../../glossary.md#base-chain) | `rSoundSimpleCurve : cResource : MtObject` |
| Category | [Sound](index.md) |
| Header | [`recompilation/src/DD_ONLINE/prog/rSoundSimpleCurve.h`](/recompilation/src/DD_ONLINE/prog/rSoundSimpleCurve.h) |

## Status

!!! warning "Partial"
    Not one of the 291 resource roots, so the census has no row for it and no file of it was counted or run.

| | |
| --- | --- |
| In scope | not a root (reached through `rSoundSubMixer::mpSimpleCurve`) |
| [Load and save](../../glossary.md#load-and-save) code | load: out-of-line; save: out-of-line |
| Status | not counted by the census |

## Inner workings

`rSoundSimpleCurve::load` (0x6fd4f0) deserializes an [XFS](../../formats/xfs.md) database into `this` with an `MtSerializer` (64 KiB), version 1, `MODE_STATE`, then calls `updateData`. `rSoundSimpleCurve::save` (0x6fd590) serializes `this` as version 1 with the class's [DTI](../../glossary.md#dti).

## References

| Direction | Class | Kind |
| --- | --- | --- |
| held by | [rSoundSubMixer](rSoundSubMixer.md) | member `mpSimpleCurve[4]` at 0xf8 |

## Sample files

The PC client's archives hold no file of this class, so its text dump has no sample document.
