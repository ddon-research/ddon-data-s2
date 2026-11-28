---
status: reconstructed
---

# rGUIFont

A bitmap font for the GUI: its metrics, the glyph table (character code, texture page and cell) and the path of the texture pages; a dynamic font also lays glyphs out into textures it creates at run time ([GUI](../../../explanation/architecture/gui.md)).

## At a glance

| | |
| --- | --- |
| Extension | `.gfd` |
| Version | 0x10c06 (68,614, `VERSION`): `u32` at 0x4 after the magic `GFD\0` (0x444647); the same in 64 of 64 sampled files |
| [DTI](../../glossary.md#dti) id | `0x2d462600` |
| Base chain | `rGUIFont : cResource : MtObject` |
| Category | [GUI and text](index.md) |
| Header | `recompilation/src/XFramework/rGUIFont.h` |

## Status

| | |
| --- | --- |
| In scope | yes: no whole-root line in `format-census.txt` |
| Files | 88 loose; 88 archive entries, each with a loose twin |
| [Load and save](../../glossary.md#load-and-save) code | load: out-of-line; save: out-of-line |
| Load | 88 of 88 |
| Save | own 88 of 88 |
| [Status](../../glossary.md#whole) | whole |

## Inner workings

`rGUIFont::load` (0x1215e10, a [recorded body](../../glossary.md#body)) reads, after the magic and `mVersion`: `mAttr`, `mSuffix`, `mFontType`, `mFontSize`, `mTextureNum`, `mCharNum`, `mDescentNum` (`u32` each), `mMaxAscent` and `mMaxDescent` (`f32`); then `mDescentNum` floats into `mpDescent`; a length and the texture path `mpTexturePath`; and `mCharNum` 16-byte `CHAR` records into `mpChar` (code; texture index and u, v; offset and cell size; width, descent index and flags, as bit fields). When the font is dynamic (`mAttr` bit 0) it also reads the dynamic texture count, size, format and misc word and `mCharNum` 12-byte `SRC_CHAR` records, and creates the dynamic textures. It then loads the texture pages as [rTexture](../texture-and-material/rTexture.md) resources from the path.

`rGUIFont::save` (0x1216620) writes the same fields in the same order, the dynamic part only when `mAttr` bit 0 is set.

## Data model

<!-- data-model:generated begin -->
The classes `rGUIFont` holds its data in, from the DWARF layout records: 3 types with 20 fields, 2 of them created by its own code. This block is generated (`cargo xtask data-model`); the *Meaning* and *Places* cells and the text outside it are written by hand.

```mermaid
--8<-- "diagrams/data-model-rGUIFont.mmd"
```

Green: game classes, the resource class and the classes its data is held in; blue: the MT framework; amber: the other resources a member names. A hollow arrow points from a class to its base; a filled diamond marks a member the class holds by value, a plain arrow a pointer member (the members' names on the arrow); a dashed arrow a kind the class's own code creates.

### The kinds of data

| Kind | Places | Bases | Fields |
| --- | --- | --- | --- |
| `rGUIFont::CHAR` |  |  | 13 |
| `rGUIFont::MyDTI` |  | `MtDTI` | 0 |

### Fields of `rGUIFont`

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x70 | `mDynamicCharTW` | `u32` |  |  |
| 0x70 | `mDynamicCharTH` | `u32` |  |  |
| 0x70 | `mDynamicTextureNum` | `u32` |  |  |
| 0x70 | `mDynamicTextureSize` | `u32` |  |  |
| 0x74 | `mDynamicLineNum` | `u32` |  |  |
| 0x74 | `mRequestStartIndex` | `u32` |  |  |
| 0x74 | `padding` | `u32` |  |  |
| 0x78 | `mDynamicTextureFormat` | `nDraw::FORMAT_TYPE` |  |  |
| 0x7c | `mDynamicTextureMisc` | `u32` |  |  |
| 0x80 | `mpSourceChar` | `rGUIFont::SRC_CHAR*` |  |  |
| 0x88 | `mpDynamicTexture` | `nDraw::Texture* *` |  |  |
| 0x90 | `mpRequestLayoutCharList` | `rGUIFont::SRC_CHAR* *` |  |  |
| 0x98 | `mpLayoutCharList` | `rGUIFont::SRC_CHAR* *` |  |  |
| 0xa0 | `mLayoutCharCount` | `u32` |  |  |
| 0xa4 | `mLayoutStatus` | `u32` |  |  |
| 0xa8 | `mLayoutingTextureIndex` | `u32` |  |  |
| 0xb0 | `mpLayoutTexture` | `rTexture*` |  |  |
| 0xb8 | `mVersion` | `u32` |  |  |
| 0xbc | `mTextureNum` | `u32` |  |  |
| 0xc0 | `mCharNum` | `u32` |  |  |
| 0xc4 | `mDescentNum` | `u32` |  |  |
| 0xc8 | `mpDescent` | `f32*` |  |  |
| 0xd0 | `mpChar` | `rGUIFont::CHAR*` |  |  |
| 0xd8 | `mpTexturePath` | `MT_CTSTR` |  |  |
| 0xe0 | `mpTexture` | `rTexture* *` |  |  |
| 0xe8 | `mpLayoutNext` | `rGUIFont*` |  |  |
| 0xf0 | `mFontType` | `u32` |  |  |
| 0xf0 | `mFontSize` | `u32` |  |  |
| 0xf0 | `mSuffix` | `u32` |  |  |
| 0xf4 | `mAttr` | `u32` |  |  |
| 0xf8 | `mMaxAscent` | `f32` |  |  |
| 0xfc | `mMaxDescent` | `f32` |  |  |

### Nested types

#### `rGUIFont::CHAR`

A struct of 16 bytes (0x10); no base.

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x0 | `code` | `u32` |  |  |
| 0x4 | `textureIndex` | `u32` |  |  |
| 0x4 | `u` | `u32` |  |  |
| 0x4 | `v` | `u32` |  |  |
| 0x8 | `offset` | `u32` |  |  |
| 0x8 | `tw` | `u32` |  |  |
| 0x8 | `th` | `u32` |  |  |
| 0xc | `w` | `u32` |  |  |
| 0xc | `descentIndex` | `u32` |  |  |
| 0xc | `isValid` | `u32` |  |  |
| 0xc | `requestLayout` | `u32` |  |  |
| 0xc | `invisible` | `u32` |  |  |
| 0xc | `padding` | `u32` |  |  |

#### `rGUIFont::MyDTI`

A class of 56 bytes (0x38); bases `MtDTI`.

No data members.

#### `rGUIFont::SRC_CHAR`

A struct of 12 bytes (0xc); no base.

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x0 | `textureIndex` | `u32` |  |  |
| 0x0 | `u` | `u32` |  |  |
| 0x0 | `v` | `u32` |  |  |
| 0x4 | `index` | `u32` |  |  |
| 0x4 | `padding` | `u32` |  |  |
| 0x8 | `layoutNext` | `u32` |  |  |
| 0x8 | `requestNext` | `u32` |  |  |

### Enums

#### `rGUIFont::FONT_TYPE`

| Enumerator | Value | Meaning |
| --- | --- | --- |
| `FONT_TEXTURED` | 0 |  |
| `FONT_IMAGE_BASED` | 1 |  |
| `FONT_MARGE_TEXTURE` | 2 |  |
| `FONT_TYPE_NUM` | 3 |  |

#### `rGUIFont::LAYOUT_STATUS`

| Enumerator | Value | Meaning |
| --- | --- | --- |
| `LAYOUT_NONE` | 0 |  |
| `LAYOUT_LOAD_PREPARE` | 1 |  |
| `LAYOUT_LOAD` | 2 |  |
| `LAYOUT_WAITING` | 3 |  |
| `LAYOUT_LAYOUTING` | 4 |  |

#### `rGUIFont::SUFFIX`

| Enumerator | Value | Meaning |
| --- | --- | --- |
| `SUFFIX_NONE` | 0 |  |
| `SUFFIX_ID` | 1 |  |
| `SUFFIX_HQ` | 2 |  |
| `SUFFIX_ID_HQ` | 3 |  |
| `SUFFIX_IDL` | 4 |  |
| `SUFFIX_IDL_HQ` | 5 |  |
| `SUFFIX_AM_NOMIP` | 6 |  |
| `SUFFIX_DUMMY3` | 7 |  |
| `SUFFIX_NUM` | 8 |  |

#### `rGUIFont::TEXTURE_SIZE`

| Enumerator | Value | Meaning |
| --- | --- | --- |
| `TEXTURE_SIZE_256_256` | 0 |  |
| `TEXTURE_SIZE_512_256` | 1 |  |
| `TEXTURE_SIZE_512_512` | 2 |  |
| `TEXTURE_SIZE_1024_512` | 3 |  |
| `TEXTURE_SIZE_1024_1024` | 4 |  |
| `TEXTURE_SIZE_2048_1024` | 5 |  |
| `TEXTURE_SIZE_2048_2048` | 6 |  |
| `TEXTURE_SIZE_64_64` | 7 |  |
| `TEXTURE_SIZE_128_64` | 8 |  |
| `TEXTURE_SIZE_128_128` | 9 |  |
| `TEXTURE_SIZE_256_128` | 10 |  |
| `TEXTURE_SIZE_4096_1024` | 11 |  |
| `TEXTURE_SIZE_4096_2048` | 12 |  |
| `TEXTURE_SIZE_4096_4096` | 13 |  |
| `TEXTURE_SIZE_NUM` | 14 |  |

### Other resources it names

- `rGUIFont`
- [`rTexture`](../texture-and-material/rTexture.md)

### Readers

- `cGUIMessageAnalyzer::pushTagFont` (`rCharacterEditCameraParam/cGUIMessageAnalyzer.cpp`)
- `cGUIObjMessage::getFont` (`shared/cGUIObject.cpp`)
- `rGUI::clear` (`rGUI/rGUI.cpp`)
- `rGUI::setData` (`rGUI/rGUI.cpp`)
- `sGUI::callbackInvalidCharacter` (`shared/sGUI.cpp`)
- `sGUI::getFont` (`shared/sGUI.cpp`)
- `sGUI::setFont` (`shared/sGUI.cpp`)
- `sGUI::setIconFont` (`shared/sGUI.cpp`)
- `sGUI::setRubyFont` (`shared/sGUI.cpp`)
- `sGUI::updateDynamicFont` (`shared/sGUI.cpp`)
- `sGUIExt::callbackInvalidCharacter` (`shared/sGUIExt.cpp`)
- `sGUIExt::setupIconFont` (`shared/sGUIExt.cpp`)
- `uGUIBase::autoWrapMessage` (`shared/uGUIBase.cpp`)

<!-- data-model:generated end -->

### Statistics

<!-- data-model:statistics begin -->
<!-- data-model:statistics end -->

## References

| Direction | Class | Kind |
| --- | --- | --- |
| loads or holds | [rTexture](../texture-and-material/rTexture.md) | member `mpLayoutTexture` @0xb0 and `mpTexture`; load-call in `load` (`rGUIFont.cpp:160`); 271 loaded by the harness |
| loads or holds | [rGUIFont](rGUIFont.md) | path: the font's own path in 24 of 24 sampled files |
| loaded or held by | [rGUI](rGUI.md) | member `FONT::pFont`; load-call in `rGUI::setData`; paths in 17 of 24 sampled `.gui` |
| loaded or held by | [rArchive](../archive-and-container/rArchive.md) | inner: archive entries, 88 loaded by the harness |
| loaded or held by | [rLanguageResIDConverter](../archive-and-container/rLanguageResIDConverter.md) | DTI in files: 4 in `lng_jpn.lrc` |

## Sample files

| File | Bytes | Folder |
| --- | --- | --- |
| `nativePC/rom/browser_font_win/ui/00_font/ddo_font_jpn_win.gfd` | 117,304 | `browser_font_win/ui/00_font` |
| `nativePC/rom/ui/uGUIGauge/ui/00_font/ddo_font_vivi02.gfd` | 287 | `ui/uGUIGauge/ui/00_font` |
| `browser_font_win.arc:ui\00_font\ddo_font_jpn_win` | 27,528 packed, 117,304 unpacked | `.` |
