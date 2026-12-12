# cSetInfoOmCtrl::cLinkParam



## At a glance

| | |
| --- | --- |
| [Base chain](../../glossary.md#base-chain) | `cSetInfoOmCtrl::cLinkParam : MtObject` |
| Size | 40 bytes (0x28), the size its [DTI](../../glossary.md#dti) records |
| Header | [`recompilation/src/DD_ONLINE/prog/cSetInfoOm.h`](/recompilation/src/DD_ONLINE/prog/cSetInfoOm.h) |
| Held by | [rLayout](../../resource-classes/stage-and-map/rLayout.md), each record's `rLayout::SetInfo::mpInfo`; [rQuestList](../../resource-classes/game-data-other/rQuestList.md), `cQuestSet::mpSetInfo` (a `cSetInfo*` of any kind) |

## Fields

Offset, type and size are [DWARF](../../glossary.md#dwarf)'s. *Read* is the field's place among this class's own reads in its `load` and the bytes it takes in the file; *Values* count every record over the 13,648 files.

| Offset | Field | Type | Size | Read | Meaning | Values |
| --- | --- | --- | --- | --- | --- | --- |
| 0x8 | `mKind` | `u16` | 2 | 1: u16 | The linked unit's kind: 2 and 3 are `nLayout::U_ENEMY` and `U_OM`, 0 none. *([inferred](../../glossary.md#inferred): the values against `nLayout::U_KIND`)* | first link: 0 to 3; 3 values; common: 2 ×241, 3 ×72, 0 ×4 |
| 0xa | `mGroup` | `u16` | 2 | 2: u16 | The linked unit's group. *(inferred: the field name)* | first link: 0 to 219; 38 values; common: 25 ×32, 3 ×32, 2 ×27, 1 ×25 |
| 0xc | `mID` | `u16` | 2 | 3: u16 | The linked unit's id in its group. *(inferred: the field name)* | first link: 0 to 6; 7 values; common: 0 ×260, 1 ×29, 2 ×13, 3 ×7 |
| 0x10 | `mTransition` | `u32` | 4 | 4: u32 | The transition to drive. *(inferred: the field name)* | first link: 0 to 4; 4 values; common: 4 ×201, 1 ×72, 3 ×40, 0 ×4 |
| 0x14 | `mState` | `u32` | 4 | 5: u32 | The state to drive. *(inferred: the field name)* | first link: 0 to 5; 3 values; common: 2 ×264, 5 ×49, 0 ×4 |
| 0x18 | `mCamEvNo` | `s32` | 4 | 6: s32 | A camera event, -1 for none. *(inferred: the field name)* | first link: -1 to 90; 2 values; common: -1 ×316, 90 ×1 |
| 0x20 | `mrFSMCam` | `cResPath<rAIFSM>` | 8 | 7: u64 | A camera FSM, as a `cResPath<rAIFSM>` id (a `u64` in the file). | first link: 0 to 7400634716726161549; 2 values; common: 0 ×316, 7400634716726161549 ×1 |

## In the file

`cSetInfoOmCtrl::load` reads the four links one after the other, each in the order above: 30 bytes per link.

## Related

- Held by: [cSetInfoOmCtrl](cSetInfoOmCtrl.md), four of them in `mLinkParam`
- The resource: [rLayout](../../resource-classes/stage-and-map/rLayout.md), and its [data model](../../resource-classes/stage-and-map/rLayout.md#data-model)
- How a [stage](../../glossary.md#stage) uses it: [Stage layouts](../../../explanation/resources/stage-layouts.md)
- All layout classes: [Layout data classes](layout.md)

## Sample

One [rLayout](../../resource-classes/stage-and-map/rLayout.md) file as a JSON document of the client's text dump, a stage layout file whose records include `cSetInfoOmCtrl`, which derives from it; each record's `info` names its kind (`OmCtrl`): [`client/02030004-v2/stage/st0843/lot/st0843_00m00n/scr/st0843/etc/st0843_00m00n_p25.lot.json`](/client/02030004-v2/stage/st0843/lot/st0843_00m00n/scr/st0843/etc/st0843_00m00n_p25.lot.json).
