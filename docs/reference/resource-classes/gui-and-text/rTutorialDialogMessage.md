---
status: reconstructed
---

# rTutorialDialogMessage

One tutorial guide's dialog: the message indexes of its title and category, and its pages, each two words; one file per guide (`tutorial_guide_NNN`) *(inferred from the members and the file names)*.

## At a glance

| | |
| --- | --- |
| Extension | `.tdm` |
| Version | 2: `u32` at 0x4 after the magic `TDM\0` (0x4d4454); 2 in 64 of 64 sampled files |
| DTI id | `0x7d8f00bd` |
| Base chain | `rTutorialDialogMessage : cResource : MtObject` |
| Category | [GUI and text](index.md) |
| Header | `recompilation/src/DD_ONLINE/prog/rTutorialDialogMessage.h` |

## Status

| | |
| --- | --- |
| In scope | yes: no whole-root line in `format-census.txt` |
| Files | 174 loose; 174 archive entries, each with a loose twin |
| Load and save code | load: out-of-line; save: out-of-line |
| Load | 174 of 174 |
| Save | own 174 of 174 |
| Status | whole |

## Inner workings

`rTutorialDialogMessage::load` (0x70def0) reads the magic and the version (either wrong returns false), then `mTitleGmdIdx` and `mCategoryGmdIdx` (`u32`), then `mPageInfo` with `nDDOIO::readMtArray`: a count and that many page records of two `u32` words. `rTutorialDialogMessage::save` (0x70ddd0) writes the same in the same order.

## Sample values

`nativePC/rom/tguide/tutorial_guide_100/ui/00_param/tutorial_guide/tutorial_guide_100.tdm` (60 bytes): 5 records in the extractor's `PageInfo` list. Decoded by ddon-extractor's JSON export: the harness's field dump does not cover this file, so the columns are the extractor's names, not the layout's members.

| `ImageId` | `Message` | `TextGmdIdx` |
| --- | --- | --- |
| 17 | {En: "<COL ffdc78>パーティープレイ時は、リーダーが設定した  優先クエス…", Jp: "<COL ffdc78>パーティープレイ時は、リーダーが設定した  優先クエス…"} | 0 |
| 78 | {En: "パーティーメンバーの情報は  画面上のゲージやミニマップで確認できます    …", Jp: "パーティーメンバーの情報は  画面上のゲージやミニマップで確認できます    …"} | 1 |
| 79 | {En: "また、クエスト達成や敵討伐時の獲得経験値、  クリア報酬アイテムは、パーティー…", Jp: "また、クエスト達成や敵討伐時の獲得経験値、  クリア報酬アイテムは、パーティー…"} | 2 |
| 62 | {En: "もし他のプレイヤーや、そのポーンを含んだ  パーティーを編成している場合は、ポ…", Jp: "もし他のプレイヤーや、そのポーンを含んだ  パーティーを編成している場合は、ポ…"} | 3 |
| 41 | {En: "最後に、パーティープレイ中にパーティー  から離脱した場合は、白竜神殿からの …", Jp: "最後に、パーティープレイ中にパーティー  から離脱した場合は、白竜神殿からの …"} | 4 |

## References

| Direction | Class | Kind |
| --- | --- | --- |
| loaded or held by | [rArchive](../archive-and-container/rArchive.md) | inner: archive entries, 174 loaded by the harness |
| loaded or held by | [rArchiveListArray](../archive-and-container/rArchiveListArray.md) | DTI in files: 16 in 11 of 24 sampled `.ala` |
| loaded or held by | [rLanguageResIDConverter](../archive-and-container/rLanguageResIDConverter.md) | DTI in files: 117 in `lng_jpn.lrc` |

## Sample files

| File | Bytes | Folder |
| --- | --- | --- |
| `nativePC/rom/tguide/tutorial_guide_100/ui/00_param/tutorial_guide/tutorial_guide_100.tdm` | 60 | `tguide/tutorial_guide_100/ui/00_param/tutorial_guide` |
| `nativePC/rom/tguide/tutorial_guide_314/ui/00_param/tutorial_guide/tutorial_guide_314.tdm` | 52 | `tguide/tutorial_guide_314/ui/00_param/tutorial_guide` |
| `tguide/tutorial_guide_100.arc:ui\00_param\tutorial_guide\tutorial_guide_100` | 48 packed, 60 unpacked | `tguide` |
