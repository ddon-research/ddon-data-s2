---
status: reconstructed
---

# rGUI

A GUI layout: one screen or widget, with its objects, animations and the resources it draws with (textures, fonts, messages, render targets, sounds and other layouts); 484 files, most under `ui/00_common` ([GUI](../../../explanation/architecture/gui.md)).

## At a glance

| | |
| --- | --- |
| Extension | `.gui` |
| Version | 0x21f13 (139,027): `HEADER::version`, `u32` at 0x4 after the magic `GUI\0` (0x495547); the same in 64 of 64 sampled files |
| [DTI](../../glossary.md#dti) id | `0x22948394` |
| [Base chain](../../glossary.md#base-chain) | `rGUI : cResource : MtObject` |
| Category | [GUI and text](index.md) |
| Header | [`recompilation/src/XFramework/rGUI.h`](/recompilation/src/XFramework/rGUI.h) |

## Status

!!! note "Harness"
    The [harness](../../glossary.md#harness) runs it with a [stub](../../glossary.md#stub) for `rGUI::loadEnd`.

| | |
| --- | --- |
| In scope | yes: the host translates the PC layout at staging (32-bit GUI records, `pc32`) |
| Files | 484 loose; 484 archive entries, each with a loose twin |
| [Load and save](../../glossary.md#load-and-save) code | load: out-of-line; save: out-of-line, but it returns false |
| Load | 484 of 484 files |
| Save | own 0; derived 484 of 484 [round trips](../../glossary.md#round-trip) |
| [Status](../../glossary.md#whole) | whole |

## Inner workings

`rGUI::load` (0x1211920) allocates one block of the stream's length, reads the whole file into it as `mpHeader` (`HEADER*`), checks the magic and the version, copies `mpHeader->attr` into `mAttr` and calls `setData()`. Anything else frees the block and returns false. `rGUI::setData` (0x1213e10) walks the records in the block and creates the resources they name: textures ([rTexture](../texture-and-material/rTexture.md), `TEXTURE::pTexture`), render-target textures, fonts ([rGUIFont](rGUIFont.md), `FONT::pFont`), messages ([rGUIMessage](rGUIMessage.md)), other layouts (`rGUI`) by their static DTI, and any other class by a DTI read from the file. `rGUI::save` (0x1212960) returns false, so the [round trip](../../glossary.md#round-trip) uses the reconstruction's derived save.

## Data model

An `rGUI` is one screen or screen part: its objects (texts, messages, textures, polygons), the animations that move them, the flow that reacts to input, and the textures, fonts, message packages and other screens it uses. The file is one block that `rGUI::load` reads whole; `rGUI::setData` then turns each table's offset into a pointer, finds each named property's setter, and loads the resources the tables name. The data nests: an *instance* plays *animations*; an animation is a run of *objects*, each with one *object sequence* per sequence of the animation; an object sequence holds the *parameters* that change over time as *keys*. The *flow* is a graph of start, process, input, switch and function nodes that runs the screen. [GUI layouts](../../../explanation/resources/gui-layouts.md) explains the parts with an example; [About the GUI](../../../explanation/architecture/gui.md) explains how the game opens screens.

<!-- data-model:generated begin -->
The classes `rGUI` holds its data in: 32 types with 393 fields; of the types, its own code names 5 directly. Generated from the reconstruction's layout records; the *Meaning* and *Places* cells and the text outside this block are written by hand, the rest is not edited by hand.

```mermaid
--8<-- "diagrams/data-model-rGUI.mmd"
```

Green: game classes, the resource class and the classes its data is held in; blue: the MT framework; amber: the other resources a member names. A hollow arrow points from a class to its base; a filled diamond marks a member the class holds by value, a plain arrow a pointer member (the members' names on the arrow); a dashed arrow a kind the class's own code creates.

### The kinds of data

| Kind | Places | Bases | Fields |
| --- | --- | --- | --- |
| [`cGUIFontFilter`](../../data-classes/gui-and-text/cGUIFontFilter.md) | A font filter the screen applies to its text, built from the file's font filter table by `createFontFilter`. | `MtObject` | 2 |
| `rGUI::AnimationSearch` | A work record of `loadEnd`: an instance and the animation (or included screen) it plays, used to size the instance's buffers. |  | 3 |
| `rGUI::InstanceNeedObjectInfo` | Per instance, how many objects of each kind its animations need, which `loadEnd` counts. |  | 12 |
| `rGUI::MyDTI` | The run-time type record; no data. | `MtDTI` | 0 |
| `rGUI::ObjectSearch` | A work record of `loadEnd`: an animation of another screen (`pGUI`) that an instance includes. |  | 3 |

### Fields of `rGUI`

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x70 | `mpHeader` | `rGUI::HEADER*` |  | The whole file, read into one block by `rGUI::load`: the header, then the tables its offsets point to. |
| 0x78 | `mAttr` | `u32` |  | The file's attribute word, copied from `HEADER::attr` by `load`. |
| 0x7c, bit 0 | `mIsSetData` | `u32 : 1` | 1 bits | A bit-field: 1 once `setData` has turned the file's offsets into pointers. |
| 0x7c, bit 1 | `mBaseZ` | `u32 : 2` | 2 bits | A bit-field: the screen's base depth layer (`setBaseZ`). *(inferred: the name)* |
| 0x7c, bit 3 | `mFramerateMode` | `u32 : 1` | 1 bits | A bit-field: the frame rate the screen's frame counts assume. *(inferred: the name)* |
| 0x7c, bit 4 | `mLanguageSettingNo` | `u32 : 2` | 2 bits | A bit-field: the language setting the screen uses (`setLanguageSettingNo`). |
| 0x7c, bit 6 | `padding` | `u32 : 26` | 26 bits | Unused bits of the bit-field word. |
| 0x80 | `mViewSize` | `MtSize` | 8 | The screen's view size in pixels. *(inferred: the name)* |
| 0x88 | `mPreviewUnitName` | `MtString` | 8 | A unit name for the editor's preview. *(inferred: the name)* |
| 0x90 | `mpFontFilter` | `cGUIFontFilter* *` |  | The font filters built from the file (`getFontFilterFromId`). |
| 0x98 | `mpVertexBuffer` | `nDraw::VertexBuffer*` |  | The vertex buffer `setData` creates from `HEADER::pVertex` when `vertexBufferSize` is not 0. |
| 0xa0 | `mpInstanceNeedObjectInfo` | `rGUI::InstanceNeedObjectInfo*` |  | One `InstanceNeedObjectInfo` per instance, filled by `loadEnd`. |
| 0xa8 | `mInstanceNullNeedNum` | `u32` |  | How many `cGUIInstNull` instances the file holds, counted by `setData`. |
| 0xac | `mInstanceScissorMaskNeedNum` | `u32` |  | How many `cGUIInstScissorMask` instances, counted by `setData`. |
| 0xb0 | `mInstanceAnimationNeedNum` | `u32` |  | How many `cGUIInstAnimation` instances, counted by `setData`. |
| 0xb4 | `mInstanceAnimVariableNeedNum` | `u32` |  | How many `cGUIInstAnimVariable` instances, counted by `setData`. |
| 0xb8 | `mInstanceAnimControlNeedNum` | `u32` |  | How many `cGUIInstAnimControl` instances, counted by `setData`. |
| 0xbc | `mGUIObjTextNeedNum` | `u32` |  | How many `cGUIObjText` objects the instances' animations need, counted by `loadEnd`. |
| 0xc0 | `mGUIObjMessageNeedNum` | `u32` |  | How many `cGUIObjMessage` objects, counted by `loadEnd`. |
| 0xc4 | `mGUIObjChildAnimationRootNeedNum` | `u32` |  | How many `cGUIObjChildAnimationRoot` objects, counted by `loadEnd`. |
| 0xc8 | `mGUIObjNullNeedNum` | `u32` |  | How many `cGUIObjNull` objects (and objects with no class), counted by `loadEnd`. |
| 0xcc | `mGUIObjTextureSetNeedNum` | `u32` |  | How many `cGUIObjTextureSet` objects, counted by `loadEnd`. |
| 0xd0 | `mGUIObjTextureNeedNum` | `u32` |  | How many `cGUIObjTexture` objects, counted by `loadEnd`. |
| 0xd4 | `mGUIObjPolygonNeedNum` | `u32` |  | How many `cGUIObjPolygon` objects, counted by `loadEnd`. |
| 0xd8 | `mGUIObjScissorMaskNeedNum` | `u32` |  | How many `cGUIObjScissorMask` objects, counted by `loadEnd`. |
| 0xdc | `mGUIObjColorAdjustNeedNum` | `u32` |  | How many `cGUIObjColorAdjust` objects, counted by `loadEnd`. |
| 0xe0 | `mGUIObjRootNeedNum` | `u32` |  | How many `cGUIObjRoot` objects, counted by `loadEnd`. |
| 0xe4 | `mGUIVarIntNeedNum` | `u32` |  | How many `cGUIVarInt` variables, counted by `setData`. |
| 0xe8 | `mGUIVarFloatNeedNum` | `u32` |  | How many `cGUIVarFloat` variables, counted by `setData`. |
| 0xec | `mCreateAnimationBufferSize` | `u32` |  | The bytes all instances need to create their animations: the sum of the instances' `createAnimationBufferSize` (`loadEnd`). |
| 0xf0 | `mObjRootNeedSetObjectBufferSize` | `u32` |  | The bytes all instances need for their root objects' object sets: the sum of the instances' `objRootNeedSetObjectBufferSize` (`loadEnd`). |

### Nested types

#### `rGUI::AnimationSearch`

A struct of 12 bytes (0xc); no base.

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x0 | `InstanceIndex` | `u32` |  | The instance's index in the instance table; 0xffffffff while unset. |
| 0x4 | `ResourceID` | `u32` |  | The `GUIRESOURCE` id of an included screen the instance plays, or 0xffffffff for an animation of this file (`cGUIInstAnimation::setResourceId`). |
| 0x8 | `AnimationID` | `u32` |  | The animation's id (`cGUIInstAnimation::setAnimationId`, or a child animation root's extend data). |

#### `rGUI::HEADER`

A struct of 424 bytes (0x1a8); no base.

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x0 | `magic` | `u32` |  | The magic 0x495547 (`GUI\0`), checked by `load`. |
| 0x4 | `version` | `u32` |  | The format version 0x21f13, checked by `load`. |
| 0x8 | `size` | `u32` |  | The file's size in bytes. *(inferred: the name)* |
| 0xc | `attr` | `u32` |  | The file's attributes, copied to `rGUI::mAttr`. |
| 0x10 | `updateTime` | `t64` |  | When the file was built (`getUpdateTime2`). *(inferred: the name)* |
| 0x18 | `instanceId` | `u32` |  | The screen's instance id (`getInstanceId`). *(inferred: the name)* |
| 0x1c | `flowId` | `u32` |  | The screen's flow id (`getFlowId`). *(inferred: the name)* |
| 0x20 | `variableId` | `u32` |  | The screen's variable id (`getVariableId`). *(inferred: the name)* |
| 0x24 | `startInstanceIndex` | `u32` |  | The instance the screen starts with. *(inferred: the name)* |
| 0x28 | `animationNum` | `u32` |  | The number of `ANIMATION` records. |
| 0x2c | `sequenceNum` | `u32` |  | The number of `SEQUENCE` records. |
| 0x30 | `objectNum` | `u32` |  | The number of `OBJECT` records. |
| 0x34 | `objSequenceNum` | `u32` |  | The number of `OBJ_SEQUENCE` records. |
| 0x38 | `initParamNum` | `u32` |  | The number of `INIT_PARAM` records. |
| 0x3c | `paramNum` | `u32` |  | The number of `PARAM` records. |
| 0x40 | `keyNum` | `u32` |  | The number of `KEY` records. |
| 0x44 | `instanceNum` | `u32` |  | The number of `INSTANCE` records. |
| 0x48 | `flowNum` | `u32` |  | The number of `FLOW` records. |
| 0x4c | `flowProcessNum` | `u32` |  | The number of `FLOW_PROCESS` records. |
| 0x50 | `flowInputNum` | `u32` |  | The number of `FLOW_INPUT` records. |
| 0x54 | `flowSwitchNum` | `u32` |  | The number of `FLOW_SWITCH` records. |
| 0x58 | `flowFunctionNum` | `u32` |  | The number of `FLOW_FUNCTION` records. |
| 0x5c | `actionNum` | `u32` |  | The number of `ACTION` records. |
| 0x60 | `inputConditionNum` | `u32` |  | The number of `INPUT_CONDITION` records. |
| 0x64 | `switchConditionNum` | `u32` |  | The number of `SWITCH_CONDITION` records. |
| 0x68 | `switchOperatorNum` | `u32` |  | The number of `SWITCH_OPERATOR` records. *(inferred: the name; `setData` does not loop over them)* |
| 0x6c | `variableNum` | `u32` |  | The number of `VARIABLE` records. |
| 0x70 | `textureNum` | `u32` |  | The number of `TEXTURE` records. |
| 0x74 | `fontNum` | `u32` |  | The number of `FONT` records. |
| 0x78 | `fontFilterNum` | `u32` |  | The number of font filters (`getFontFilterNum`). |
| 0x7c | `messageNum` | `u32` |  | The number of `MESSAGE` records. |
| 0x80 | `guiResourceNum` | `u32` |  | The number of `GUIRESOURCE` records. |
| 0x84 | `generalResourceNum` | `u32` |  | The number of `GENERALRESOURCE` records. |
| 0x88 | `cameraSettingNum` | `u32` |  | The number of `CAMERA_SETTING` records. |
| 0x8c | `instExeParamNum` | `u32` |  | The number of instance execution parameters at `pInstExeParam`. *(inferred: the name)* |
| 0x90 | `vertexBufferSize` | `u32` |  | The size in bytes of the vertex data at `pVertex`, which `setData` copies into `rGUI::mpVertexBuffer`. |
| 0x94, bit 0 | `baseZ` | `u32 : 2` | 2 bits | A bit-field: the screen's base depth layer. *(inferred: the name)* |
| 0x94, bit 2 | `framerateMode` | `u32 : 1` | 1 bits | A bit-field: the frame rate the frame counts assume. *(inferred: the name)* |
| 0x94, bit 3 | `languageSettingNo` | `u32 : 2` | 2 bits | A bit-field: the language setting. *(inferred: the name)* |
| 0x94, bit 5 | `padding` | `u32 : 27` | 27 bits | Unused bits. |
| 0x98 | `viewSize` | `MtSize` | 8 | The screen's view size in pixels. *(inferred: the name)* |
| 0xa0 | `(anonymous)` | `rGUI::HEADER::anonymous_type` |  | A union: in the file, the offset of a table from the header's start (or, for the start flow and the instance execution parameters, an index); after `setData`, the pointer it puts in its place, null for offset 0. |
| 0xa0 | `startFlowIndex` | `u32` |  | The index in the flow table of the flow the screen starts with. |
| 0xa0 | `startFlowAdrs` | `nGUI::FLOW*` |  | The start flow, `&pFlow[startFlowIndex]` (`setData`). |
| 0xa8 | `(anonymous)` | `rGUI::HEADER::anonymous_type` |  | A union: in the file, the offset of a table from the header's start (or, for the start flow and the instance execution parameters, an index); after `setData`, the pointer it puts in its place, null for offset 0. |
| 0xa8 | `animationOffset` | `u32` |  | The offset of the `ANIMATION` table. |
| 0xa8 | `pAnimation` | `nGUI::ANIMATION*` |  | The `ANIMATION` table (`setData`). |
| 0xb0 | `(anonymous)` | `rGUI::HEADER::anonymous_type` |  | A union: in the file, the offset of a table from the header's start (or, for the start flow and the instance execution parameters, an index); after `setData`, the pointer it puts in its place, null for offset 0. |
| 0xb0 | `sequenceOffset` | `u32` |  | The offset of the `SEQUENCE` table. |
| 0xb0 | `pSequence` | `nGUI::SEQUENCE*` |  | The `SEQUENCE` table. |
| 0xb8 | `(anonymous)` | `rGUI::HEADER::anonymous_type` |  | A union: in the file, the offset of a table from the header's start (or, for the start flow and the instance execution parameters, an index); after `setData`, the pointer it puts in its place, null for offset 0. |
| 0xb8 | `objectOffset` | `u32` |  | The offset of the `OBJECT` table. |
| 0xb8 | `pObject` | `nGUI::OBJECT*` |  | The `OBJECT` table. |
| 0xc0 | `(anonymous)` | `rGUI::HEADER::anonymous_type` |  | A union: in the file, the offset of a table from the header's start (or, for the start flow and the instance execution parameters, an index); after `setData`, the pointer it puts in its place, null for offset 0. |
| 0xc0 | `objSequenceOffset` | `u32` |  | The offset of the `OBJ_SEQUENCE` table. |
| 0xc0 | `pObjSequence` | `nGUI::OBJ_SEQUENCE*` |  | The `OBJ_SEQUENCE` table. |
| 0xc8 | `(anonymous)` | `rGUI::HEADER::anonymous_type` |  | A union: in the file, the offset of a table from the header's start (or, for the start flow and the instance execution parameters, an index); after `setData`, the pointer it puts in its place, null for offset 0. |
| 0xc8 | `initParamOffset` | `u32` |  | The offset of the `INIT_PARAM` table. |
| 0xc8 | `pInitParam` | `nGUI::INIT_PARAM*` |  | The `INIT_PARAM` table. |
| 0xd0 | `(anonymous)` | `rGUI::HEADER::anonymous_type` |  | A union: in the file, the offset of a table from the header's start (or, for the start flow and the instance execution parameters, an index); after `setData`, the pointer it puts in its place, null for offset 0. |
| 0xd0 | `paramOffset` | `u32` |  | The offset of the `PARAM` table. |
| 0xd0 | `pParam` | `nGUI::PARAM*` |  | The `PARAM` table. |
| 0xd8 | `(anonymous)` | `rGUI::HEADER::anonymous_type` |  | A union: in the file, the offset of a table from the header's start (or, for the start flow and the instance execution parameters, an index); after `setData`, the pointer it puts in its place, null for offset 0. |
| 0xd8 | `instanceOffset` | `u32` |  | The offset of the `INSTANCE` table. |
| 0xd8 | `pInstance` | `nGUI::INSTANCE*` |  | The `INSTANCE` table. |
| 0xe0 | `(anonymous)` | `rGUI::HEADER::anonymous_type` |  | A union: in the file, the offset of a table from the header's start (or, for the start flow and the instance execution parameters, an index); after `setData`, the pointer it puts in its place, null for offset 0. |
| 0xe0 | `flowOffset` | `u32` |  | The offset of the `FLOW` table. |
| 0xe0 | `pFlow` | `nGUI::FLOW*` |  | The `FLOW` table. |
| 0xe8 | `(anonymous)` | `rGUI::HEADER::anonymous_type` |  | A union: in the file, the offset of a table from the header's start (or, for the start flow and the instance execution parameters, an index); after `setData`, the pointer it puts in its place, null for offset 0. |
| 0xe8 | `flowProcessOffset` | `u32` |  | The offset of the `FLOW_PROCESS` table. |
| 0xe8 | `pFlowProcess` | `nGUI::FLOW_PROCESS*` |  | The `FLOW_PROCESS` table. |
| 0xf0 | `(anonymous)` | `rGUI::HEADER::anonymous_type` |  | A union: in the file, the offset of a table from the header's start (or, for the start flow and the instance execution parameters, an index); after `setData`, the pointer it puts in its place, null for offset 0. |
| 0xf0 | `flowInputOffset` | `u32` |  | The offset of the `FLOW_INPUT` table. |
| 0xf0 | `pFlowInput` | `nGUI::FLOW_INPUT*` |  | The `FLOW_INPUT` table. |
| 0xf8 | `(anonymous)` | `rGUI::HEADER::anonymous_type` |  | A union: in the file, the offset of a table from the header's start (or, for the start flow and the instance execution parameters, an index); after `setData`, the pointer it puts in its place, null for offset 0. |
| 0xf8 | `flowSwitchOffset` | `u32` |  | The offset of the `FLOW_SWITCH` table. |
| 0xf8 | `pFlowSwitch` | `nGUI::FLOW_SWITCH*` |  | The `FLOW_SWITCH` table. |
| 0x100 | `(anonymous)` | `rGUI::HEADER::anonymous_type` |  | A union: in the file, the offset of a table from the header's start (or, for the start flow and the instance execution parameters, an index); after `setData`, the pointer it puts in its place, null for offset 0. |
| 0x100 | `flowFunctionOffset` | `u32` |  | The offset of the `FLOW_FUNCTION` table. |
| 0x100 | `pFlowFunction` | `nGUI::FLOW_FUNCTION*` |  | The `FLOW_FUNCTION` table. |
| 0x108 | `(anonymous)` | `rGUI::HEADER::anonymous_type` |  | A union: in the file, the offset of a table from the header's start (or, for the start flow and the instance execution parameters, an index); after `setData`, the pointer it puts in its place, null for offset 0. |
| 0x108 | `actionOffset` | `u32` |  | The offset of the `ACTION` table. |
| 0x108 | `pAction` | `nGUI::ACTION*` |  | The `ACTION` table. |
| 0x110 | `(anonymous)` | `rGUI::HEADER::anonymous_type` |  | A union: in the file, the offset of a table from the header's start (or, for the start flow and the instance execution parameters, an index); after `setData`, the pointer it puts in its place, null for offset 0. |
| 0x110 | `inputConditionOffset` | `u32` |  | The offset of the `INPUT_CONDITION` table. |
| 0x110 | `pInputCondition` | `nGUI::INPUT_CONDITION*` |  | The `INPUT_CONDITION` table. |
| 0x118 | `(anonymous)` | `rGUI::HEADER::anonymous_type` |  | A union: in the file, the offset of a table from the header's start (or, for the start flow and the instance execution parameters, an index); after `setData`, the pointer it puts in its place, null for offset 0. |
| 0x118 | `switchOperatorOffset` | `u32` |  | The offset of the `SWITCH_OPERATOR` table. |
| 0x118 | `pSwitchOperator` | `nGUI::SWITCH_OPERATOR*` |  | The `SWITCH_OPERATOR` table. |
| 0x120 | `(anonymous)` | `rGUI::HEADER::anonymous_type` |  | A union: in the file, the offset of a table from the header's start (or, for the start flow and the instance execution parameters, an index); after `setData`, the pointer it puts in its place, null for offset 0. |
| 0x120 | `switchConditionOffset` | `u32` |  | The offset of the `SWITCH_CONDITION` table. |
| 0x120 | `pSwitchCondition` | `nGUI::SWITCH_CONDITION*` |  | The `SWITCH_CONDITION` table. |
| 0x128 | `(anonymous)` | `rGUI::HEADER::anonymous_type` |  | A union: in the file, the offset of a table from the header's start (or, for the start flow and the instance execution parameters, an index); after `setData`, the pointer it puts in its place, null for offset 0. |
| 0x128 | `variableOffset` | `u32` |  | The offset of the `VARIABLE` table. |
| 0x128 | `pVariable` | `nGUI::VARIABLE*` |  | The `VARIABLE` table. |
| 0x130 | `(anonymous)` | `rGUI::HEADER::anonymous_type` |  | A union: in the file, the offset of a table from the header's start (or, for the start flow and the instance execution parameters, an index); after `setData`, the pointer it puts in its place, null for offset 0. |
| 0x130 | `textureOffset` | `u32` |  | The offset of the `TEXTURE` table. |
| 0x130 | `pTexture` | `nGUI::TEXTURE*` |  | The `TEXTURE` table. |
| 0x138 | `(anonymous)` | `rGUI::HEADER::anonymous_type` |  | A union: in the file, the offset of a table from the header's start (or, for the start flow and the instance execution parameters, an index); after `setData`, the pointer it puts in its place, null for offset 0. |
| 0x138 | `fontOffset` | `u32` |  | The offset of the `FONT` table. |
| 0x138 | `pFont` | `nGUI::FONT*` |  | The `FONT` table. |
| 0x140 | `(anonymous)` | `rGUI::HEADER::anonymous_type` |  | A union: in the file, the offset of a table from the header's start (or, for the start flow and the instance execution parameters, an index); after `setData`, the pointer it puts in its place, null for offset 0. |
| 0x140 | `fontFilterOffset` | `u32` |  | The offset of the font filter table. |
| 0x140 | `pFontFilter` | `void*` |  | The font filter table, read by `createFontFilter`. |
| 0x148 | `(anonymous)` | `rGUI::HEADER::anonymous_type` |  | A union: in the file, the offset of a table from the header's start (or, for the start flow and the instance execution parameters, an index); after `setData`, the pointer it puts in its place, null for offset 0. |
| 0x148 | `messageOffset` | `u32` |  | The offset of the `MESSAGE` table. |
| 0x148 | `pMessage` | `nGUI::MESSAGE*` |  | The `MESSAGE` table. |
| 0x150 | `(anonymous)` | `rGUI::HEADER::anonymous_type` |  | A union: in the file, the offset of a table from the header's start (or, for the start flow and the instance execution parameters, an index); after `setData`, the pointer it puts in its place, null for offset 0. |
| 0x150 | `guiResourceOffset` | `u32` |  | The offset of the `GUIRESOURCE` table. |
| 0x150 | `pGUIResource` | `nGUI::GUIRESOURCE*` |  | The `GUIRESOURCE` table. |
| 0x158 | `(anonymous)` | `rGUI::HEADER::anonymous_type` |  | A union: in the file, the offset of a table from the header's start (or, for the start flow and the instance execution parameters, an index); after `setData`, the pointer it puts in its place, null for offset 0. |
| 0x158 | `generalResourceOffset` | `u32` |  | The offset of the `GENERALRESOURCE` table. |
| 0x158 | `pGeneralResource` | `nGUI::GENERALRESOURCE*` |  | The `GENERALRESOURCE` table. |
| 0x160 | `(anonymous)` | `rGUI::HEADER::anonymous_type` |  | A union: in the file, the offset of a table from the header's start (or, for the start flow and the instance execution parameters, an index); after `setData`, the pointer it puts in its place, null for offset 0. |
| 0x160 | `cameraSettingOffset` | `u32` |  | The offset of the `CAMERA_SETTING` table. |
| 0x160 | `pCameraSetting` | `nGUI::CAMERA_SETTING*` |  | The `CAMERA_SETTING` table. |
| 0x168 | `(anonymous)` | `rGUI::HEADER::anonymous_type` |  | A union: in the file, the offset of a table from the header's start (or, for the start flow and the instance execution parameters, an index); after `setData`, the pointer it puts in its place, null for offset 0. |
| 0x168 | `stringOffset` | `u32` |  | The offset of the string pool: every name, property name and path in the file is an offset into it. |
| 0x168 | `pString` | `MT_STR` |  | The string pool. |
| 0x170 | `(anonymous)` | `rGUI::HEADER::anonymous_type` |  | A union: in the file, the offset of a table from the header's start (or, for the start flow and the instance execution parameters, an index); after `setData`, the pointer it puts in its place, null for offset 0. |
| 0x170 | `keyOffset` | `u32` |  | The offset of the `KEY` table. |
| 0x170 | `pKey` | `nGUI::KEY*` |  | The `KEY` table. |
| 0x178 | `(anonymous)` | `rGUI::HEADER::anonymous_type` |  | A union: in the file, the offset of a table from the header's start (or, for the start flow and the instance execution parameters, an index); after `setData`, the pointer it puts in its place, null for offset 0. |
| 0x178 | `keyValue8Offset` | `u32` |  | The offset of the 8-bit value pool, where `PARAM_TYPE_BOOL` values live. |
| 0x178 | `pKeyValue8` | `u8*` |  | The 8-bit value pool. |
| 0x180 | `(anonymous)` | `rGUI::HEADER::anonymous_type` |  | A union: in the file, the offset of a table from the header's start (or, for the start flow and the instance execution parameters, an index); after `setData`, the pointer it puts in its place, null for offset 0. |
| 0x180 | `keyValue32Offset` | `u32` |  | The offset of the 32-bit value pool: integers, floats, ids and string offsets. |
| 0x180 | `pKeyValue32` | `u8*` |  | The 32-bit value pool. |
| 0x188 | `(anonymous)` | `rGUI::HEADER::anonymous_type` |  | A union: in the file, the offset of a table from the header's start (or, for the start flow and the instance execution parameters, an index); after `setData`, the pointer it puts in its place, null for offset 0. |
| 0x188 | `keyValue128Offset` | `u32` |  | The offset of the 128-bit value pool, where `PARAM_TYPE_VECTOR` values live. |
| 0x188 | `pKeyValue128` | `u8*` |  | The 128-bit value pool. |
| 0x190 | `(anonymous)` | `rGUI::HEADER::anonymous_type` |  | A union: in the file, the offset of a table from the header's start (or, for the start flow and the instance execution parameters, an index); after `setData`, the pointer it puts in its place, null for offset 0. |
| 0x190 | `extendDataOffset` | `u32` |  | The offset of the extend-data pool: Hermite curves and the objects' and instances' extra data. |
| 0x190 | `pExtendData` | `u8*` |  | The extend-data pool. |
| 0x198 | `(anonymous)` | `rGUI::HEADER::anonymous_type` |  | A union: in the file, the offset of a table from the header's start (or, for the start flow and the instance execution parameters, an index); after `setData`, the pointer it puts in its place, null for offset 0. |
| 0x198 | `instExeParamOffset` | `u32` |  | An index into the `PARAM` table, not an offset: `pInstExeParam` is `&pParam[instExeParamOffset]` (`setData`). |
| 0x198 | `pInstExeParam` | `nGUI::PARAM*` |  | The instance execution parameters. |
| 0x1a0 | `(anonymous)` | `rGUI::HEADER::anonymous_type` |  | A union: in the file, the offset of a table from the header's start (or, for the start flow and the instance execution parameters, an index); after `setData`, the pointer it puts in its place, null for offset 0. |
| 0x1a0 | `vertexOffset` | `u32` |  | The offset of the vertex data. |
| 0x1a0 | `pVertex` | `nGUI::VERTEX*` |  | The vertex data, `VERTEX` records. |

#### `rGUI::InstanceNeedObjectInfo`

A struct of 48 bytes (0x30); no base.

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x0 | `objTextNeedNum` | `u32` |  | The instance's `cGUIObjText` objects. |
| 0x4 | `objMessageNeedNum` | `u32` |  | The instance's `cGUIObjMessage` objects. |
| 0x8 | `objChildAnimationRootNeedNum` | `u32` |  | The instance's `cGUIObjChildAnimationRoot` objects. |
| 0xc | `objNullNeedNum` | `u32` |  | The instance's `cGUIObjNull` objects. |
| 0x10 | `objTextureSetNeedNum` | `u32` |  | The instance's `cGUIObjTextureSet` objects. |
| 0x14 | `objTextureNeedNum` | `u32` |  | The instance's `cGUIObjTexture` objects. |
| 0x18 | `objPolygonNeedNum` | `u32` |  | The instance's `cGUIObjPolygon` objects. |
| 0x1c | `objScissorMaskNeedNum` | `u32` |  | The instance's `cGUIObjScissorMask` objects. |
| 0x20 | `objColorAdjustNeedNum` | `u32` |  | The instance's `cGUIObjColorAdjust` objects. |
| 0x24 | `objRootNeedNum` | `u32` |  | The instance's `cGUIObjRoot` objects. |
| 0x28 | `createAnimationBufferSize` | `u32` |  | 8 bytes per object of each animation the instance plays (`loadEnd`). |
| 0x2c | `objRootNeedSetObjectBufferSize` | `u32` |  | Per animation, 0x18 bytes per animated parameter, 0x20 per drawable object and 0x10 more (`loadEnd`). |

#### `rGUI::MyDTI`

A class of 56 bytes (0x38); bases `MtDTI`.

No data members.

#### `rGUI::ObjectSearch`

A struct of 24 bytes (0x18); no base.

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x0 | `InstanceIndex` | `u32` |  | The instance that includes the other screen's animation. |
| 0x8 | `pGUI` | `rGUI*` |  | The included screen, a `GUIRESOURCE`'s `rGUI`. |
| 0x10 | `AnimationID` | `u32` |  | The animation's id in the included screen. |

### Types reached

| Type | Fields | Size | Page |
| --- | --- | --- | --- |
| `cGUIFontFilter` | 2 | 16 | [`cGUIFontFilter`](../../data-classes/gui-and-text/cGUIFontFilter.md) |
| `nGUI::ACTION` | 8 | 24 | [`nGUI::ACTION`](../../data-classes/gui-and-text/nGUI.ACTION.md) |
| `nGUI::ANIMATION` | 12 | 32 | [`nGUI::ANIMATION`](../../data-classes/gui-and-text/nGUI.ANIMATION.md) |
| `nGUI::CAMERA_SETTING` | 9 | 56 | [`nGUI::CAMERA_SETTING`](../../data-classes/gui-and-text/nGUI.CAMERA_SETTING.md) |
| `nGUI::FLOW` | 16 | 32 | [`nGUI::FLOW`](../../data-classes/gui-and-text/nGUI.FLOW.md) |
| `nGUI::FLOW_FUNCTION` | 6 | 16 | [`nGUI::FLOW_FUNCTION`](../../data-classes/gui-and-text/nGUI.FLOW_FUNCTION.md) |
| `nGUI::FLOW_INPUT` | 4 | 16 | [`nGUI::FLOW_INPUT`](../../data-classes/gui-and-text/nGUI.FLOW_INPUT.md) |
| `nGUI::FLOW_PROCESS` | 14 | 48 | [`nGUI::FLOW_PROCESS`](../../data-classes/gui-and-text/nGUI.FLOW_PROCESS.md) |
| `nGUI::FLOW_SWITCH` | 4 | 16 | [`nGUI::FLOW_SWITCH`](../../data-classes/gui-and-text/nGUI.FLOW_SWITCH.md) |
| `nGUI::FONT` | 5 | 24 | [`nGUI::FONT`](../../data-classes/gui-and-text/nGUI.FONT.md) |
| `nGUI::GENERALRESOURCE` | 6 | 24 | [`nGUI::GENERALRESOURCE`](../../data-classes/gui-and-text/nGUI.GENERALRESOURCE.md) |
| `nGUI::GUIRESOURCE` | 5 | 24 | [`nGUI::GUIRESOURCE`](../../data-classes/gui-and-text/nGUI.GUIRESOURCE.md) |
| `nGUI::INIT_PARAM` | 10 | 32 | [`nGUI::INIT_PARAM`](../../data-classes/gui-and-text/nGUI.INIT_PARAM.md) |
| `nGUI::INPUT_CONDITION` | 3 | 8 | [`nGUI::INPUT_CONDITION`](../../data-classes/gui-and-text/nGUI.INPUT_CONDITION.md) |
| `nGUI::INSTANCE` | 17 | 56 | [`nGUI::INSTANCE`](../../data-classes/gui-and-text/nGUI.INSTANCE.md) |
| `nGUI::KEY` | 5 | 16 | [`nGUI::KEY`](../../data-classes/gui-and-text/nGUI.KEY.md) |
| `nGUI::MESSAGE` | 5 | 24 | [`nGUI::MESSAGE`](../../data-classes/gui-and-text/nGUI.MESSAGE.md) |
| `nGUI::OBJECT` | 21 | 56 | [`nGUI::OBJECT`](../../data-classes/gui-and-text/nGUI.OBJECT.md) |
| `nGUI::OBJ_SEQUENCE` | 11 | 24 | [`nGUI::OBJ_SEQUENCE`](../../data-classes/gui-and-text/nGUI.OBJ_SEQUENCE.md) |
| `nGUI::PARAM` | 13 | 48 | [`nGUI::PARAM`](../../data-classes/gui-and-text/nGUI.PARAM.md) |
| `nGUI::PROP_SETTER` | 4 | 32 | [`nGUI::PROP_SETTER`](../../data-classes/gui-and-text/nGUI.PROP_SETTER.md) |
| `nGUI::SEQUENCE` | 5 | 16 | [`nGUI::SEQUENCE`](../../data-classes/gui-and-text/nGUI.SEQUENCE.md) |
| `nGUI::SWITCH_CONDITION` | 8 | 24 | [`nGUI::SWITCH_CONDITION`](../../data-classes/gui-and-text/nGUI.SWITCH_CONDITION.md) |
| `nGUI::SWITCH_OPERATOR` | 3 | 12 | [`nGUI::SWITCH_OPERATOR`](../../data-classes/gui-and-text/nGUI.SWITCH_OPERATOR.md) |
| `nGUI::TEXTURE` | 16 | 64 | [`nGUI::TEXTURE`](../../data-classes/gui-and-text/nGUI.TEXTURE.md) |
| `nGUI::VARIABLE` | 17 | 40 | [`nGUI::VARIABLE`](../../data-classes/gui-and-text/nGUI.VARIABLE.md) |
| `nGUI::VERTEX` | 6 | 24 | [`nGUI::VERTEX`](../../data-classes/gui-and-text/nGUI.VERTEX.md) |

### Other resources it names

- `rGUI`
- [`rGUIFont`](rGUIFont.md)
- [`rTexture`](../texture-and-material/rTexture.md)

### Readers

- `MtStlAllocator<rGUI::AnimationSearch>::MtStlAllocator` (`recompilation/src/XFramework/rGUI.cpp`)
- `MtStlAllocator<rGUI::AnimationSearch>::deallocate` (`recompilation/src/XFramework/rGUI.cpp`)
- `MtStlAllocator<rGUI::AnimationSearch>::pointer MtStlAllocator<rGUI::AnimationSearch>::allocate` (`recompilation/src/XFramework/rGUI.cpp`)
- `MtStlAllocator<rGUI::ObjectSearch>::MtStlAllocator` (`recompilation/src/XFramework/rGUI.cpp`)
- `MtStlAllocator<rGUI::ObjectSearch>::deallocate` (`recompilation/src/XFramework/rGUI.cpp`)
- `MtStlAllocator<rGUI::ObjectSearch>::pointer MtStlAllocator<rGUI::ObjectSearch>::allocate` (`recompilation/src/XFramework/rGUI.cpp`)
- `MtStlVector<rGUI::AnimationSearch, MtStlAllocator<rGUI::AnimationSearch> >::MtStlVector` (`recompilation/src/XFramework/rGUI.cpp`)
- `MtStlVector<rGUI::ObjectSearch, MtStlAllocator<rGUI::ObjectSearch> >::MtStlVector` (`recompilation/src/XFramework/rGUI.cpp`)
- `cGUIFontFilterGradationOverlay::updateDrawMTagChar` (`recompilation/src/XFramework/cGUIFontFilter.cpp`)
- `cGUIFontFilterShadow::updateDrawMTagChar` (`recompilation/src/XFramework/cGUIFontFilter.cpp`)
- `cGUIFontFilterTextureBlend::updateDrawMTagChar` (`recompilation/src/XFramework/cGUIFontFilter.cpp`)
- `cGUIInstAnimation::createAnimation` (`recompilation/src/XFramework/cGUIInstance.cpp`)
- `cGUIInstAnimation::getAnimationResource` (`recompilation/src/XFramework/cGUIInstance.cpp`)
- `cGUIInstAnimation::setAnimationId` (`recompilation/src/XFramework/cGUIInstance.cpp`)
- `cGUIInstMessage::allocBuffer` (`recompilation/src/XFramework/cGUIInstMessage.cpp`)
- `cGUIInstMessage::checkFontFilter` (`recompilation/src/XFramework/cGUIInstMessage.cpp`)
- `cGUIInstMessage::getFont` (`recompilation/src/XFramework/cGUIInstMessage.cpp`)
- `cGUIInstMessage::getMessageResource` (`recompilation/src/XFramework/cGUIInstMessage.cpp`)
- `cGUIInstMessage::updateDrawMTagChar` (`recompilation/src/XFramework/cGUIInstMessage.cpp`)
- `cGUIInstRoot::triggerEvent` (`recompilation/src/XFramework/cGUIInstance.cpp`)
- `cGUIInstance::init` (`recompilation/src/XFramework/cGUIInstance.cpp`)
- `cGUIObjChildAnimationRoot::initProperty` (`recompilation/src/XFramework/cGUIObject.cpp`)
- `cGUIObjFreePolygonDDO::draw` (`recompilation/src/DD_ONLINE/prog/cGUIObjFreePolygonDDO.cpp`)
- `cGUIObjMessage::allocBuffer` (`recompilation/src/XFramework/cGUIObject.cpp`)
- `cGUIObjMessage::checkFontFilter` (`recompilation/src/XFramework/cGUIObject.cpp`)
- and 257 more

<!-- data-model:generated end -->

### Statistics

<!-- data-model:statistics begin -->
No value source: the reconstruction's own `load` ran over 484 files of this class, and no value of them is recorded; ddon-extractor's JSON has none of them. Generated from the client's files; do not edit by hand.

<!-- data-model:statistics end -->

## References

```mermaid
--8<-- "diagrams/classes-gui.mmd"
```

Blue: framework classes (`XFramework` headers); grey: rSoundSourceMSADPCM, which has no [DWARF](../../glossary.md#dwarf); amber: the file. An arrow points from a holder to what it holds or reads, labelled with its edge kinds (member, inner, load-call, file path, DTI in files). The archive and index classes are left out.

| Direction | Class | Kind |
| --- | --- | --- |
| loads or holds | [rTexture](../texture-and-material/rTexture.md) | member `TEXTURE::pTexture`; load-call in `setData`; paths in 23 of 24 sampled files |
| loads or holds | [rRenderTargetTexture](../texture-and-material/rRenderTargetTexture.md) | load-call in `setData` (`rGUI.cpp:805`) |
| loads or holds | [rGUIFont](rGUIFont.md) | member `FONT::pFont`; load-call in `setData`; paths in 17 of 24 sampled files |
| loads or holds | [rGUIMessage](rGUIMessage.md) | load-call in `setData` (`rGUI.cpp:849`) |
| loads or holds | [rGUI](rGUI.md) | load-call in `setData` (`rGUI.cpp:865`); paths in 8 of 24 sampled files |
| loads or holds | [cResource](../game-data-other/cResource.md) | load-call in `setData` with a DTI read from the file |
| loads or holds | [rSoundBank](../sound/rSoundBank.md), [rSoundRequest](../sound/rSoundRequest.md), [rSoundSourceMSADPCM](../sound/rSoundSourceMSADPCM.md) | inner, met by the harness |
| loaded or held by | [rArchive](../archive-and-container/rArchive.md) | inner: archive entries |
| loaded or held by | [rScheduler](../event-and-camera/rScheduler.md) | inner, met by the harness |
| loaded or held by | [rArchiveListArray](../archive-and-container/rArchiveListArray.md) | DTI in files: 19 in 10 of 24 sampled `.ala` |
| loaded or held by | [rLanguageResIDConverter](../archive-and-container/rLanguageResIDConverter.md) | DTI in files: 163 in `lng_jpn.lrc` |

## Algorithms

Paths inside the file are game paths without [extension](../../glossary.md#extension), backslash-separated, relative to the rom root, stored beside a DTI id that picks the class (for example `ui\00_font\ddo_font_jpn_win` for an rGUIFont).

## Layout differences

The PC files' records are 32-bit (pointer-sized fields of 4 bytes); the host rewrites them to the PS4's layout at staging with `pc32` ([PS4 and PC layouts](../../../explanation/resources/ps4-and-pc.md)).

## Sample files

| File | Bytes | Folder |
| --- | --- | --- |
| `nativePC/rom/event/st0110/st0110ev000/ui/04_event/event_title.gui` | 15,824 | `event/st0110/st0110ev000/ui/04_event` |
| `nativePC/rom/ui/uGUIClanSearch/ui/02_clan/clansearch.gui` | 91,440 | `ui/uGUIClanSearch/ui/02_clan` |
| `uGUIMenuTest.arc:ui\99_test\test_menu` | 960 packed, 2,976 unpacked | `.` |

**See also:** how the game uses this class in [Parties](../../../explanation/features/parties.md), [Entry board, quick party and raids](../../../explanation/features/entry-board.md), [Clans](../../../explanation/features/clans.md), [Friends, mail, chat and the Caplink](../../../explanation/features/social.md), [Shops, the bazaar, the gacha and GP](../../../explanation/features/shops.md) and [Login, characters, servers and the lobby](../../../explanation/features/session.md).

One file as a JSON document of the client's text dump, with the names the client's own tables give its ids and enum values beside them: [`client/02030004-v2/event/st0110/st0110ev000/ui/04_event/event_title.gui.json`](/client/02030004-v2/event/st0110/st0110ev000/ui/04_event/event_title.gui.json).
