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
| Base chain | `rGUI : cResource : MtObject` |
| Category | [GUI and text](index.md) |
| Header | `recompilation/src/XFramework/rGUI.h` |

## Status

!!! note "Harness"
    The harness runs it with a stub for `rGUI::loadEnd`.

| | |
| --- | --- |
| In scope | yes: the host translates the PC layout at staging (32-bit GUI records, `pc32`) |
| Files | 484 loose; 484 archive entries, each with a loose twin |
| [Load and save](../../glossary.md#load-and-save) code | load: out-of-line; save: out-of-line, but it returns false |
| Load | 484 of 484 |
| Save | own 0; derived 484 of 484 |
| [Status](../../glossary.md#whole) | whole |

## Inner workings

`rGUI::load` (0x1211920) allocates one block of the stream's length, reads the whole file into it as `mpHeader` (`HEADER*`), checks the magic and the version, copies `mpHeader->attr` into `mAttr` and calls `setData()`. Anything else frees the block and returns false. `rGUI::setData` (0x1213e10) walks the records in the block and creates the resources they name: textures ([rTexture](../texture-and-material/rTexture.md), `TEXTURE::pTexture`), render-target textures, fonts ([rGUIFont](rGUIFont.md), `FONT::pFont`), messages ([rGUIMessage](rGUIMessage.md)), other layouts (`rGUI`) by their static DTI, and any other class by a DTI read from the file. `rGUI::save` (0x1212960) returns false, so the round trip uses the reconstruction's derived save.

## Data model

<!-- data-model:generated begin -->
The classes `rGUI` holds its data in, from the DWARF layout records: 32 types with 393 fields, 5 of them created by its own code. This block is generated (`cargo xtask data-model`); the *Meaning* and *Places* cells and the text outside it are written by hand.

```mermaid
--8<-- "diagrams/data-model-rGUI.mmd"
```

Green: game classes, the resource class and the classes its data is held in; blue: the MT framework; amber: the other resources a member names. A hollow arrow points from a class to its base; a filled diamond marks a member the class holds by value, a plain arrow a pointer member (the members' names on the arrow); a dashed arrow a kind the class's own code creates.

### The kinds of data

| Kind | Places | Bases | Fields |
| --- | --- | --- | --- |
| [`cGUIFontFilter`](../../data-classes/gui-and-text/cGUIFontFilter.md) |  | `MtObject` | 2 |
| `rGUI::AnimationSearch` |  |  | 3 |
| `rGUI::InstanceNeedObjectInfo` |  |  | 12 |
| `rGUI::MyDTI` |  | `MtDTI` | 0 |
| `rGUI::ObjectSearch` |  |  | 3 |

### Fields of `rGUI`

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x70 | `mpHeader` | `rGUI::HEADER*` |  |  |
| 0x78 | `mAttr` | `u32` |  |  |
| 0x7c | `mIsSetData` | `u32` |  |  |
| 0x7c | `mBaseZ` | `u32` |  |  |
| 0x7c | `mFramerateMode` | `u32` |  |  |
| 0x7c | `mLanguageSettingNo` | `u32` |  |  |
| 0x7c | `padding` | `u32` |  |  |
| 0x80 | `mViewSize` | `MtSize` | 8 |  |
| 0x88 | `mPreviewUnitName` | `MtString` | 8 |  |
| 0x90 | `mpFontFilter` | `cGUIFontFilter* *` |  |  |
| 0x98 | `mpVertexBuffer` | `nDraw::VertexBuffer*` |  |  |
| 0xa0 | `mpInstanceNeedObjectInfo` | `rGUI::InstanceNeedObjectInfo*` |  |  |
| 0xa8 | `mInstanceNullNeedNum` | `u32` |  |  |
| 0xac | `mInstanceScissorMaskNeedNum` | `u32` |  |  |
| 0xb0 | `mInstanceAnimationNeedNum` | `u32` |  |  |
| 0xb4 | `mInstanceAnimVariableNeedNum` | `u32` |  |  |
| 0xb8 | `mInstanceAnimControlNeedNum` | `u32` |  |  |
| 0xbc | `mGUIObjTextNeedNum` | `u32` |  |  |
| 0xc0 | `mGUIObjMessageNeedNum` | `u32` |  |  |
| 0xc4 | `mGUIObjChildAnimationRootNeedNum` | `u32` |  |  |
| 0xc8 | `mGUIObjNullNeedNum` | `u32` |  |  |
| 0xcc | `mGUIObjTextureSetNeedNum` | `u32` |  |  |
| 0xd0 | `mGUIObjTextureNeedNum` | `u32` |  |  |
| 0xd4 | `mGUIObjPolygonNeedNum` | `u32` |  |  |
| 0xd8 | `mGUIObjScissorMaskNeedNum` | `u32` |  |  |
| 0xdc | `mGUIObjColorAdjustNeedNum` | `u32` |  |  |
| 0xe0 | `mGUIObjRootNeedNum` | `u32` |  |  |
| 0xe4 | `mGUIVarIntNeedNum` | `u32` |  |  |
| 0xe8 | `mGUIVarFloatNeedNum` | `u32` |  |  |
| 0xec | `mCreateAnimationBufferSize` | `u32` |  |  |
| 0xf0 | `mObjRootNeedSetObjectBufferSize` | `u32` |  |  |

### Nested types

#### `rGUI::AnimationSearch`

A struct of 12 bytes (0xc); no base.

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x0 | `InstanceIndex` | `u32` |  |  |
| 0x4 | `ResourceID` | `u32` |  |  |
| 0x8 | `AnimationID` | `u32` |  |  |

#### `rGUI::HEADER`

A struct of 424 bytes (0x1a8); no base.

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x0 | `magic` | `u32` |  |  |
| 0x4 | `version` | `u32` |  |  |
| 0x8 | `size` | `u32` |  |  |
| 0xc | `attr` | `u32` |  |  |
| 0x10 | `updateTime` | `t64` |  |  |
| 0x18 | `instanceId` | `u32` |  |  |
| 0x1c | `flowId` | `u32` |  |  |
| 0x20 | `variableId` | `u32` |  |  |
| 0x24 | `startInstanceIndex` | `u32` |  |  |
| 0x28 | `animationNum` | `u32` |  |  |
| 0x2c | `sequenceNum` | `u32` |  |  |
| 0x30 | `objectNum` | `u32` |  |  |
| 0x34 | `objSequenceNum` | `u32` |  |  |
| 0x38 | `initParamNum` | `u32` |  |  |
| 0x3c | `paramNum` | `u32` |  |  |
| 0x40 | `keyNum` | `u32` |  |  |
| 0x44 | `instanceNum` | `u32` |  |  |
| 0x48 | `flowNum` | `u32` |  |  |
| 0x4c | `flowProcessNum` | `u32` |  |  |
| 0x50 | `flowInputNum` | `u32` |  |  |
| 0x54 | `flowSwitchNum` | `u32` |  |  |
| 0x58 | `flowFunctionNum` | `u32` |  |  |
| 0x5c | `actionNum` | `u32` |  |  |
| 0x60 | `inputConditionNum` | `u32` |  |  |
| 0x64 | `switchConditionNum` | `u32` |  |  |
| 0x68 | `switchOperatorNum` | `u32` |  |  |
| 0x6c | `variableNum` | `u32` |  |  |
| 0x70 | `textureNum` | `u32` |  |  |
| 0x74 | `fontNum` | `u32` |  |  |
| 0x78 | `fontFilterNum` | `u32` |  |  |
| 0x7c | `messageNum` | `u32` |  |  |
| 0x80 | `guiResourceNum` | `u32` |  |  |
| 0x84 | `generalResourceNum` | `u32` |  |  |
| 0x88 | `cameraSettingNum` | `u32` |  |  |
| 0x8c | `instExeParamNum` | `u32` |  |  |
| 0x90 | `vertexBufferSize` | `u32` |  |  |
| 0x94 | `baseZ` | `u32` |  |  |
| 0x94 | `framerateMode` | `u32` |  |  |
| 0x94 | `languageSettingNo` | `u32` |  |  |
| 0x94 | `padding` | `u32` |  |  |
| 0x98 | `viewSize` | `MtSize` | 8 |  |
| 0xa0 | `(anonymous)` | `rGUI::HEADER::anonymous_type` |  |  |
| 0xa0 | `startFlowIndex` | `u32` |  |  |
| 0xa0 | `startFlowAdrs` | `nGUI::FLOW*` |  |  |
| 0xa8 | `(anonymous)` | `rGUI::HEADER::anonymous_type` |  |  |
| 0xa8 | `animationOffset` | `u32` |  |  |
| 0xa8 | `pAnimation` | `nGUI::ANIMATION*` |  |  |
| 0xb0 | `(anonymous)` | `rGUI::HEADER::anonymous_type` |  |  |
| 0xb0 | `sequenceOffset` | `u32` |  |  |
| 0xb0 | `pSequence` | `nGUI::SEQUENCE*` |  |  |
| 0xb8 | `(anonymous)` | `rGUI::HEADER::anonymous_type` |  |  |
| 0xb8 | `objectOffset` | `u32` |  |  |
| 0xb8 | `pObject` | `nGUI::OBJECT*` |  |  |
| 0xc0 | `(anonymous)` | `rGUI::HEADER::anonymous_type` |  |  |
| 0xc0 | `objSequenceOffset` | `u32` |  |  |
| 0xc0 | `pObjSequence` | `nGUI::OBJ_SEQUENCE*` |  |  |
| 0xc8 | `(anonymous)` | `rGUI::HEADER::anonymous_type` |  |  |
| 0xc8 | `initParamOffset` | `u32` |  |  |
| 0xc8 | `pInitParam` | `nGUI::INIT_PARAM*` |  |  |
| 0xd0 | `(anonymous)` | `rGUI::HEADER::anonymous_type` |  |  |
| 0xd0 | `paramOffset` | `u32` |  |  |
| 0xd0 | `pParam` | `nGUI::PARAM*` |  |  |
| 0xd8 | `(anonymous)` | `rGUI::HEADER::anonymous_type` |  |  |
| 0xd8 | `instanceOffset` | `u32` |  |  |
| 0xd8 | `pInstance` | `nGUI::INSTANCE*` |  |  |
| 0xe0 | `(anonymous)` | `rGUI::HEADER::anonymous_type` |  |  |
| 0xe0 | `flowOffset` | `u32` |  |  |
| 0xe0 | `pFlow` | `nGUI::FLOW*` |  |  |
| 0xe8 | `(anonymous)` | `rGUI::HEADER::anonymous_type` |  |  |
| 0xe8 | `flowProcessOffset` | `u32` |  |  |
| 0xe8 | `pFlowProcess` | `nGUI::FLOW_PROCESS*` |  |  |
| 0xf0 | `(anonymous)` | `rGUI::HEADER::anonymous_type` |  |  |
| 0xf0 | `flowInputOffset` | `u32` |  |  |
| 0xf0 | `pFlowInput` | `nGUI::FLOW_INPUT*` |  |  |
| 0xf8 | `(anonymous)` | `rGUI::HEADER::anonymous_type` |  |  |
| 0xf8 | `flowSwitchOffset` | `u32` |  |  |
| 0xf8 | `pFlowSwitch` | `nGUI::FLOW_SWITCH*` |  |  |
| 0x100 | `(anonymous)` | `rGUI::HEADER::anonymous_type` |  |  |
| 0x100 | `flowFunctionOffset` | `u32` |  |  |
| 0x100 | `pFlowFunction` | `nGUI::FLOW_FUNCTION*` |  |  |
| 0x108 | `(anonymous)` | `rGUI::HEADER::anonymous_type` |  |  |
| 0x108 | `actionOffset` | `u32` |  |  |
| 0x108 | `pAction` | `nGUI::ACTION*` |  |  |
| 0x110 | `(anonymous)` | `rGUI::HEADER::anonymous_type` |  |  |
| 0x110 | `inputConditionOffset` | `u32` |  |  |
| 0x110 | `pInputCondition` | `nGUI::INPUT_CONDITION*` |  |  |
| 0x118 | `(anonymous)` | `rGUI::HEADER::anonymous_type` |  |  |
| 0x118 | `switchOperatorOffset` | `u32` |  |  |
| 0x118 | `pSwitchOperator` | `nGUI::SWITCH_OPERATOR*` |  |  |
| 0x120 | `(anonymous)` | `rGUI::HEADER::anonymous_type` |  |  |
| 0x120 | `switchConditionOffset` | `u32` |  |  |
| 0x120 | `pSwitchCondition` | `nGUI::SWITCH_CONDITION*` |  |  |
| 0x128 | `(anonymous)` | `rGUI::HEADER::anonymous_type` |  |  |
| 0x128 | `variableOffset` | `u32` |  |  |
| 0x128 | `pVariable` | `nGUI::VARIABLE*` |  |  |
| 0x130 | `(anonymous)` | `rGUI::HEADER::anonymous_type` |  |  |
| 0x130 | `textureOffset` | `u32` |  |  |
| 0x130 | `pTexture` | `nGUI::TEXTURE*` |  |  |
| 0x138 | `(anonymous)` | `rGUI::HEADER::anonymous_type` |  |  |
| 0x138 | `fontOffset` | `u32` |  |  |
| 0x138 | `pFont` | `nGUI::FONT*` |  |  |
| 0x140 | `(anonymous)` | `rGUI::HEADER::anonymous_type` |  |  |
| 0x140 | `fontFilterOffset` | `u32` |  |  |
| 0x140 | `pFontFilter` | `void*` |  |  |
| 0x148 | `(anonymous)` | `rGUI::HEADER::anonymous_type` |  |  |
| 0x148 | `messageOffset` | `u32` |  |  |
| 0x148 | `pMessage` | `nGUI::MESSAGE*` |  |  |
| 0x150 | `(anonymous)` | `rGUI::HEADER::anonymous_type` |  |  |
| 0x150 | `guiResourceOffset` | `u32` |  |  |
| 0x150 | `pGUIResource` | `nGUI::GUIRESOURCE*` |  |  |
| 0x158 | `(anonymous)` | `rGUI::HEADER::anonymous_type` |  |  |
| 0x158 | `generalResourceOffset` | `u32` |  |  |
| 0x158 | `pGeneralResource` | `nGUI::GENERALRESOURCE*` |  |  |
| 0x160 | `(anonymous)` | `rGUI::HEADER::anonymous_type` |  |  |
| 0x160 | `cameraSettingOffset` | `u32` |  |  |
| 0x160 | `pCameraSetting` | `nGUI::CAMERA_SETTING*` |  |  |
| 0x168 | `(anonymous)` | `rGUI::HEADER::anonymous_type` |  |  |
| 0x168 | `stringOffset` | `u32` |  |  |
| 0x168 | `pString` | `MT_STR` |  |  |
| 0x170 | `(anonymous)` | `rGUI::HEADER::anonymous_type` |  |  |
| 0x170 | `keyOffset` | `u32` |  |  |
| 0x170 | `pKey` | `nGUI::KEY*` |  |  |
| 0x178 | `(anonymous)` | `rGUI::HEADER::anonymous_type` |  |  |
| 0x178 | `keyValue8Offset` | `u32` |  |  |
| 0x178 | `pKeyValue8` | `u8*` |  |  |
| 0x180 | `(anonymous)` | `rGUI::HEADER::anonymous_type` |  |  |
| 0x180 | `keyValue32Offset` | `u32` |  |  |
| 0x180 | `pKeyValue32` | `u8*` |  |  |
| 0x188 | `(anonymous)` | `rGUI::HEADER::anonymous_type` |  |  |
| 0x188 | `keyValue128Offset` | `u32` |  |  |
| 0x188 | `pKeyValue128` | `u8*` |  |  |
| 0x190 | `(anonymous)` | `rGUI::HEADER::anonymous_type` |  |  |
| 0x190 | `extendDataOffset` | `u32` |  |  |
| 0x190 | `pExtendData` | `u8*` |  |  |
| 0x198 | `(anonymous)` | `rGUI::HEADER::anonymous_type` |  |  |
| 0x198 | `instExeParamOffset` | `u32` |  |  |
| 0x198 | `pInstExeParam` | `nGUI::PARAM*` |  |  |
| 0x1a0 | `(anonymous)` | `rGUI::HEADER::anonymous_type` |  |  |
| 0x1a0 | `vertexOffset` | `u32` |  |  |
| 0x1a0 | `pVertex` | `nGUI::VERTEX*` |  |  |

#### `rGUI::InstanceNeedObjectInfo`

A struct of 48 bytes (0x30); no base.

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x0 | `objTextNeedNum` | `u32` |  |  |
| 0x4 | `objMessageNeedNum` | `u32` |  |  |
| 0x8 | `objChildAnimationRootNeedNum` | `u32` |  |  |
| 0xc | `objNullNeedNum` | `u32` |  |  |
| 0x10 | `objTextureSetNeedNum` | `u32` |  |  |
| 0x14 | `objTextureNeedNum` | `u32` |  |  |
| 0x18 | `objPolygonNeedNum` | `u32` |  |  |
| 0x1c | `objScissorMaskNeedNum` | `u32` |  |  |
| 0x20 | `objColorAdjustNeedNum` | `u32` |  |  |
| 0x24 | `objRootNeedNum` | `u32` |  |  |
| 0x28 | `createAnimationBufferSize` | `u32` |  |  |
| 0x2c | `objRootNeedSetObjectBufferSize` | `u32` |  |  |

#### `rGUI::MyDTI`

A class of 56 bytes (0x38); bases `MtDTI`.

No data members.

#### `rGUI::ObjectSearch`

A struct of 24 bytes (0x18); no base.

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x0 | `InstanceIndex` | `u32` |  |  |
| 0x8 | `pGUI` | `rGUI*` |  |  |
| 0x10 | `AnimationID` | `u32` |  |  |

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

- `MtStlAllocator` (`rGUI/rGUI.cpp`)
- `MtStlVector` (`rGUI/rGUI.cpp`)
- `allocate` (`rGUI/rGUI.cpp`)
- `cGUIInstAnimation::createAnimation` (`shared/cGUIInstance.cpp`)
- `cGUIInstAnimation::init` (`shared/cGUIInstance.cpp`)
- `cGUIInstAnimation::setAnimationId` (`shared/cGUIInstance.cpp`)
- `cGUIInstRoot::triggerEvent` (`shared/cGUIInstance.cpp`)
- `cGUIInstance::init` (`shared/cGUIInstance.cpp`)
- `cGUIObjChildAnimationRoot::initProperty` (`shared/cGUIObject.cpp`)
- `cGUIObjMessage::getFont` (`shared/cGUIObject.cpp`)
- `cGUIObjRoot::setObject` (`shared/cGUIObject.cpp`)
- `cGUIObjRoot::setSequence` (`shared/cGUIObject.cpp`)
- `cGUIObjTexture::setTextureId` (`shared/cGUIObject.cpp`)
- `cGUIObject::initProperty` (`shared/cGUIObject.cpp`)
- `cGUIObject::setObjectInfo` (`shared/cGUIObject.cpp`)
- `deallocate` (`rGUI/rGUI.cpp`)
- `nGUI::Draw::setTexture` (`rCharacterEditCameraParam/nGUIDraw.cpp`)
- `nGUI::initProperty` (`shared/nGUI.cpp`)
- `sGUI::createClassInfo` (`shared/sGUI.cpp`)
- `sGUI::getFontFilter` (`shared/sGUI.cpp`)
- `sGUI::getPropSetter` (`shared/sGUI.cpp`)
- `save` (`derived/rGUI.save.cpp`)
- `uGUI::checkSwitchCondition` (`shared/uGUI.cpp`)
- `uGUI::doAction` (`shared/uGUI.cpp`)
- `uGUI::errorResourceCheck` (`shared/uGUI.cpp`)
- and 171 more

<!-- data-model:generated end -->

### Statistics

<!-- data-model:statistics begin -->
<!-- data-model:statistics end -->

## References

```mermaid
--8<-- "diagrams/classes-gui.mmd"
```

Blue: framework classes (`XFramework` headers); grey: rSoundSourceMSADPCM, which has no DWARF; amber: the file. An arrow points from a holder to what it holds or reads, labelled with its edge kinds (member, inner, load-call, file path, DTI in files). The archive and index classes are left out.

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

Paths inside the file are game paths without extension, backslash-separated, relative to the rom root, stored beside a DTI id that picks the class (for example `ui\00_font\ddo_font_jpn_win` for an rGUIFont).

## Layout differences

The PC files' records are 32-bit (pointer-sized fields of 4 bytes); the host rewrites them to the PS4's layout at staging with `pc32` ([PS4 and PC layouts](../../../explanation/resources/ps4-and-pc.md)).

## Sample files

| File | Bytes | Folder |
| --- | --- | --- |
| `nativePC/rom/event/st0110/st0110ev000/ui/04_event/event_title.gui` | 15,824 | `event/st0110/st0110ev000/ui/04_event` |
| `nativePC/rom/ui/uGUIClanSearch/ui/02_clan/clansearch.gui` | 91,440 | `ui/uGUIClanSearch/ui/02_clan` |
| `uGUIMenuTest.arc:ui\99_test\test_menu` | 960 packed, 2,976 unpacked | `.` |
