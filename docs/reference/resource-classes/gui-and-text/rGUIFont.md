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
| [Base chain](../../glossary.md#base-chain) | `rGUIFont : cResource : MtObject` |
| Category | [GUI and text](index.md) |
| Header | [`recompilation/src/XFramework/rGUIFont.h`](/recompilation/src/XFramework/rGUIFont.h) |

## Status

| | |
| --- | --- |
| In scope | yes: no whole-root line in the format [census](../../glossary.md#census) |
| Files | 88 loose; 88 archive entries, each with a loose twin |
| [Load and save](../../glossary.md#load-and-save) code | load: out-of-line; save: out-of-line |
| Load | 88 of 88 files |
| Save | own 88 of 88 |
| [Status](../../glossary.md#whole) | whole |

## Inner workings

`rGUIFont::load` (0x1215e10, a [recorded body](../../glossary.md#recorded-body)) reads, after the magic and `mVersion`: `mAttr`, `mSuffix`, `mFontType`, `mFontSize`, `mTextureNum`, `mCharNum`, `mDescentNum` (`u32` each), `mMaxAscent` and `mMaxDescent` (`f32`); then `mDescentNum` floats into `mpDescent`; a length and the texture path `mpTexturePath`; and `mCharNum` 16-byte `CHAR` records into `mpChar` (code; texture index and u, v; offset and cell size; width, descent index and flags, as bit fields). When the font is dynamic (`mAttr` bit 0) it also reads the dynamic texture count, size, format and misc word and `mCharNum` 12-byte `SRC_CHAR` records, and creates the dynamic textures. It then loads the texture pages as [rTexture](../texture-and-material/rTexture.md) resources from the path.

`rGUIFont::save` (0x1216620) writes the same fields in the same order, the dynamic part only when `mAttr` bit 0 is set.

## Data model

A bitmap font: its characters, each a code with a place on one of the font's texture pages, and its metrics. Fonts with many characters (Japanese) also lay characters out on textures at run time, which the dynamic fields manage. *([inferred](../../glossary.md#inferred): the names)*

<!-- data-model:generated begin -->
The classes `rGUIFont` holds its data in: 3 types with 20 fields; of the types, its own code names 2 directly. Generated from the reconstruction's layout records; the *Meaning* and *Places* cells and the text outside this block are written by hand, the rest is not edited by hand.

```mermaid
--8<-- "diagrams/data-model-rGUIFont.mmd"
```

Green: game classes, the resource class and the classes its data is held in; blue: the MT framework; amber: the other resources a member names. A hollow arrow points from a class to its base; a filled diamond marks a member the class holds by value, a plain arrow a pointer member (the members' names on the arrow); a dashed arrow a kind the class's own code creates.

### The kinds of data

| Kind | Places | Bases | Fields |
| --- | --- | --- | --- |
| `rGUIFont::CHAR` | One character of the font: its code, where it sits on which texture and its size. |  | 13 |
| `rGUIFont::MyDTI` | The run-time type record; no data. | `MtDTI` | 0 |

### Fields of `rGUIFont`

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x70, bit 0 | `mDynamicCharTW` | `u32 : 12` | 12 bits | A bit-field: the width of a cell for characters drawn at run time. *(inferred: the name)* |
| 0x70, bit 12 | `mDynamicCharTH` | `u32 : 12` | 12 bits | A bit-field: the height of that cell. *(inferred: the name)* |
| 0x70, bit 24 | `mDynamicTextureNum` | `u32 : 4` | 4 bits | A bit-field: the number of run-time textures. *(inferred: the name)* |
| 0x70, bit 28 | `mDynamicTextureSize` | `u32 : 4` | 4 bits | A bit-field: their size, an `rGUIFont::TEXTURE_SIZE`. *(inferred: the name)* |
| 0x74, bit 0 | `mDynamicLineNum` | `u32 : 12` | 12 bits | A bit-field: lines per run-time texture. *(inferred: the name)* |
| 0x74, bit 12 | `mRequestStartIndex` | `u32 : 16` | 16 bits | A bit-field: where the next layout request starts. *(inferred: the name)* |
| 0x74, bit 28 | `padding` | `u32 : 4` | 4 bits | Unused bits. |
| 0x78 | `mDynamicTextureFormat` | `nDraw::FORMAT_TYPE` |  | The format of the run-time textures. *(inferred: the name)* |
| 0x7c | `mDynamicTextureMisc` | `u32` |  | Other settings of the run-time textures. *(inferred: the name)* |
| 0x80 | `mpSourceChar` | `rGUIFont::SRC_CHAR*` |  | The characters waiting to be laid out on a run-time texture. *(inferred: the name)* |
| 0x88 | `mpDynamicTexture` | `nDraw::Texture* *` |  | The run-time textures. *(inferred: the name)* |
| 0x90 | `mpRequestLayoutCharList` | `rGUIFont::SRC_CHAR* *` |  | Characters asked for since the last layout. *(inferred: the name)* |
| 0x98 | `mpLayoutCharList` | `rGUIFont::SRC_CHAR* *` |  | Characters laid out. *(inferred: the name)* |
| 0xa0 | `mLayoutCharCount` | `u32` |  | How many are laid out. *(inferred: the name)* |
| 0xa4 | `mLayoutStatus` | `u32` |  | Where the layout stands, an `rGUIFont::LAYOUT_STATUS`. *(inferred: the name)* |
| 0xa8 | `mLayoutingTextureIndex` | `u32` |  | The run-time texture being filled. *(inferred: the name)* |
| 0xb0 | `mpLayoutTexture` | `rTexture*` |  | The texture the layout draws into. *(inferred: the name)* |
| 0xb8 | `mVersion` | `u32` |  | The file's format version. |
| 0xbc | `mTextureNum` | `u32` |  | The number of texture pages in `mpTexturePath`. *(inferred: the name)* |
| 0xc0 | `mCharNum` | `u32` |  | The number of characters in `mpChar`. *(inferred: the name)* |
| 0xc4 | `mDescentNum` | `u32` |  | The number of descent values in `mpDescent`. *(inferred: the name)* |
| 0xc8 | `mpDescent` | `f32*` |  | The descent values a character's `descentIndex` picks. *(inferred: the names)* |
| 0xd0 | `mpChar` | `rGUIFont::CHAR*` |  | The font's characters, one `CHAR` each. |
| 0xd8 | `mpTexturePath` | `MT_CTSTR` |  | The paths of the font's texture pages. *(inferred: the name)* |
| 0xe0 | `mpTexture` | `rTexture* *` |  | The texture pages. *(inferred: the name)* |
| 0xe8 | `mpLayoutNext` | `rGUIFont*` |  | The next font in the layout list. *(inferred: the name)* |
| 0xf0, bit 0 | `mFontType` | `u32 : 8` | 8 bits | A bit-field: the kind of font, an `rGUIFont::FONT_TYPE`. *(inferred: the name)* |
| 0xf0, bit 8 | `mFontSize` | `u32 : 16` | 16 bits | A bit-field: the font's size in pixels. *(inferred: the name)* |
| 0xf0, bit 24 | `mSuffix` | `u32 : 8` | 8 bits | A bit-field: the file suffix, an `rGUIFont::SUFFIX`. *(inferred: the name)* |
| 0xf4 | `mAttr` | `u32` |  | The font's attributes. *(inferred: the name)* |
| 0xf8 | `mMaxAscent` | `f32` |  | The largest ascent of a character. *(inferred: the name)* |
| 0xfc | `mMaxDescent` | `f32` |  | The largest descent. *(inferred: the name)* |

### Nested types

#### `rGUIFont::CHAR`

A struct of 16 bytes (0x10); no base.

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x0 | `code` | `u32` |  | The character's code; an icon's `nGUI::ICON_INFO::code` is one too. *(inferred: the name)* |
| 0x4, bit 0 | `textureIndex` | `u32 : 8` | 8 bits | A bit-field: the texture page the glyph is on. *(inferred: the name)* |
| 0x4, bit 8 | `u` | `u32 : 12` | 12 bits | A bit-field: the glyph's x on the page. *(inferred: the name)* |
| 0x4, bit 20 | `v` | `u32 : 12` | 12 bits | A bit-field: the glyph's y on the page. *(inferred: the name)* |
| 0x8, bit 0 | `offset` | `u32 : 8` | 8 bits | A bit-field: the horizontal offset when drawn. *(inferred: the name)* |
| 0x8, bit 8 | `tw` | `u32 : 12` | 12 bits | A bit-field: the glyph's width on the page. *(inferred: the name)* |
| 0x8, bit 20 | `th` | `u32 : 12` | 12 bits | A bit-field: the glyph's height on the page. *(inferred: the name)* |
| 0xc, bit 0 | `w` | `u32 : 12` | 12 bits | A bit-field: the advance width. *(inferred: the name)* |
| 0xc, bit 12 | `descentIndex` | `u32 : 4` | 4 bits | A bit-field: an index into `mpDescent`. *(inferred: the name)* |
| 0xc, bit 16 | `isValid` | `u32 : 1` | 1 bits | A bit-field: whether the glyph exists. *(inferred: the name)* |
| 0xc, bit 17 | `requestLayout` | `u32 : 1` | 1 bits | A bit-field: whether the glyph waits for a run-time layout. *(inferred: the name)* |
| 0xc, bit 18 | `invisible` | `u32 : 1` | 1 bits | A bit-field: whether the character draws nothing (a space). *(inferred: the name)* |
| 0xc, bit 19 | `padding` | `u32 : 13` | 13 bits | Unused bits. |

#### `rGUIFont::MyDTI`

A class of 56 bytes (0x38); bases `MtDTI`.

No data members.

#### `rGUIFont::SRC_CHAR`

A struct of 12 bytes (0xc); no base.

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x0, bit 0 | `textureIndex` | `u32 : 8` | 8 bits | A bit-field: the run-time texture the glyph goes to. *(inferred: the name)* |
| 0x0, bit 8 | `u` | `u32 : 12` | 12 bits | A bit-field: its x. *(inferred: the name)* |
| 0x0, bit 20 | `v` | `u32 : 12` | 12 bits | A bit-field: its y. *(inferred: the name)* |
| 0x4, bit 0 | `index` | `u32 : 16` | 16 bits | A bit-field: the character's index in `mpChar`. *(inferred: the name)* |
| 0x4, bit 16 | `padding` | `u32 : 16` | 16 bits | Unused bits. |
| 0x8, bit 0 | `layoutNext` | `u32 : 16` | 16 bits | The next character in the layout list. *(inferred: the name)* |
| 0x8, bit 16 | `requestNext` | `u32 : 16` | 16 bits | The next character in the request list. *(inferred: the name)* |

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

- `GetFitStringWidth` (`recompilation/src/DD_ONLINE/prog/cGUIUtility.cpp`)
- `cGUIFontFilterGradationOverlay::updateDrawMTagChar` (`recompilation/src/XFramework/cGUIFontFilter.cpp`)
- `cGUIFontFilterShadow::updateDrawMTagChar` (`recompilation/src/XFramework/cGUIFontFilter.cpp`)
- `cGUIFontFilterTextureBlend::updateDrawMTagChar` (`recompilation/src/XFramework/cGUIFontFilter.cpp`)
- `cGUIInstMessage::createDrawMTagList` (`recompilation/src/XFramework/cGUIInstMessage.cpp`)
- `cGUIInstMessage::getFont` (`recompilation/src/XFramework/cGUIInstMessage.cpp`)
- `cGUIInstMessage::updateDrawMTagChar` (`recompilation/src/XFramework/cGUIInstMessage.cpp`)
- `cGUIMessageAnalyzer::addTagChar` (`recompilation/src/XFramework/cGUIMessageAnalyzer.cpp`)
- `cGUIMessageAnalyzer::addTagFont` (`recompilation/src/XFramework/cGUIMessageAnalyzer.cpp`)
- `cGUIMessageAnalyzer::addTagIcon` (`recompilation/src/XFramework/cGUIMessageAnalyzer.cpp`)
- `cGUIMessageAnalyzer::analyzeTagFont` (`recompilation/src/XFramework/cGUIMessageAnalyzer.cpp`)
- `cGUIMessageAnalyzer::analyzeTagRubyRT` (`recompilation/src/XFramework/cGUIMessageAnalyzer.cpp`)
- `cGUIMessageAnalyzer::compareMTAGUnicode` (`recompilation/src/XFramework/cGUIMessageAnalyzer.cpp`)
- `cGUIMessageAnalyzer::executeAutoWrap` (`recompilation/src/XFramework/cGUIMessageAnalyzer.cpp`)
- `cGUIMessageAnalyzer::pushTagFont` (`recompilation/src/XFramework/cGUIMessageAnalyzer.cpp`)
- `cGUIObjMessage::createDrawMTagList` (`recompilation/src/XFramework/cGUIObject.cpp`)
- `cGUIObjMessage::getFont` (`recompilation/src/XFramework/cGUIObject.cpp`)
- `cGUIObjMessage::updateDrawMTagChar` (`recompilation/src/XFramework/cGUIObject.cpp`)
- `cGUIObjText::executeMTag` (`recompilation/src/XFramework/cGUIObject.cpp`)
- `cGUIUtility::GetStringWidth` (`recompilation/src/DD_ONLINE/prog/cGUIUtility.cpp`)
- `cGUIUtility::SetFitString` (`recompilation/src/DD_ONLINE/prog/cGUIUtility.cpp`)
- `rGUI::clear` (`recompilation/src/XFramework/rGUI.cpp`)
- `rGUI::setData` (`recompilation/src/XFramework/rGUI.cpp`)
- `sBrowser::loadFontData` (`recompilation/src/DD_ONLINE/prog/sBrowser.cpp`)
- `sGUI::callbackInvalidCharacter` (`recompilation/src/XFramework/sGUI.cpp`)
- and 8 more

<!-- data-model:generated end -->

### Statistics

<!-- data-model:statistics begin -->
No value source: the reconstruction's own `load` ran over 88 files of this class, and no value of them is recorded; ddon-extractor's JSON has none of them. Generated from the client's files; do not edit by hand.

<!-- data-model:statistics end -->

## References

| Direction | Class | Kind |
| --- | --- | --- |
| loads or holds | [rTexture](../texture-and-material/rTexture.md) | member `mpLayoutTexture` @0xb0 and `mpTexture`; load-call in `load` (`rGUIFont.cpp:160`); 271 loaded by the [harness](../../glossary.md#harness) |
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

One file as a JSON document of the client's text dump, with the names the client's own tables give its ids and enum values beside them: [`client/02030004-v2/browser_font_win/ui/00_font/ddo_font_jpn_win.gfd.json`](/client/02030004-v2/browser_font_win/ui/00_font/ddo_font_jpn_win.gfd.json).
