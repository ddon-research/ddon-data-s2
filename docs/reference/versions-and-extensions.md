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

For 25 classes the census found no version constant: no `DATA_VERSION`, no `getDataVersion()` literal and no comparison it could attribute to the class's `load`. Most of them are sound and GUI files with a layout of their own, and six read [XFS](glossary.md#xfs). Their class pages, which read each load, give a version for 23 of them: the constant has another name (`VERSION` in `rGUIFont`, `NativeFileVersion` in the sound files), the load passes it as a literal (`rScenario`'s 6), or, for `rLayoutGroupParamList`, the comparison `ver != 64` is in `rLayoutGroupParam`'s code. Only `rAIPawnAutoMotionTbl` and `rMagicCommandList` check none.

| Class | Family | Version, from its class page |
| --- | --- | --- |
| [rAIPawnAutoMotionTbl](resource-classes/ai-and-fsm/rAIPawnAutoMotionTbl.md) | own layout | none checked by the load |
| [rActorLight](resource-classes/game-data-tables/rActorLight.md) | own layout, through `rTable` | `u16` at 0x4 = 1 (`cActorLight::DATA_VERSION`), after the `rTable` magic `TBL\0` |
| [rEffectProvider](resource-classes/effect/rEffectProvider.md) | own layout | `EP_VERSION = 20` (`u32` at 0x4, after the magic `epv\0`) |
| [rGUIFont](resource-classes/gui-and-text/rGUIFont.md) | own layout | 0x10c06 (68,614, `VERSION`): `u32` at 0x4 after the magic `GFD\0` (0x444647) |
| [rGUIIconInfo](resource-classes/gui-and-text/rGUIIconInfo.md) | own layout | 0x10000 (65,536, `VERSION`): `u32` at 0x4 after the magic `GII\0` (0x494947) |
| [rLayoutGroupParamList](resource-classes/stage-and-map/rLayoutGroupParamList.md) | own layout | 64 (`u32` at 0x4, after the magic `gpl\0`) |
| [rMagicCommandList](resource-classes/game-data-other/rMagicCommandList.md) | own layout | none |
| [rOccluderEx](resource-classes/stage-and-map/rOccluderEx.md) | XFS | `DATA_VERSION` 1, as the [XFS](formats/xfs.md) minor version (`u16` at 0x6) |
| [rQuestList](resource-classes/game-data-other/rQuestList.md) | XFS | [XFS](glossary.md#xfs) 15, minor version 117 (`DATA_VERSION`, whose value [DWARF](glossary.md#dwarf) does not give) |
| [rScenario](resource-classes/event-and-camera/rScenario.md) | XFS | 6, the XFS minor version (`u16` at 0x6) |
| [rSoundAttributeSe](resource-classes/sound/rSoundAttributeSe.md) | XFS | 3, the XFS minor version (`u16` at 0x6) |
| [rSoundBank](resource-classes/sound/rSoundBank.md) | own layout | `mVersion` (`u32` at 0x4, after the magic `SBKR`) |
| [rSoundBossBgm](resource-classes/sound/rSoundBossBgm.md) | own layout | `NativeVersion` 1 (`u32` at 0x4, after the magic `SBB\0`) |
| [rSoundCurveSet](resource-classes/sound/rSoundCurveSet.md) | own layout | `NativeFileVersion = 2` (`u32` at 0x4, after the magic `SCSR`) |
| [rSoundDirectionalSet](resource-classes/sound/rSoundDirectionalSet.md) | own layout | `NativeFileVersion = 2` (`u32` at 0x4, after the magic `SDSR`) |
| [rSoundEQ](resource-classes/sound/rSoundEQ.md) | own layout | `NativeFileVersion = 1`: `HEADER::Version`, a `u8` at 0x4 after the magic `EQUR` (`NativeFileMagic`) |
| [rSoundMotionSe](resource-classes/sound/rSoundMotionSe.md) | XFS | 9, the XFS minor version (`u16` at 0x6) |
| [rSoundRequest](resource-classes/sound/rSoundRequest.md) | own layout | `NativeFileVersion = 3` (`u32` at 0x4, after the magic `SRQR`) |
| [rSoundReverb](resource-classes/sound/rSoundReverb.md) | own layout | `NativeFileVersion = 1`: `HEADER::Version`, a `u8` at 0x4 after the magic `REVR` (`NativeFileMagic`) |
| [rSoundSequenceSe](resource-classes/sound/rSoundSequenceSe.md) | XFS | 1, the XFS minor version (`u16` at 0x6) |
| [rSoundStreamRequest](resource-classes/sound/rSoundStreamRequest.md) | own layout | `NativeFileVersion = 2` (`u32` at 0x4, after the magic `STQR`) |
| [rSoundSubMixer](resource-classes/sound/rSoundSubMixer.md) | own layout | `NativeFileVersion = 1` (`u32` at 0x4, after the magic `SMXR`) |
| [rStarCatalog](resource-classes/stage-and-map/rStarCatalog.md) | own layout | 0 (`u32` at 0x4, after the magic `STAR`) |
| [rWeatherEffectParam](resource-classes/effect/rWeatherEffectParam.md) | own layout | 3 (`u32` at 0x4, after the magic `wep\0`), a constant in the load |
| [rWeatherStageInfo](resource-classes/stage-and-map/rWeatherStageInfo.md) | own layout | `DATA_VERSION` 7 (`u32` at 0x4, after `MAGIC_NUM = 0x5f495357`, `WSI_`) |
