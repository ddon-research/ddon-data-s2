# Versions and extensions

How a resource class names its file type and checks the file's version, family by family, for the PS4 client build 02020005. The per-class values are on the per-class pages ([Resource classes](resource-classes/index.md)); the counts here are the resource [census](glossary.md#census) over the 291 resource classes.

!!! warning "Partial"
    An [extension](glossary.md#extension) is the literal the class's own `getExt` returns in the reconstructed bodies. A version is a constant in the class's code: a `DATA_VERSION` enumerator, a `getDataVersion()` literal or a comparison in its `load`. The census found a constant for 265 classes (160 [rTbl2](glossary.md#rtbl2) and 105 others) and none for 25 (the 291st, `rAcquirement`, is not a class); it compares constants with up to 64 sampled files per extension.

## Extensions

`cResource::getExt()` ([vtable slot](glossary.md#vtable-slot) 7, the entry, counted from 0, of the class's virtual function table that a call through a base-class pointer reaches) returns the extension without a dot. The most-derived class's override decides. `sResource` appends it to the path to build the file name ([Resource lifecycle](../explanation/resources/lifecycle.md#creating-and-loading)), and its type table maps an extension back to a class. Extensions are mixed case in places, for example `damage_spAdj` and `oIp`; the [PC client](glossary.md#pc-client)'s files match them only when compared without case. `rAcquirement` has no extension: in [DWARF](glossary.md#dwarf) it is a namespace, not a class.

## Versions by family

| Family | Where the version is | Checked by |
| --- | --- | --- |
| rTbl2 (160 classes) | `u32` at 0x0 | `rTbl2<T>::loadRoot`: equal to `getDataVersion()` or the load fails ([rTbl2](formats/rtbl2.md)) |
| [XFS](glossary.md#xfs) | `u16` at 0x6, the XFS minor version; `u16` at 0x4 is the serializer's own, 15 | `MtSerializer::deserializeBinary`: equal to the version the class passes, its `DATA_VERSION` ([XFS](formats/xfs.md)) |
| Archive | `u16` at 0x4 | `rArchive::load`: equal to 7 ([Archive](formats/archive.md)) |
| Own layout | mostly `u16` or `u32` at 0x4, after a magic | the class's own `load`; for example `rGUIMessage` 0x10302, `rLayout` 0x75, `rCollision` 2011120600 |

## Where the code and the files disagree

| Class | Code | PC files |
| --- | --- | --- |
| `rStageAdjoinList` | its load accepts version 4 (the `u32` at 0x4) | 8 of 297 files hold 3; the reconstruction's host translates them |
| `rTexture` | `DATA_VERSION = 157`; the header's `version` is the low 16 bits of the `u32` at 0x4, which `getDataVersion()` sets to 0x2000 \| 157 (0x209d) with the sRGB flag and 0xa000 \| 157 without | 0x209d in 62 of 64 (`u32` at 0x4 0x2000209D, the other bits `attr`, `prebias` and `type`) |
| `rGUIMapSetting` | `DATA_VERSION = 4`, but its load compares with 6 | 6 at `u16` 0x4 in 64 of 64 |

## Classes with no version found

25 classes, most of them sound and GUI files: `rAIPawnAutoMotionTbl`, `rActorLight`, `rEffectProvider`, `rGUIFont`, `rGUIIconInfo`, `rLayoutGroupParamList`, `rMagicCommandList`, `rOccluderEx`, `rQuestList`, `rScenario`, `rSoundAttributeSe`, `rSoundBank`, `rSoundBossBgm`, `rSoundCurveSet`, `rSoundDirectionalSet`, `rSoundEQ`, `rSoundMotionSe`, `rSoundRequest`, `rSoundReverb`, `rSoundSequenceSe`, `rSoundStreamRequest`, `rSoundSubMixer`, `rStarCatalog`, `rWeatherEffectParam`, `rWeatherStageInfo`. For `rLayoutGroupParamList`, a comparison `ver != 64` is in `rLayoutGroupParam`'s code, which the census's search did not attribute to the class.
