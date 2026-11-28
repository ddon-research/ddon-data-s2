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
| DTI id | `0x2d462600` |
| Base chain | `rGUIFont : cResource : MtObject` |
| Category | [GUI and text](index.md) |
| Header | `recompilation/src/XFramework/rGUIFont.h` |

## Status

| | |
| --- | --- |
| In scope | yes: no whole-root line in `format-census.txt` |
| Files | 88 loose; 88 archive entries, each with a loose twin |
| Load and save code | load: out-of-line; save: out-of-line |
| Load | 88 of 88 |
| Save | own 88 of 88 |
| Status | whole |

## Inner workings

`rGUIFont::load` (0x1215e10, a recorded body) reads, after the magic and `mVersion`: `mAttr`, `mSuffix`, `mFontType`, `mFontSize`, `mTextureNum`, `mCharNum`, `mDescentNum` (`u32` each), `mMaxAscent` and `mMaxDescent` (`f32`); then `mDescentNum` floats into `mpDescent`; a length and the texture path `mpTexturePath`; and `mCharNum` 16-byte `CHAR` records into `mpChar` (code; texture index and u, v; offset and cell size; width, descent index and flags, as bit fields). When the font is dynamic (`mAttr` bit 0) it also reads the dynamic texture count, size, format and misc word and `mCharNum` 12-byte `SRC_CHAR` records, and creates the dynamic textures. It then loads the texture pages as `rTexture` resources from the path.

`rGUIFont::save` (0x1216620) writes the same fields in the same order, the dynamic part only when `mAttr` bit 0 is set.

## References

| Direction | Class | Kind |
| --- | --- | --- |
| loads or holds | `rTexture` ([Texture and material](../texture-and-material/index.md)) | member `mpLayoutTexture` @0xb0 and `mpTexture`; load-call in `load` (`rGUIFont.cpp:160`); 271 loaded by the harness |
| loads or holds | [rGUIFont](rGUIFont.md) | path: the font's own path in 24 of 24 sampled files |
| loaded or held by | [rGUI](rGUI.md) | member `FONT::pFont`; load-call in `rGUI::setData`; paths in 17 of 24 sampled `.gui` |
| loaded or held by | `rArchive` ([Archive and container](../archive-and-container/index.md)) | inner: archive entries, 88 loaded by the harness |
| loaded or held by | `rLanguageResIDConverter` ([Archive and container](../archive-and-container/index.md)) | DTI in files: 4 in `lng_jpn.lrc` |

## Sample files

| File | Bytes | Folder |
| --- | --- | --- |
| `nativePC/rom/browser_font_win/ui/00_font/ddo_font_jpn_win.gfd` | 117,304 | `browser_font_win/ui/00_font` |
| `nativePC/rom/ui/uGUIGauge/ui/00_font/ddo_font_vivi02.gfd` | 287 | `ui/uGUIGauge/ui/00_font` |
| `browser_font_win.arc:ui\00_font\ddo_font_jpn_win` | 27,528 packed, 117,304 unpacked | `.` |
