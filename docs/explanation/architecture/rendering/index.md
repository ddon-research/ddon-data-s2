# About rendering and 3D graphics

How the client turns a frame's scene into pictures on the screen. The units of the game record what they want drawn, the render system sorts those records and replays them on threads of its own, and the PS4's graphics library sends the result to the GPU. On the way, a deferred lighting renderer draws every opaque surface twice, once to learn its shape and once to colour it with the light it receives, and a chain of filters finishes the picture. This page is the overview of the Rendering section; the pages under it explain each part in depth. For readers who know [units](../game-logic.md#units-and-move-lines) and the [frame order](../main-loop/frame.md).

!!! warning "Partial"
    The classes, members, enums and parameter names come from the [ELF](../../../reference/glossary.md#elf)'s debug information ([DWARF](../../../reference/glossary.md#dwarf)), so they are facts. Most functions of this subject have a [rendered body](../../../reference/glossary.md#rendered-body) (code the reconstruction recovered) in [`recompilation/src/`](/recompilation/src/); [`recompilation/data/functions.tsv`](/recompilation/data/functions.tsv) gives the state of each by its name and address. Where this page cites [IDA](../../../reference/glossary.md#ida)'s decompilation, or marks a statement *[inferred](../../../reference/glossary.md#inferred)*, it has not been compared with that body; where they differ, a body marked `proven` is right. Still [stubs](../../../reference/glossary.md#stub), without a body: `sRender::beginRendering`, `end` and `setTargetState`, and `aStage::final`. A statement drawn from names alone is marked *inferred*.

## The section

The pages follow a frame's data from the files to the screen:

- **This page**: the layers, the threads, the draw commands and the passes of a frame, and how the PS4 and PC clients differ.
- **[Shaders](shaders.md)**: the [effect file](../../../reference/glossary.md#effect-file) and the shader packages, and how the game picks a compiled shader for a draw.
- **[Materials and textures](materials-and-textures.md)**: what a material sets for its shader, the shading models, and the texture container.
- **[Models](models.md)**: meshes, skeletons, levels of detail and vertex formats.
- **[Lighting and shadows](lighting-and-shadows.md)**: the light types, deferred lighting, the shadow maps and their cascades, and the time of day.
- **[Post-processing and filters](post-processing.md)**: the 20 screen filters and the fogs.
- **[Effects](effects.md)**: how particle effects draw.

## The layers

The rendering code is built in layers. At the top, units such as a model or a light decide what to draw. Below them, a command recorder (`cDraw`) collects their requests, and the render system (`sRender`) replays the requests through a device layer (the `nDraw` namespace) that wraps the PS4's graphics library. Resources supply the data each layer needs. The table lists the classes in each layer and the source folders their headers come from.

| Layer | Classes | Where |
| --- | --- | --- |
| Render system | `sRender : cSystem`, `sRenderExt : sRender` | [`XFramework/sRender.h`](/recompilation/src/XFramework/sRender.h) |
| Draw commands | `cDraw : MtObject` with `TAG`, `CMD` and state records | [`XFramework/cDraw.h`](/recompilation/src/XFramework/cDraw.h) |
| Device layer | the `nDraw` namespace: `Buffer`, `VertexBuffer`, `IndexBuffer`, `Texture`, `Shader`, `InputLayout`, `BlendState`, `RasterizerState`, `DepthStencilState`, `SamplerState`, `CommandCache`, `Query`, `Scene`, and the materials `MaterialStd`, `MaterialStdEst`, `MaterialStdDM`, `MaterialStdPN`, `MaterialSSS`, `MaterialNull` | 23 `nDraw*` compile units in `XFramework/` |
| Shaders | `sShader2`, `rShader2`, `rShaderPackage`, `rShaderCache` | `XFramework/` |
| Scene | `sScene`, `sSceneExt`, `sShadow`, `sOccluder`, `sOccluderEx`, `sEnvMapManager`, `sLightExt` | `XFramework/`, [`DD_ONLINE/prog/`](/recompilation/src/DD_ONLINE/prog/) |
| Drawn units | `uModel`, `uBaseModel`, `uLight`, `uShadow`, `uFilter`, `uFog`, `uSky`, `uCloud`, `uWater`, `uGrass`, `uEnvMap`, `uMirror`, `uScreenSpace` | `XFramework/` |
| Resources | `rModel`, `rTexture`, `rMaterial`, `rRenderTargetTexture`, `rSceneTexture`, `rSky`, `rGrass`, `rOccluder`, `rVertices` | `XFramework/` |
| Effects | `sEffect`, `uEffect`, `uBaseEffect`, `cEffect`, `cParticleManager`, `cParticleGenerator` and its 26 kinds (billboard, trail, polyline, lens flare, light shaft, model and others), `rEffectList`, `rEffectAnim`, `rEffectStrip`, `rEffect2D`, `sGpuParticle` | `XFramework/` |
| Primitives | `sPrimitive`, `cPrim`, `cPrimBuffer`, `nPrim` | `XFramework/` |

The picture shows how the layers reach each other. An arrow is a member or a declared parameter, named on it; the dashed one is *inferred*. Below the layers, a `cDraw::TAG` as bits and fields.

![The layers as boxes: drawn units, effects and primitives at the top; drawn units record into the draw commands (cDraw) through cUnit::draw(cDraw*) and reach the resources through uModel::setModel(rModel*); the render system holds the draw commands (mDraw, mpDrawTags[2]) and, dashed, submits to the device layer, the nDraw namespace; the resources reach the device layer through rTexture::mpTexture, an nDraw::Texture pointer; scene and shaders beside. Below, cDraw::TAG: cmdpri at 0x0 with pri in bits 0 to 26 and pass in 27 to 31, padding at 0x4, and pcmd at 0x8 pointing to a cDraw::CMD.](../../../diagrams/architecture-render-layers.svg)

## Draw commands

A unit draws by recording, not by calling the device. Its draw step, `cUnit::draw(cDraw*)` ([Game logic](../game-logic.md#units-and-move-lines)), writes small records into a `cDraw`, and nothing reaches the GPU until the render thread replays them. That separation is what lets the game's logic run one frame ahead of the drawing.

Each request is a `cDraw::TAG`: a sort key and a pointer to its command. The key, `cmdpri`, packs a 27-bit priority below a 5-bit pass number, so a sort by the key orders the commands by pass first and by priority within a pass. The five bits fit the 25 passes of `nDraw::PASS_TYPE` described below *(inferred from the field's width and the enum's size)*. The command a tag points to is one of fourteen kinds (`cDraw::CMD::TYPE`): the four draw calls (plain, indexed, instanced, indexed and instanced), a clear, a resolve, a branch into another list of commands, a GPU query, a marker for the profiler, a wait, a no-op, a flush, a tessellated draw and a callback. Beside the commands, state records carry what a draw needs: up to four vertex buffers with their strides and offsets and an index buffer, the render targets, up to four scissor rectangles, the shader's state, and a blend factor with the stencil reference.

A unit can also keep its commands from one frame to the next. `cUnit` reports how many command-cache entries it uses (`getUseCommandCacheNum`, `getUseMaxCommandCacheNum`) and whether it can draw from a cached buffer (`isPossibleDrawFromDrawBuffer`), and `nDraw::CommandCache` holds such prepared lists.

## The render thread

The render system keeps two sets of everything a frame records, so that the main thread can fill one while the render thread drains the other. `sRender` holds two tag arrays of 262,144 tags each (`mDrawTagBuffer[2][262144]`), a flag that says which one is being written (`mWbFlag`), and three rotating draw buffers and temporary vertex and index buffers (`mpDrawBuffer[3]`, `mpTempVertexBuf[3]`, `mpTempIndexBuf[3]`) for the data the commands point to. The tags of the half not being written are the ones the render thread replays *(inferred: `beginRendering` reads the arrays at `mWbFlag ^ 1`, in IDA's decompilation)*.

The render thread itself is a loop. In IDA's decompilation, `sRender::rendering` waits on the semaphore `mRenderEvent`, runs `beginRendering`, replays its share of the tags with `execute2(0)`, runs `endRendering`, and signals `mSyncEvent`, until `mExit` is set. The main thread signals the first semaphore at the frame's render phase and waits on the second before it starts recording again ([Main loop](../main-loop/frame.md)).

The replay can be split across threads. `sRender` declares up to five parallel contexts per tag half (`PARALLEL_EXECUTE_MAX_NUM` 5, `CONTEXT_NUM` 2, `mRenderContext[2][5]`). Each `RenderContext` is the PS4 graphics library's light-weight graphics context (`nDraw::DeviceContext` is `sce::Gnmx::LightweightGfxContext`) with a draw command buffer of 16 MiB (`DCB_BUFFER_SIZE`) and a resource buffer of 32 MiB (`RESOURCE_BUFFER_SIZE`). `distributeTags` gives each `ParallelExecuteContext` a slice of the tags (`mpTag`, `mTagNum`), and each extra thread (`renderingSub`) waits for its bit in an event flag and then runs `execute2` for its slice (IDA). Replaying a tag means applying its target, draw, geometry and shader states to a `RENDER_STATE`, the render thread's copy of what is bound (16 samplers, 16 textures and 16 constant buffers for each shader stage, four vertex buffers, four render targets and a depth target), and then issuing the draw.

The diagram shows how a frame's drawing crosses from the main thread to the render thread. Arrows are calls or signals, in the frame's order.

```mermaid
--8<-- "diagrams/architecture-render-thread.mmd"
```

Legend: each named box is a thread, and the participants in it run on that thread.

At the end of a frame, `sRender::end` waits until the GPU has written the frame's sync label (`mpDrawSyncLabel`), or until the frame's time runs out when frame skipping is on, then submits each context's command buffer; the last one is submitted together with the flip of the display buffer, and the frame closes with `sceGnmSubmitDone` (IDA). The screen has three display buffers (`DISPLAY_BUFFER_NUM`, `mpDisplayBuffers[3]`).

## The passes of a frame

Every command belongs to a pass, and the passes run in a fixed order. They are the values of `nDraw::PASS_TYPE`, and the scene (`nDraw::Scene`) keeps up to four render targets and a depth target for each of them (`mpRTView[25][4]`, `mpDSView[25]`). The order says how the game draws: it is a *deferred lighting* renderer, also called a light pre-pass renderer. Opaque surfaces are drawn first into a G-buffer, an off-screen image that stores each pixel's normal and depth instead of its colour. The lights are then drawn into light accumulation buffers, reading the G-buffer to know which surfaces they touch. Finally the surfaces are drawn a second time with their materials, each pixel taking the light gathered for it.

The flowchart groups the 25 passes in the order of the enum. An arrow means "runs before"; the boxes name each group's passes.

```mermaid
--8<-- "diagrams/architecture-render-passes.mmd"
```

The order is the enum's, and the replay follows it because the pass sits in the top bits of each tag's sort key *(inferred from the key's layout)*. The groups, from the first to the last *(what each pass does is inferred from its name, the scene's targets and the effect file's deferred lighting functions)*:

1. **Depth.** `PASS_SUBSCENE` and `PASS_BEGIN` open the frame. `PASS_BACKFACE_ZPASS` writes the depth of back faces (the scene keeps a back-face depth texture for it), and `PASS_ZPREPASS` writes the depth of the opaque surfaces, so that later passes shade each pixel once.
2. **The G-buffer and the lights.** `PASS_GBUFFER` and `PASS_GBUFFER_OVERLAP` fill the G-buffer with normals and depth. `PASS_LIGHT_MASK` marks which pixels a light can reach, and `PASS_LIGHTING` adds each light into the two light accumulation buffers (`mpLightAccumulation0`, `mpLightAccumulation1`). `PASS_GBUFFER_TRANS` and `PASS_LIGHTING_TRANS` do the same for transparent surfaces, in a smaller buffer: the transparent layers are a quarter of the screen with four layers or one, or full size with one (`DEFERRED_LIGHTING_TRANSPARENT_TYPE`). `PASS_AMBIENT_MASK` marks the ambient shadows, and `PASS_TANGENT` writes the tangents a few materials need.
3. **Opaque surfaces.** `PASS_SOLID` draws the materials with the light the earlier passes gathered; `PASS_ALPHA_MASK`, `PASS_FILL` and `PASS_OVERLAP` follow for alpha-tested and layered surfaces.
4. **Water and transparency.** `PASS_WATER`, then `PASS_TRANSPARENT` for blended surfaces, then `PASS_ZPOSTPASS`, and `PASS_EFFECT` for the particle effects ([Effects](effects.md)).
5. **The picture.** `PASS_PREFILTER`, `PASS_DISTORTION` for heat haze and refraction, `PASS_FILTER` for the screen filters ([Post-processing and filters](post-processing.md)), `PASS_SCREEN` for what is drawn over the picture, such as the GUI, and `PASS_END`.

How the deferred lighting stores its data is configurable, and `sRender` keeps the choices: the light buffer can hold a monochrome specular term, an approximate one or a separate specular colour (`DEFERRED_LIGHTING_LIGHT_TYPE`); its values can be stored as integers, floats, high-precision floats or integers on a logarithmic scale (`DEFERRED_LIGHTING_HDR_TYPE`, with `mDeferredLightingLogRangeCoeffEncode` for the scale); the normal is stored in two channels by sphere-map encoding, computed or looked up in a table (`DEFERRED_LIGHTING_NORMAL_TYPE`); and switches turn on a hybrid of deferred and per-object lighting, or force forward rendering, where each object computes its own lights (`mDeferredLightingHybridLighting`, `mDeferredLightingForcedForwardRendering`). The lighting fades out with distance (`mDeferredLightingFadeOutLightingDistance`). [Lighting and shadows](lighting-and-shadows.md) explains what the lights contribute.

### The modes a model is drawn in

A model is drawn more than once a frame: into the G-buffer, into each shadow map that sees it, into the reflection, and with its material. `nDraw::DRAW_MODE` names these occasions as bits: the default view, the reflection, the receivers and casters of two sets of shadows (`MODE_SHADOW0_RECV`, `MODE_SHADOW0_CAST`, `MODE_SHADOW1_RECV`, `MODE_SHADOW1_CAST`), the environment map, the velocity for motion blur, the refraction, the outline, the static shadow, the indirect light and the depth pre-pass. A draw also names one of ten views (`nDraw::DRAW_VIEW`: eight cameras, an overlay and a common view), which is how one frame can hold several cameras, such as a portrait in a menu *(the example is inferred)*.

## Graphics capabilities

The device layer exposes what the renderer can do, and the settings that the game or the player changes at run time.

- **High dynamic range.** The scene renders into an HDR target (`mpHDRTarget`) in an integer or floating-point format (`nDraw::HDR_TYPE`: none, default, float), with an exposure factor (`getHDREmphasis`); the tone-mapping filter brings it back to the screen's range ([Post-processing and filters](post-processing.md)).
- **Anti-aliasing.** Multisampling of two, four or eight samples, and coverage modes with 8, 16 or 32 coverage samples (`nDraw::ANTIALIAS_TYPE`), and, as an alternative, FXAA, a post-process that blurs along detected edges, in three variants (`ANTIALIAS_ALT_TYPE`: FXAA, FXAA3, FXAA3HQ). The effect file holds the FXAA shaders by these names (`PS_FXAA`, `PS_FXAA3`, `PS_FXAA3HQ`).
- **Colour.** sRGB output (`mSRGBEnable`) and a gamma curve for the display (`mDACGamma`, `applyGammaCurve`), which the options menu sets (`uGUIOption`, `cStorageData`).
- **Texture filtering.** A global mip bias, a trilinear threshold and an anisotropy bias (`mMipLODBias`, `mTrilinearThreshold`, `mAnisotropyBias`).
- **Load control.** A render detail control lowers or raises a detail level from the frame rate, with upper and lower thresholds in a standard and an aggressive mode (`setRenderDetailControlFramerates`, `DETAIL_CONTROL_MODE`) *(what the level changes is not recovered: no reconstructed body reads it, and `setRenderDetailControl(false)`, which the character editor and the photo mode call, only resets it to 0)*.
- **Captures.** Screenshots and photo exports to JPEG files or memory (`beginScreenShot`, `outputJpg`, `PhotoExportThread`).

## PS4 and PC

The same engine runs both clients, and the differences show in the PS4's DWARF and in the [PC client](../../../reference/glossary.md#pc-client)'s files.

- **The graphics library.** On the PS4 the device is the GNM library: the draw contexts are `sce::Gnmx::LightweightGfxContext`, a frame ends with `sceGnmSubmitDone`, and `sRender` keeps the ring buffers a geometry shader needs on that GPU (`mpEsGsRingBuffer`, `mpGsVsRingBuffer`). The PC client's shaders are Direct3D 9 shader model 3 bytecode, in a folder named `DX9` ([Shaders](shaders.md)).
- **One engine for many machines.** The feature levels the shader system knows include Direct3D 9 to 11, Xbox 360, PS3, PS Vita, Wii U (`CAFE`), PS4 and Xbox One (`nDraw::FEATURE_LV`); on the PS4 `sShader2::getFeatureLevel` answers the render system's level, or `FEATURE_LV_PS4` without one (a rendered body). Some types keep their Direct3D names on the PS4: an input layout's elements are `D3D11_INPUT_ELEMENT_DESC` records there too.
- **Settings per machine.** Lights and shadows carry a switch per platform (`mIsPS3Disable`, `mIsPS4Disable`, `mIsPCDisable` on `uLight`; `setPS4DisableMode` on `uShadow`), so one stage's data can drop a light on a weaker machine *(inferred from the names)*.
- **File layouts.** The PC client's models, materials and textures hold 32-bit offsets where the PS4 code reads 64-bit pointers ([PS4 and PC layouts](../../resources/ps4-and-pc.md)).

## What is still unknown

The code and the files read for this page leave these points open:

- What `execute2` does with each kind of command in detail, and how `distributeTags` chooses its slices: both are read here only in outline.
- Which passes a typical stage uses each frame, and how many tags a frame records.
- What the render detail level lowers when the frame rate drops. Checked again in IDA (PS4): the getters of the level (`getRenderDetailLevel`, `getRenderDetailChanged`) have no function of their own, so their readers inlined them and are not found by name; the control is switched by the stage's start and end (`aStage::init`, `final`) as well as by the character editor and the photo mode.
