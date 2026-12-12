# cSetInfoOmCtrl

A controller object: up to four links (`cLinkParam`) to other units by kind, group and id, each with the transition and state to drive. *([inferred](../../glossary.md#inferred): the field names; [ddon-extractor](../../glossary.md#ddon-extractor)'s [season](../../glossary.md#season) 2 classes read `mKind` as `nLayout::U_KIND`)*

## At a glance

| | |
| --- | --- |
| [Base chain](../../glossary.md#base-chain) | `cSetInfoOmCtrl : cSetInfoOm : cSetInfoCoord : cSetInfo : MtObject` |
| Size | 296 bytes (0x128), the size its [DTI](../../glossary.md#dti) records |
| Kind id | 9: its index in `nLayout::SetInfoDtiTable`, the `s32` after each record's `mID` |
| Buffer | slot 6 of `rLayout::SET_INFO_ALLOC`: `rLayout::load` allocates `mSetInfoNeedNums[6]` of them in one buffer |
| Records | 317 in 190 of the 13,648 `.lot` files; by file type `_p` (317) |
| Header | [`recompilation/src/DD_ONLINE/prog/cSetInfoOm.h`](/recompilation/src/DD_ONLINE/prog/cSetInfoOm.h) |
| Held by | [rLayout](../../resource-classes/stage-and-map/rLayout.md), each record's `rLayout::SetInfo::mpInfo`; [rQuestList](../../resource-classes/game-data-other/rQuestList.md), `cQuestSet::mpSetInfo` (a `cSetInfo*` of any kind) |

## Fields

Offset, type and size are [DWARF](../../glossary.md#dwarf)'s. *Read* is the field's place among this class's own reads in its `load` and the bytes it takes in the file; *Values* count every record over the 13,648 files.

| Offset | Field | Type | Size | Read | Meaning | Values |
| --- | --- | --- | --- | --- | --- | --- |
| 0x70 | `mKeyItemNo` | `u32` | 4 | 1: u32 | A key item; 0 in every record. *(inferred: the field name)* | always 0 |
| 0x78 | `mLinkParam` | `cLinkParam[4]` | 160 | 4: 4 × cLinkParam | The four links, read one after the other; the fourth is unused in every record. *(inferred: the values)* | see [cLinkParam](cSetInfoOmCtrl.cLinkParam.md) |
| 0x118 | `mIsQuest` | `bool` | 1 | 2: byte, 0 or 1 | Ties it to a [quest](../../glossary.md#quest); false in every record. *(inferred: the field name)* | true in 0 of 317 |
| 0x11c | `mQuestId` | `u32` | 4 | 3: u32 |  | always 0 |
| 0x120 | `mAddGroupNo` | `s32` | 4 | 5: s32 | A group it adds, -1 for none. *(inferred: the field name)* | -1 to 78; 40 values; common: -1 ×268, 3 ×3, 44 ×2, 47 ×2 |
| 0x124 | `mAddSubGroupNo` | `s32` | 4 | 6: s32 | A sub-group it adds, -1 for none. *(inferred: the field name)* | -1 to 18; 8 values; common: -1 ×268, 1 ×29, 6 ×4, 12 ×4 |

## In the file

A record is `rLayout::SetInfo`'s `s32 mID` and `s32` kind id 9, then its own reads → [cSetInfoOm](cSetInfoOm.md)'s reads → [cSetInfoCoord](cSetInfoCoord.md)'s reads. The record has no length: a reader must know every kind's reads to find the next record.

## Related

- Base: [cSetInfoOm](cSetInfoOm.md)
- Inner class: [cSetInfoOmCtrl::cLinkParam](cSetInfoOmCtrl.cLinkParam.md)
- The resource: [rLayout](../../resource-classes/stage-and-map/rLayout.md), and its [data model](../../resource-classes/stage-and-map/rLayout.md#data-model)
- How a [stage](../../glossary.md#stage) uses it: [Stage layouts](../../../explanation/resources/stage-layouts.md)
- All layout classes: [Layout data classes](layout.md)

## Sample

One [rLayout](../../resource-classes/stage-and-map/rLayout.md) file as a JSON document of the client's text dump, the smallest stage layout file holding a record of this kind (314 records in the client's layout files); each record's `info` names its kind (`OmCtrl`): [`client/02030004-v2/stage/st0843/lot/st0843_00m00n/scr/st0843/etc/st0843_00m00n_p25.lot.json`](/client/02030004-v2/stage/st0843/lot/st0843_00m00n/scr/st0843/etc/st0843_00m00n_p25.lot.json).
